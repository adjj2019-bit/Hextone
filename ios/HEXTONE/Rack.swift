import Foundation
import AVFoundation
import Combine

/// UI-side state. Every change is written into the ParamStore, which the audio thread reads.
@MainActor
final class Rack: ObservableObject {
    let params = ParamStore()
    let shared = SharedOut()
    lazy var io = AudioIO(params: params, shared: shared)

    @Published var amp = 1
    @Published var ampKnobs: [Float] = AMPS[1].def + [0.5]     // gain, bass, mid, treble, presence, master
    @Published var bright = false, deep = false, rock = true
    @Published var pedalOn: [Bool] = Array(repeating: false, count: PEDALS.count)
    @Published var pedalKnobs: [[Float]] = PEDALS.map { $0.defaults }
    @Published var pedalSw: [Bool] = Array(repeating: false, count: PEDALS.count)
    @Published var cabOn = true
    @Published var gateOn = true, gateThr: Float = -62, hum = false
    @Published var inGain: Float = 0.5, outVol: Float = 0.6
    @Published var usbOnly = true
    @Published var running = false
    @Published var status = "Plug in your USB interface, recorder or amp, then tap Start."
    @Published var inputName = "", sampleRate = 0.0, latencyMs = 0.0
    @Published var inLevel: Float = 0, outLevel: Float = 0
    @Published var note = "–", cents: Float = 0, freq: Float = 0, tunerLive = false
    @Published var artist: String? = nil
    @Published var learning = false

    private var timer: Timer?
    private var tunerBuf = [Float](repeating: 0, count: 4096)
    private var tick = 0

    init() {
        load()
        push()
        NotificationCenter.default.addObserver(forName: AVAudioSession.routeChangeNotification, object: nil, queue: .main) { [weak self] n in
            Task { @MainActor in self?.routeChanged(n) }
        }
        NotificationCenter.default.addObserver(forName: AVAudioSession.interruptionNotification, object: nil, queue: .main) { [weak self] _ in
            Task { @MainActor in if self?.running == true { self?.start() } }
        }
        timer = Timer.scheduledTimer(withTimeInterval: 1.0 / 20, repeats: true) { [weak self] _ in
            Task { @MainActor in self?.poll() }
        }
    }

    // MARK: audio

    func start() {
        AVAudioApplication.requestRecordPermission { ok in
            Task { @MainActor in
                guard ok else {
                    self.status = "HEXTONE needs audio input access to hear your guitar. Turn it on in Settings › Apps › HEXTONE › Microphone (only your USB input is used)."
                    return
                }
                do {
                    try self.io.start(usbOnly: self.usbOnly)
                    self.running = true
                    self.inputName = self.io.inputName
                    self.sampleRate = self.io.sampleRate
                    self.latencyMs = self.io.latencyMs
                    self.status = "Live: \(self.io.inputName)"
                } catch {
                    self.running = false
                    self.status = error.localizedDescription
                }
            }
        }
    }

    func stop() { io.stop(); running = false; status = "Stopped." }

    private func routeChanged(_ n: Notification) {
        guard running else { return }
        let reason = (n.userInfo?[AVAudioSessionRouteChangeReasonKey] as? UInt).flatMap { AVAudioSession.RouteChangeReason(rawValue: $0) }
        if reason == .oldDeviceUnavailable || reason == .newDeviceAvailable { start() }
    }

    private func poll() {
        inLevel = shared.meters[0]; outLevel = shared.meters[1]
        tick += 1
        if running && tick % 3 == 0 { runTuner() }
    }

    private func runTuner() {
        let n = SharedOut.tunerSize, w = shared.tunerW, len = tunerBuf.count
        for i in 0..<len { tunerBuf[i] = shared.tuner[(w - len + i + n) % n] }
        let f = Tuner.yin(tunerBuf, sr: Float(io.sampleRate))
        if f > 0 {
            let m = 69 + 12 * log2f(f / 440), r = m.rounded()
            note = ["C", "C♯", "D", "D♯", "E", "F", "F♯", "G", "G♯", "A", "A♯", "B"][((Int(r) % 12) + 12) % 12]
            cents = (m - r) * 100; freq = f; tunerLive = true
        } else { tunerLive = false }
    }

    /// Listens for 2 seconds of silence and sets the gate just above the noise.
    func learnNoise() {
        guard running else { status = "Tap Start first, then Learn noise with the strings muted."; return }
        guard !learning else { return }
        learning = true; status = "Listening to your noise for 2 seconds. Mute the strings…"
        Task { @MainActor in
            var vals: [Float] = []
            for _ in 0..<40 {
                try? await Task.sleep(nanoseconds: 50_000_000)
                vals.append(self.shared.meters[2])
            }
            self.learning = false
            let s = vals.sorted()
            let p95 = s[min(s.count - 1, Int(Float(s.count) * 0.95))]
            if p95 > -46 { self.status = "That was too loud for background noise (\(Int(p95)) dB). Mute the strings, turn the guitar volume down and try again."; return }
            self.gateThr = max(-80, min(-30, p95 + 6)); self.gateOn = true; self.push()
            self.status = "Gate set to \(Int(self.gateThr)) dB, just above your noise."
        }
    }

