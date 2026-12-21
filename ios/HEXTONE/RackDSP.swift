import Foundation

// The full signal chain, processed one sample at a time on the audio thread.
// Input clean-up → gate → pre-amp pedals → amp → cab → post pedals → output guard.

final class RackDSP {
    let fs: Float
    let params: ParamStore
    let shared: SharedOut
    var lastVersion: Int32 = -1
    var pv = [Float](repeating: 0, count: ParamStore.count)

    // Input
    var inHP = Biquad(), inLP = Biquad()
    var hum = [Biquad](repeating: Biquad(), count: 4)
    var gate = NoiseGate()
    var rmsL: Float = 0, rmsR: Float = 0
    var on = [Bool](repeating: false, count: PEDALS.count)

    // Pedals
    var comp = Compressor(), compLP = Biquad(), compMk: Float = 1, compLv: Float = 1
    var wahPk = Biquad(), wahLP = Biquad(), wahHP = Biquad(), wahEnv: Float = 0, wahPed: Float = 0.35, wahAuto: Float = 0.7, wahQ: Float = 2, wahG: Float = 14, wahN = 0
    var bHP = Biquad(), bBody = Biquad(), bDC = Biquad(), bLP = Biquad(), bSh = OSShaper(), bPre: Float = 1, bLv: Float = 1
    var fS1 = OSShaper(), fS2 = OSShaper(), fHP = Biquad(), fLPF = Biquad(), fHPF = Biquad(), fPre: Float = 1, fLg: Float = 1, fHg: Float = 1, fLv: Float = 1
    var sHP = Biquad(), sHP2 = Biquad(), sC1 = OSShaper(), sC2 = OSShaper(), sLP = Biquad(), sHPT = Biquad(), sMid = Biquad(), sLP2 = Biquad(), sG1: Float = 1, sLg: Float = 1, sHg: Float = 1, sLv: Float = 1
    var oBH = Biquad(), oBL = Biquad(), oHP = Biquad(), oSh = OSShaper(), oLP = Biquad(), oPre: Float = 1, oOct: Float = 1, oOrig: Float = 1, oLv: Float = 1
    var tCF = Biquad(), tGP = Biquad(), tHump = Biquad(), tSh = OSShaper(), tGL = Biquad(), tTr = Biquad(), tCl: Float = 1, tPre: Float = 1, tGw: Float = 1, tOut: Float = 1
    var dHP = Biquad(), dSh = OSShaper(), dLP = Biquad(), dPre: Float = 1, dLv: Float = 1
    var xHP = Biquad(), xS1 = OSShaper(), xDC = Biquad(), xMid = Biquad(), xS2 = OSShaper(), xLP = Biquad(), xPre: Float = 1, xLv: Float = 1
    let uBase: [Float] = [180, 450, 1100, 2600]
    var uAP = [Biquad](repeating: Biquad(), count: 4), uPh: Float = 0, uRate: Float = 1, uDepth: Float = 0, uDry: Float = 0.7, uWet: Float = 1, uN = 0
    var pAP = [Biquad](repeating: Biquad(), count: 4), pPh: Float = 0, pRate: Float = 0.5, pQ: Float = 0.9, pN = 0
    var chA: DelayLine, chB: DelayLine, chHP = Biquad(), chLP = Biquad(), chPh: Float = 0, chRate: Float = 0.8, chDepth: Float = 0, chMix: Float = 0.5
    var trPh: Float = 0, trRate: Float = 5, trDepth: Float = 0.5
    var dly: DelayLine, dlyHP = Biquad(), dlyLP = Biquad(), dlyT: Float = 0, dlyTgt: Float = 0, dlyFb: Float = 0.3, dlyMix: Float = 0.3, dlyPh: Float = 0
    var rev: Reverb

    // Amp
    var aHP = Biquad(), aBri = Biquad(), aS1 = OSShaper(), aCpl = Biquad(), aKb = Biquad(), aS2 = OSShaper(), aDC = Biquad()
    var tone = ToneStack()
    var aVb = Biquad(), aVx = Biquad(), aBr = Biquad(), aRj = Biquad(), aS3 = OSShaper(), aRes = Biquad(), aDip = Biquad(), aPres = Biquad(), aL1 = Biquad(), aL2 = Biquad()
    var aPre: Float = 1, aPre2: Float = 1, aSt2: Float = 1, aOut: Float = 1, cabOn = true
    var makeups = [Float](repeating: 1, count: 6)

