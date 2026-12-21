import AVFoundation
import AudioToolbox

enum IOError: LocalizedError {
    case noUSB
    case unit(String, OSStatus)
    var errorDescription: String? {
        switch self {
        case .noUSB:
            return "No USB audio input found. HEXTONE keeps the iPhone microphone off, so it needs your interface, recorder or amp plugged in by USB-C and switched on. Check the cable carries data, then tap Start again."
        case .unit(let what, let st):
            return "Audio setup failed at \(what) (code \(st)). Unplug and replug the USB device, then tap Start."
        }
    }
}

private let renderCallback: AURenderCallback = { refCon, flags, ts, _, frames, ioData in
    let io = Unmanaged<AudioIO>.fromOpaque(refCon).takeUnretainedValue()
    return io.render(flags, ts, frames, ioData)
}

/// Low-latency duplex audio with Apple's RemoteIO unit: the input is pulled and processed
/// inside the same hardware callback that fills the output, so no extra buffering is added.
final class AudioIO {
    let params: ParamStore
    let shared: SharedOut
    private(set) var dsp: RackDSP?
    private var unit: AudioUnit?
    private let maxFrames = 4096
    private let inL: UnsafeMutablePointer<Float>
    private let inR: UnsafeMutablePointer<Float>
    private let mono: UnsafeMutablePointer<Float>
    private let inList: UnsafeMutableAudioBufferListPointer
    private(set) var running = false
    private(set) var sampleRate: Double = 48000
    private(set) var inputName = ""
    private(set) var latencyMs: Double = 0

    init(params: ParamStore, shared: SharedOut) {
        self.params = params; self.shared = shared
        inL = .allocate(capacity: maxFrames); inL.initialize(repeating: 0, count: maxFrames)
        inR = .allocate(capacity: maxFrames); inR.initialize(repeating: 0, count: maxFrames)
        mono = .allocate(capacity: maxFrames); mono.initialize(repeating: 0, count: maxFrames)
        inList = AudioBufferList.allocate(maximumBuffers: 2)
    }

    static func usbInput(_ s: AVAudioSession) -> AVAudioSessionPortDescription? {
        s.availableInputs?.first { $0.portType == .usbAudio || $0.portType == .lineIn }
    }