    // MARK: parameters

    func push() {
        let p = params
        p.set(PI.amp, Float(amp))
        for i in 0..<6 { p.set(PI.gain + i, ampKnobs[i]) }
        p.set(PI.bright, bright ? 1 : 0); p.set(PI.deep, deep ? 1 : 0); p.set(PI.rock, rock ? 1 : 0)
        p.set(PI.cabOn, cabOn ? 1 : 0); p.set(PI.gateOn, gateOn ? 1 : 0); p.set(PI.gateThr, gateThr); p.set(PI.hum, hum ? 1 : 0)
        p.set(PI.inGain, inGain); p.set(PI.outVol, outVol)
        for i in 0..<PEDALS.count {
            p.set(PI.pedal(i, 0), pedalOn[i] ? 1 : 0)
            for (j, v) in pedalKnobs[i].enumerated() where j < 4 { p.set(PI.pedal(i, 1 + j), v) }
            p.set(PI.pedal(i, 5), pedalSw[i] ? 1 : 0)
        }
        p.commit()
        save()
    }

    func selectAmp(_ i: Int) {
        amp = i; ampKnobs = AMPS[i].def + [ampKnobs[5]]; artist = nil; push()
    }

    func apply(_ pr: Preset) {
        amp = pr.amp; ampKnobs = pr.av + [pr.master]; rock = pr.rock; bright = false; deep = false
        pedalOn = Array(repeating: false, count: PEDALS.count)
        pedalKnobs = PEDALS.map { $0.defaults }
        pedalSw = Array(repeating: false, count: PEDALS.count)
        for ps in pr.pedals {
            let i = ps.id.rawValue
            pedalOn[i] = true; pedalSw[i] = ps.sw
            for (j, v) in ps.v.enumerated() where j < pedalKnobs[i].count { pedalKnobs[i][j] = v }
        }
        artist = pr.name
        push()
    }

    // MARK: persistence

    private struct Saved: Codable {
        var amp: Int; var ampKnobs: [Float]; var bright: Bool; var deep: Bool; var rock: Bool
        var pedalOn: [Bool]; var pedalKnobs: [[Float]]; var pedalSw: [Bool]
        var cabOn: Bool; var gateOn: Bool; var gateThr: Float; var hum: Bool; var inGain: Float; var outVol: Float; var usbOnly: Bool
    }

    private func save() {
        let s = Saved(amp: amp, ampKnobs: ampKnobs, bright: bright, deep: deep, rock: rock, pedalOn: pedalOn, pedalKnobs: pedalKnobs, pedalSw: pedalSw,
                      cabOn: cabOn, gateOn: gateOn, gateThr: gateThr, hum: hum, inGain: inGain, outVol: outVol, usbOnly: usbOnly)
        if let d = try? JSONEncoder().encode(s) { UserDefaults.standard.set(d, forKey: "hextone.rack.v1") }
    }

    private func load() {
        guard let d = UserDefaults.standard.data(forKey: "hextone.rack.v1"), let s = try? JSONDecoder().decode(Saved.self, from: d) else {
            apply(ARTISTS[1]); return
        }
        guard s.pedalOn.count == PEDALS.count, s.ampKnobs.count == 6 else { apply(ARTISTS[1]); return }
        amp = s.amp; ampKnobs = s.ampKnobs; bright = s.bright; deep = s.deep; rock = s.rock
        pedalOn = s.pedalOn; pedalKnobs = s.pedalKnobs; pedalSw = s.pedalSw
        cabOn = s.cabOn; gateOn = s.gateOn; gateThr = s.gateThr; hum = s.hum; inGain = s.inGain; outVol = s.outVol; usbOnly = s.usbOnly
    }
}

enum Tuner {
    /// YIN pitch detection, same as the web version.
    static func yin(_ b: [Float], sr: Float) -> Float {
        let W = 2048, maxT = Int(sr / 60), minT = Int(sr / 1000)
        guard b.count >= W + maxT + 2 else { return -1 }
        var e: Float = 0
        for i in 0..<W { e += b[i] * b[i] }
        if sqrtf(e / Float(W)) < 0.006 { return -1 }
        var d = [Float](repeating: 0, count: maxT + 2)
        b.withUnsafeBufferPointer { p in
            for t in minT...maxT {
                var s: Float = 0
                for i in 0..<W { let x = p[i] - p[i + t]; s += x * x }
                d[t] = s
            }
        }
        var cm = [Float](repeating: 0, count: maxT + 2)
        var run: Float = 0; cm[minT] = 1
        for t in (minT + 1)...maxT { run += d[t]; cm[t] = d[t] * Float(t - minT + 1) / (run == 0 ? 1 : run) }
        var tau = -1
        for t in (minT + 1)..<maxT where cm[t] < 0.15 && cm[t] <= cm[t + 1] { tau = t; break }
        if tau < 0 { return -1 }
        let a = cm[tau - 1], b2 = cm[tau], c = cm[tau + 1], den = a - 2 * b2 + c
        let sh = den != 0 ? (a - c) / (2 * den) : 0
        return sr / (Float(tau) + sh)
    }
}