    // Cab + mic
    var cab = [Biquad](repeating: Biquad(), count: 20), cabN = 0, cabG: Float = 1

    // Output
    var inGain: Float = 1.4, outVol: Float = 1.2, gateOn = true, gateThr: Float = 0.001, humOn = false
    var inPk: Float = 0, outPk: Float = 0

    init(fs: Float, params: ParamStore, shared: SharedOut) {
        self.fs = fs; self.params = params; self.shared = shared
        chA = DelayLine(seconds: 0.05, fs: fs); chB = DelayLine(seconds: 0.05, fs: fs)
        dly = DelayLine(seconds: 2.1, fs: fs)
        rev = Reverb(fs: fs)
        for k in 0..<6 { makeups[k] = ToneStack.makeupFor(ToneStackKind(rawValue: k)!) }
        gate.setup(fs: fs)
        update()
    }

    @inline(__always) func k(_ p: PedalID, _ i: Int) -> Float { pv[PI.pedal(p.rawValue, 1 + i)] }
    @inline(__always) func sw(_ p: PedalID) -> Bool { pv[PI.pedal(p.rawValue, 5)] > 0.5 }

    // Called on the audio thread when the UI has changed something.
    func update() {
        lastVersion = params.version.pointee
        for i in 0..<ParamStore.count { pv[i] = params.p[i] }
        let fs = self.fs
        for p in PEDALS { on[p.id.rawValue] = pv[PI.pedal(p.id.rawValue, 0)] > 0.5 }

        inGain = pv[PI.inGain] * 8 * 0.35
        outVol = pv[PI.outVol] * 2
        gateOn = pv[PI.gateOn] > 0.5
        gateThr = dbToLin(pv[PI.gateThr])
        humOn = pv[PI.hum] > 0.5
        inHP.set(.highpass, f: 70, fs: fs); inLP.set(.lowpass, f: 8500, q: 0.6, fs: fs)
        for i in 0..<4 { hum[i].set(.notch, f: Float(50 * (i + 1)), q: 12, fs: fs) }

        // Compressor
        let cs = k(.comp, 0)
        comp.thr = -10 - cs * 38; comp.ratio = 8
        comp.atk = expf(-1 / (fs * (0.0008 + k(.comp, 1) * 0.04))); comp.rel = expf(-1 / (fs * 0.28))
        compMk = 1 + cs * cs * 6; compLv = k(.comp, 2) * 1.6; compLP.set(.lowpass, f: 9000, q: 0.6, fs: fs)
        // Wah
        wahPed = k(.wah, 0); wahAuto = k(.wah, 1); let vq = k(.wah, 2), cly: Float = sw(.wah) ? 1 : 0
        wahQ = 1.2 + vq * 3.8 + cly * 1.2; wahG = 12 + vq * 8 + cly * 3
        wahHP.set(.highpass, f: 90, fs: fs)
        // Treble boost
        let full = sw(.boost)
        bHP.set(.highpass, f: full ? 140 : 1100, q: 0.55, fs: fs); bBody.set(.lowShelf, f: 300, gainDB: full ? 0 : -2, fs: fs)
        bDC.set(.highpass, f: 35, fs: fs); bLP.set(.lowpass, f: 9000, q: 0.6, fs: fs); bSh.setup(.tube, k: 2.6, b: 0.18, fs: fs)
        let bb = k(.boost, 0); bPre = 1 + bb * bb * 14; bLv = k(.boost, 1) * 1.3
        // Fuzz
        let si = sw(.fuzz)
        fPre = 6 + k(.fuzz, 0) * 70; fS1.setup(si ? .tube : .asym, k: 8, fs: fs); fS2.setup(.tube, k: 5, fs: fs)
        fHP.set(.highpass, f: 90, fs: fs); fLPF.set(.lowpass, f: si ? 900 : 700, fs: fs); fHPF.set(.highpass, f: 1600, fs: fs)
        let ft = k(.fuzz, 1); fLg = 1.2 - ft * 1.1; fHg = 0.1 + ft * 1.1; fLv = k(.fuzz, 2) * 0.9
        // Sustainer
        let ss = k(.sustainer, 0), st = k(.sustainer, 1)
        sHP.set(.highpass, f: 90, fs: fs); sHP2.set(.highpass, f: 110, fs: fs); sC1.setup(.diode, k: 4, fs: fs); sC2.setup(.diode, k: 4, fs: fs)
        sLP.set(.lowpass, f: 480, q: 0.6, fs: fs); sHPT.set(.highpass, f: 1150, q: 0.6, fs: fs)
        sMid.set(.peak, f: 850, q: 0.7, gainDB: sw(.sustainer) ? 7 : 0, fs: fs); sLP2.set(.lowpass, f: 6500, q: 0.6, fs: fs)
        sG1 = 3 + ss * ss * 50; sLg = 1.1 - st * 0.95; sHg = 0.15 + st * 1.15; sLv = k(.sustainer, 2) * 1.2
        // Octavia
        oPre = 2 + k(.octavia, 0) * 12; let ov = k(.octavia, 1); oOct = ov * 1.4; oOrig = 1 - ov * 0.7; oLv = k(.octavia, 2) * 0.9
        oBH.set(.highpass, f: 130, fs: fs); oBL.set(.lowpass, f: 2400, fs: fs); oHP.set(.highpass, f: 180, fs: fs); oSh.setup(.tube, k: 6, fs: fs); oLP.set(.lowpass, f: 3950, fs: fs)
        // Transparent (Klon-style: clean path + germanium-clipped hump, summed)
        let g = k(.transparent, 0)
        tCl = powf(1 - g, 1.4); tCF.set(.lowpass, f: 12000 * powf(0.05, g), q: 0.5, fs: fs)
        tGP.set(.highpass, f: 80 + g * 220, fs: fs); tHump.set(.peak, f: 1000, q: 1.1, gainDB: 4 + g * 9, fs: fs)
        tPre = 1 + g * g * 28; tSh.setup(.ger, k: 1, fs: fs); tGL.set(.lowpass, f: 9000, fs: fs); tGw = 0.15 + 0.85 * g
        tTr.set(.highShelf, f: 1200, gainDB: (k(.transparent, 1) - 0.5) * 22, fs: fs); tOut = k(.transparent, 2) * 1.8
        // Overdrive (mid-hump: clean + clipped high-passed signal)
        oddPre = 1 + k(.overdrive, 0) * 16; odHP.set(.highpass, f: 720, fs: fs); odSh.setup(.tube, k: 2.2, fs: fs)
        odLP.set(.lowpass, f: 1500 + k(.overdrive, 1) * 5500, fs: fs); odLv = k(.overdrive, 2) * 1.5
        // Distortion
        xHP.set(.highpass, f: 100, fs: fs); xS1.setup(.tube, k: 3, b: 0.06, fs: fs); xDC.set(.highpass, f: 30, fs: fs)
        xMid.set(.peak, f: 1400, q: 0.8, gainDB: 3, fs: fs); xS2.setup(.diode, k: 7, fs: fs)
        xLP.set(.lowpass, f: 900 + k(.distortion, 1) * 7000, fs: fs); xPre = 2 + k(.distortion, 0) * 40; xLv = k(.distortion, 2) * 0.8
        // Univibe
        uRate = 0.3 + k(.univibe, 0) * 7; uDepth = k(.univibe, 1) * 1500
        uDry = sw(.univibe) ? 0 : 0.7; uWet = sw(.univibe) ? 1.3 : 1
        // Phaser
        pRate = 0.08 + powf(k(.phaser, 0), 2) * 9; pQ = sw(.phaser) ? 0.45 : 0.9
        // Chorus
        chRate = 0.2 + k(.chorus, 0) * 5; chDepth = k(.chorus, 1) * 0.005 * fs; chMix = k(.chorus, 2)
        chHP.set(.highpass, f: 160, fs: fs); chLP.set(.lowpass, f: 7500, fs: fs)
        // Tremolo
        trRate = 0.5 + k(.tremolo, 0) * 11; trDepth = k(.tremolo, 1) * 0.5
        // Delay
        dlyTgt = (0.06 + k(.delay, 0) * 0.94) * fs; if dlyT == 0 { dlyT = dlyTgt }
        dlyFb = k(.delay, 1) * 0.85; dlyMix = k(.delay, 2)
        dlyHP.set(.highpass, f: 140, fs: fs); dlyLP.set(.lowpass, f: 2800, q: 0.5, fs: fs)
        // Reverb
        rev.set(decay: k(.reverb, 0), tone: k(.reverb, 1), mix: k(.reverb, 2))

        updateAmp()
    }