    func start(usbOnly: Bool) throws {
        stop()
        let s = AVAudioSession.sharedInstance()
        try s.setCategory(.playAndRecord, mode: .measurement, options: [.defaultToSpeaker, .allowBluetoothA2DP])
        try? s.setPreferredSampleRate(48000)
        try? s.setPreferredIOBufferDuration(128.0 / 48000.0)
        try s.setActive(true)
        let usb = AudioIO.usbInput(s)
        if usbOnly && usb == nil { throw IOError.noUSB }
        if let usb { try? s.setPreferredInput(usb) }
        if usbOnly, let cur = s.currentRoute.inputs.first, cur.portType == .builtInMic { throw IOError.noUSB }
        try? s.setPreferredInputNumberOfChannels(min(2, s.maximumInputNumberOfChannels))

        sampleRate = s.sampleRate
        inputName = s.currentRoute.inputs.first?.portName ?? "Unknown input"
        latencyMs = (s.inputLatency + s.outputLatency + 2 * s.ioBufferDuration) * 1000

        dsp = RackDSP(fs: Float(sampleRate), params: params, shared: shared)

        var desc = AudioComponentDescription(componentType: kAudioUnitType_Output, componentSubType: kAudioUnitSubType_RemoteIO,
                                             componentManufacturer: kAudioUnitManufacturer_Apple, componentFlags: 0, componentFlagsMask: 0)
        guard let comp = AudioComponentFindNext(nil, &desc) else { throw IOError.unit("finding RemoteIO", -1) }
        var u: AudioUnit?
        var st = AudioComponentInstanceNew(comp, &u)
        guard st == noErr, let au = u else { throw IOError.unit("creating unit", st) }

        var one: UInt32 = 1
        st = AudioUnitSetProperty(au, kAudioOutputUnitProperty_EnableIO, kAudioUnitScope_Input, 1, &one, UInt32(MemoryLayout<UInt32>.size))
        if st != noErr { throw IOError.unit("enabling input", st) }
        st = AudioUnitSetProperty(au, kAudioOutputUnitProperty_EnableIO, kAudioUnitScope_Output, 0, &one, UInt32(MemoryLayout<UInt32>.size))
        if st != noErr { throw IOError.unit("enabling output", st) }

        var fmt = AudioStreamBasicDescription(mSampleRate: sampleRate, mFormatID: kAudioFormatLinearPCM,
                                              mFormatFlags: kAudioFormatFlagIsFloat | kAudioFormatFlagIsPacked | kAudioFormatFlagIsNonInterleaved,
                                              mBytesPerPacket: 4, mFramesPerPacket: 1, mBytesPerFrame: 4, mChannelsPerFrame: 2,
                                              mBitsPerChannel: 32, mReserved: 0)
        let fsz = UInt32(MemoryLayout<AudioStreamBasicDescription>.size)
        st = AudioUnitSetProperty(au, kAudioUnitProperty_StreamFormat, kAudioUnitScope_Output, 1, &fmt, fsz)
        if st != noErr { throw IOError.unit("input format", st) }
        st = AudioUnitSetProperty(au, kAudioUnitProperty_StreamFormat, kAudioUnitScope_Input, 0, &fmt, fsz)
        if st != noErr { throw IOError.unit("output format", st) }
        var mf = UInt32(maxFrames)
        _ = AudioUnitSetProperty(au, kAudioUnitProperty_MaximumFramesPerSlice, kAudioUnitScope_Global, 0, &mf, UInt32(MemoryLayout<UInt32>.size))

        var cb = AURenderCallbackStruct(inputProc: renderCallback, inputProcRefCon: Unmanaged.passUnretained(self).toOpaque())
        st = AudioUnitSetProperty(au, kAudioUnitProperty_SetRenderCallback, kAudioUnitScope_Input, 0, &cb, UInt32(MemoryLayout<AURenderCallbackStruct>.size))
        if st != noErr { throw IOError.unit("render callback", st) }

        st = AudioUnitInitialize(au)
        if st != noErr { throw IOError.unit("initialising", st) }
        unit = au
        st = AudioOutputUnitStart(au)
        if st != noErr { stop(); throw IOError.unit("starting", st) }
        running = true
    }

    func stop() {
        if let au = unit {
            AudioOutputUnitStop(au)
            AudioUnitUninitialize(au)
            AudioComponentInstanceDispose(au)
        }
        unit = nil
        running = false
    }

    fileprivate func render(_ flags: UnsafeMutablePointer<AudioUnitRenderActionFlags>, _ ts: UnsafePointer<AudioTimeStamp>,
                            _ frames: UInt32, _ ioData: UnsafeMutablePointer<AudioBufferList>?) -> OSStatus {
        guard let ioData else { return noErr }
        let out = UnsafeMutableAudioBufferListPointer(ioData)
        let n = Int(frames)
        func silence() { for b in out { if let d = b.mData { memset(d, 0, Int(b.mDataByteSize)) } } }
        guard let au = unit, let dsp, n <= maxFrames else { silence(); return noErr }

        inList[0] = AudioBuffer(mNumberChannels: 1, mDataByteSize: frames * 4, mData: UnsafeMutableRawPointer(inL))
        inList[1] = AudioBuffer(mNumberChannels: 1, mDataByteSize: frames * 4, mData: UnsafeMutableRawPointer(inR))
        let st = AudioUnitRender(au, flags, ts, 1, frames, inList.unsafeMutablePointer)
        if st != noErr { silence(); return noErr }

        dsp.process(inL: inL, inR: inR, out: mono, n: n)
        for b in out {
            if let d = b.mData?.assumingMemoryBound(to: Float.self) { d.update(from: mono, count: n) }
        }
        return noErr
    }
}