    var oddPre: Float = 1, odHP = Biquad(), odSh = OSShaper(), odLP = Biquad(), odLv: Float = 1

    func updateAmp() {
        let fs = self.fs
        let ai = max(0, min(AMPS.count - 1, Int(pv[PI.amp].rounded())))
        let a = AMPS[ai], pw = a.power
        let gain = pv[PI.gain], bass = pv[PI.bass], mid = pv[PI.mid], treble = pv[PI.treble], pres = pv[PI.presence], m = pv[PI.master]
        let bright = pv[PI.bright] > 0.5, deep = pv[PI.deep] > 0.5, rock = pv[PI.rock] > 0.5, dv = a.dumble
        cabOn = pv[PI.cabOn] > 0.5
        aS1.setup(.triode, k: a.k * 0.8, fs: fs); aS2.setup(.triode, k: a.k, fs: fs)
        aS3.setup(.tube, k: a.k2 * pw.k * (1 + pw.sag * 0.35), b: 0.04, fs: fs)
        let tot = a.g0 * powf(a.g1 / a.g0, gain) * ((dv && !rock) ? 0.6 : 1)
        aPre = sqrtf(tot); aPre2 = sqrtf(tot)
        aHP.set(.highpass, f: a.hp, fs: fs)
        aBri.set(.highShelf, f: 2500, gainDB: a.bc * (1 - gain), fs: fs)
        aCpl.set(.highpass, f: a.cpl, q: 0.6, fs: fs)
        aKb.set(.lowShelf, f: 250, gainDB: -a.kb * gain, fs: fs)
        aDC.set(.highpass, f: 30, fs: fs)
        tone.set(a.ts, treble: treble, mid: mid, bass: bass, fs: fs, makeup: makeups[a.ts.rawValue])
        aVb.set(.lowShelf, f: 120, gainDB: a.vc.0 + pw.lo + (dv ? (deep ? 5 : -4) : 0), fs: fs)
        aVx.set(.peak, f: a.vf, q: 0.9, gainDB: a.vc.1 + pw.mid + (dv ? (deep ? -4 : 4) : 0), fs: fs)
        aBr.set(.highShelf, f: 2500, gainDB: a.vc.2 + pw.hf * 0.5 + ((dv && bright) ? 5 : 0), fs: fs)
        aRj.set(.highShelf, f: 4000, gainDB: a.vc.3 + pw.hf * 0.5 + (dv ? (rock ? 2 : -5) : 0), fs: fs)
        aRes.set(.peak, f: 110, q: 1, gainDB: 3, fs: fs); aDip.set(.peak, f: 420, q: 1, gainDB: -3, fs: fs)
        aPres.set(.peak, f: 2800, q: 1, gainDB: pres * 8, fs: fs)
        aL1.set(.lowpass, f: a.cabLP, q: 0.9, fs: fs); aL2.set(.lowpass, f: a.cabLP * 1.5, q: 0.7, fs: fs)
        let pd = 0.55 + 0.9 * m
        aSt2 = a.g2 * pd; aOut = 1.5 * a.trim * m / pd

        // Cab, speaker and close mic (SM57-style position slightly off the dust cap, 5 cm away)
        let c = CABS[a.cab] ?? CABS["2x12 Open"]!, s = SPEAKERS[a.speaker] ?? SPEAKERS["Greenback"]!, mc = MICS[a.mic] ?? MICS["SM57"]!
        var n = 0
        func add(_ kind: Biquad.Kind, _ f: Float, _ q: Float = 0.707, _ g: Float = 0) { cab[n].set(kind, f: f, q: q, gainDB: g, fs: fs); n += 1 }
        add(.highpass, c.hp); add(.lowShelf, 150, 0.707, c.lo); add(.peak, c.res.0, 1.2, c.res.1); add(.peak, c.box.0, 1, c.box.1)
        add(.peak, s.r.0, s.r.2, s.r.1)
        for mm in s.m { add(.peak, mm.0, mm.2, mm.1) }
        add(.lowpass, s.lp.0); add(.lowpass, s.lp.1)
        add(.lowpass, 7076); add(.peak, 3500, 1, 1.5); add(.lowShelf, 150, 0.707, 0.44); add(.peak, 1200, 1, 0.65)
        for e in mc.eq { add(.peak, e.0, e.2, e.1) }
        add(.highpass, mc.hp); add(.lowpass, min(mc.lp, 14300)); add(.lowShelf, 200, 0.707, mc.prox * 0.862 * 7)
        cabN = n; cabG = s.g
    }

    @inline(__always) func processAmp(_ xIn: Float) -> Float {
        var x = aBri.process(aHP.process(xIn)) * aPre
        x = aS1.process(x)
        x = aKb.process(aCpl.process(x)) * aPre2
        x = aDC.process(aS2.process(x))
        x = tone.process(x)
        x = aRj.process(aBr.process(aVx.process(aVb.process(x)))) * aSt2
        x = aS3.process(x)
        if !cabOn { x = aDip.process(aRes.process(x)) }
        x = aPres.process(x)
        if !cabOn { x = aL2.process(aL1.process(x)) }
        return x * aOut
    }

    @inline(__always) func lfoTri(_ ph: Float) -> Float { ph < 0.5 ? ph * 4 - 1 : 3 - ph * 4 }

    /// Process `n` frames. `inL`/`inR` are the device's input channels, `out` receives the mono result.
    func process(inL: UnsafePointer<Float>, inR: UnsafePointer<Float>?, out: UnsafeMutablePointer<Float>, n: Int) {
        if params.version.pointee != lastVersion { update() }
        let fs = self.fs
        var ipk: Float = 0, opk: Float = 0
        for i in 0..<n {
            // Pick whichever input channel actually carries the guitar.
            let l = inL[i], r = inR?[i] ?? l
            rmsL += (l * l - rmsL) * 0.0005; rmsR += (r * r - rmsR) * 0.0005
            var x = (rmsR > rmsL * 1.5 ? r : l) * inGain
            ipk = max(ipk, abs(x))
            x = inLP.process(inHP.process(x))
            if humOn { for h in 0..<4 { x = hum[h].process(x) } }
            x = gate.process(x, thrLin: gateThr, on: gateOn)
            shared.tuner[shared.tunerW] = x; shared.tunerW = (shared.tunerW + 1) % SharedOut.tunerSize

            // --- pre-amp pedals ---
            if on[PedalID.comp.rawValue] { x = compLP.process(x * comp.gain(x) * compMk) * compLv }
            if on[PedalID.wah.rawValue] {
                let a = abs(x); let t = min(1, a * 9)
                wahEnv += (t - wahEnv) * (t > wahEnv ? 0.004 : 0.00025)
                wahN += 1
                if wahN >= 16 {
                    wahN = 0
                    let f = 350 * powf(2250 / 350, clampF(wahPed + wahEnv * wahAuto, 0, 1))
                    wahPk.set(.peak, f: f, q: wahQ, gainDB: wahG, fs: fs); wahLP.set(.lowpass, f: f * 2.4, fs: fs)
                }
                x = wahHP.process(wahLP.process(wahPk.process(x))) * 0.55
            }
            if on[PedalID.boost.rawValue] { x = bLP.process(bDC.process(bSh.process(bBody.process(bHP.process(x)) * bPre))) * bLv }
            if on[PedalID.fuzz.rawValue] {
                let a = fS2.process(fHP.process(fS1.process(x * fPre)) * 2.5)
                x = (fLPF.process(a) * fLg + fHPF.process(a) * fHg) * fLv
            }
            if on[PedalID.sustainer.rawValue] {
                let a = sC2.process(sHP2.process(sC1.process(sHP.process(x) * sG1)) * 7)
                x = sLv * sLP2.process(sMid.process(sLP.process(a) * sLg + sHPT.process(a) * sHg))
            }
            if on[PedalID.octavia.rawValue] {
                let p = x * oPre
                let o = oHP.process(abs(oBL.process(oBH.process(p)))) * oOct
                x = oLP.process(oSh.process(o + p * oOrig)) * oLv
            }
            if on[PedalID.transparent.rawValue] {
                let clean = tCF.process(x) * tCl
                let dirty = tGL.process(tSh.process(tHump.process(tGP.process(x)) * tPre)) * tGw
                x = tTr.process(clean + dirty) * tOut
            }
            if on[PedalID.overdrive.rawValue] {
                let d = odSh.process(odHP.process(x) * oddPre)
                x = odLP.process(x * 0.55 + d) * odLv
            }
            if on[PedalID.distortion.rawValue] {
                x = xLP.process(xS2.process(xMid.process(xDC.process(xS1.process(xHP.process(x) * xPre))))) * xLv
            }
            if on[PedalID.univibe.rawValue] {
                uPh += uRate / fs; if uPh >= 1 { uPh -= 1 }
                uN += 1
                if uN >= 16 {
                    uN = 0
                    let det = sinf(2 * Float.pi * uPh) * uDepth
                    let mul = powf(2, det / 1200)
                    for j in 0..<4 { uAP[j].set(.allpass, f: uBase[j] * mul, q: 0.7, fs: fs) }
                }
                var a = x
                for j in 0..<4 { a = uAP[j].process(a) }
                x = a * uWet + x * uDry
            }
            if on[PedalID.phaser.rawValue] {
                pPh += pRate / fs; if pPh >= 1 { pPh -= 1 }
                pN += 1
                if pN >= 16 {
                    pN = 0
                    let f = 520 * powf(2, lfoTri(pPh) * 1650 / 1200)
                    for j in 0..<4 { pAP[j].set(.allpass, f: f, q: pQ, fs: fs) }
                }
                var a = x
                for j in 0..<4 { a = pAP[j].process(a) }
                x = 0.5 * x + 0.5 * a
            }

            // --- amp + cab ---
            x = processAmp(x)
            if cabOn { for c in 0..<cabN { x = cab[c].process(x) }; x *= cabG }

            // --- post pedals ---
            if on[PedalID.chorus.rawValue] {
                chPh += chRate / fs; if chPh >= 1 { chPh -= 1 }
                let s = sinf(2 * Float.pi * chPh)
                chA.write(x); chB.write(x)
                let w = chA.read(0.017 * fs + s * chDepth) + chB.read(0.023 * fs - s * chDepth)
                let wet = chLP.process(chHP.process(w * 0.5))
                x = x * (1 - chMix * 0.4) + wet * chMix * 1.4
            }
            if on[PedalID.tremolo.rawValue] {
                trPh += trRate / fs; if trPh >= 1 { trPh -= 1 }
                x *= 1 - trDepth * (1 - sinf(2 * Float.pi * trPh))
            }
            if on[PedalID.delay.rawValue] {
                dlyT += (dlyTgt - dlyT) * 0.0002
                dlyPh += 0.6 / fs; if dlyPh >= 1 { dlyPh -= 1 }
                let wob = sinf(2 * Float.pi * dlyPh) * 0.0012 * fs
                let d = dlyLP.process(dlyHP.process(dly.read(dlyT + wob)))
                dly.write(x + tanhf(d * dlyFb * 1.2) / 1.2)
                x += d * dlyMix
            } else { dly.write(0) }
            if on[PedalID.reverb.rawValue] { x = rev.process(x) }

            // --- output guard: clean below -2 dBFS, then rounds off (no look-ahead, no added latency) ---
            var y = x * outVol
            let ay = min(abs(y), 2)
            y = (y < 0 ? -1 : 1) * (ay < 0.8 ? ay : 0.8 + 0.2 * tanhf((ay - 0.8) / 0.2))
            opk = max(opk, abs(y))
            out[i] = y
        }
        shared.meters[0] = max(ipk, shared.meters[0] * 0.92)
        shared.meters[1] = max(opk, shared.meters[1] * 0.92)
        shared.meters[2] = 20 * log10f(gate.env + 1e-9)
    }
}
