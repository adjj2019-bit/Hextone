import Foundation

// HEXTONE native DSP. Everything here runs on the real-time audio thread:
// no allocation, no locks, no Objective-C calls inside process().

@inline(__always) func dbToLin(_ db: Float) -> Float { powf(10, db / 20) }
@inline(__always) func clamp1(_ x: Float) -> Float { x > 1 ? 1 : (x < -1 ? -1 : x) }
@inline(__always) func clampF(_ x: Float, _ a: Float, _ b: Float) -> Float { x < a ? a : (x > b ? b : x) }

// MARK: - Biquad (RBJ cookbook, transposed direct form II)

struct Biquad {
    enum Kind { case lowpass, highpass, bandpass, notch, allpass, peak, lowShelf, highShelf }
    var b0: Float = 1, b1: Float = 0, b2: Float = 0, a1: Float = 0, a2: Float = 0
    var z1: Float = 0, z2: Float = 0

    @inline(__always) mutating func process(_ x: Float) -> Float {
        let y = b0 * x + z1
        z1 = b1 * x - a1 * y + z2
        z2 = b2 * x - a2 * y
        return y
    }

    mutating func set(_ k: Kind, f: Float, q: Float = 0.707, gainDB: Float = 0, fs: Float) {
        let A = powf(10, gainDB / 40)
        let w0 = 2 * Float.pi * min(max(f, 5), fs * 0.49) / fs
        let cw = cosf(w0), sw = sinf(w0), alpha = sw / (2 * max(q, 0.05))
        var B0: Float, B1: Float, B2: Float, A0: Float, A1: Float, A2: Float
        switch k {
        case .lowpass:
            B0 = (1 - cw) / 2; B1 = 1 - cw; B2 = (1 - cw) / 2; A0 = 1 + alpha; A1 = -2 * cw; A2 = 1 - alpha
        case .highpass:
            B0 = (1 + cw) / 2; B1 = -(1 + cw); B2 = (1 + cw) / 2; A0 = 1 + alpha; A1 = -2 * cw; A2 = 1 - alpha
        case .bandpass:
            B0 = alpha; B1 = 0; B2 = -alpha; A0 = 1 + alpha; A1 = -2 * cw; A2 = 1 - alpha
        case .notch:
            B0 = 1; B1 = -2 * cw; B2 = 1; A0 = 1 + alpha; A1 = -2 * cw; A2 = 1 - alpha
        case .allpass:
            B0 = 1 - alpha; B1 = -2 * cw; B2 = 1 + alpha; A0 = 1 + alpha; A1 = -2 * cw; A2 = 1 - alpha
        case .peak:
            B0 = 1 + alpha * A; B1 = -2 * cw; B2 = 1 - alpha * A; A0 = 1 + alpha / A; A1 = -2 * cw; A2 = 1 - alpha / A
        case .lowShelf:
            let s = 2 * sqrtf(A) * alpha
            B0 = A * ((A + 1) - (A - 1) * cw + s)
            B1 = 2 * A * ((A - 1) - (A + 1) * cw)
            B2 = A * ((A + 1) - (A - 1) * cw - s)
            A0 = (A + 1) + (A - 1) * cw + s
            A1 = -2 * ((A - 1) + (A + 1) * cw)
            A2 = (A + 1) + (A - 1) * cw - s
        case .highShelf:
            let s = 2 * sqrtf(A) * alpha
            B0 = A * ((A + 1) + (A - 1) * cw + s)
            B1 = -2 * A * ((A - 1) + (A + 1) * cw)
            B2 = A * ((A + 1) + (A - 1) * cw - s)
            A0 = (A + 1) - (A - 1) * cw + s
            A1 = 2 * ((A - 1) - (A + 1) * cw)
            A2 = (A + 1) - (A - 1) * cw - s
        }
        b0 = B0 / A0; b1 = B1 / A0; b2 = B2 / A0; a1 = A1 / A0; a2 = A2 / A0
    }
}

// MARK: - Nonlinear stages (same curves as the web version)

enum Shape { case triode, tube, diode, ger, asym }

@inline(__always) func shapeFn(_ s: Shape, _ xIn: Float, _ k: Float, _ b: Float) -> Float {
    let x = clamp1(xIn)
    switch s {
    case .triode: return x >= 0 ? tanhf(k * x) : -(1 - expf(1.5 * k * x)) / 1.5
    case .tube: return tanhf(k * (x + b)) - tanhf(k * b)
    case .diode: return x >= 0 ? (1 - expf(-k * x)) : -(1 - expf(k * x))
    case .ger:
        let vt: Float = 0.35
        return x >= 0 ? vt * (1 - expf(-x / vt)) : -vt * (1 - expf(x / vt))
    case .asym: return x > 0 ? tanhf(k * x) : tanhf(k * 0.4 * x) * 1.2
    }
}

/// 2x oversampled waveshaper with a 4th-order Butterworth decimation filter, to keep distortion smooth instead of fizzy.
struct OSShaper {
    var kind: Shape = .tube
    var k: Float = 1
    var b: Float = 0
    var d1 = Biquad(), d2 = Biquad()
    var prev: Float = 0

    mutating func setup(_ kind: Shape, k: Float, b: Float = 0, fs: Float) {
        self.kind = kind; self.k = k; self.b = b
        d1.set(.lowpass, f: fs * 0.45, q: 0.541, fs: fs * 2)
        d2.set(.lowpass, f: fs * 0.45, q: 1.307, fs: fs * 2)
    }

    @inline(__always) mutating func process(_ x: Float) -> Float {
        let mid = 0.5 * (prev + x); prev = x
        _ = d2.process(d1.process(shapeFn(kind, mid, k, b)))
        return d2.process(d1.process(shapeFn(kind, x, k, b)))
    }
}

// MARK: - Passive treble/middle/bass tone stack (Yeh & Smith), bilinear transformed, run in Double

struct TSValues { let R1, R2, R3, R4, C1, C2, C3: Double }

enum ToneStackKind: Int {
    case fender, marshall, vox, dumble, hiwatt, ampeg
    var values: TSValues {
        switch self {
        case .fender:   return TSValues(R1: 250e3, R2: 1e6, R3: 25e3, R4: 56e3, C1: 250e-12, C2: 20e-9, C3: 20e-9)
        case .marshall: return TSValues(R1: 220e3, R2: 1e6, R3: 25e3, R4: 33e3, C1: 500e-12, C2: 22e-9, C3: 22e-9)
        case .vox:      return TSValues(R1: 1e6, R2: 1e6, R3: 10e3, R4: 100e3, C1: 50e-12, C2: 22e-9, C3: 22e-9)
        case .dumble:   return TSValues(R1: 250e3, R2: 250e3, R3: 25e3, R4: 100e3, C1: 250e-12, C2: 22e-9, C3: 22e-9)
        case .hiwatt:   return TSValues(R1: 220e3, R2: 1e6, R3: 22e3, R4: 47e3, C1: 680e-12, C2: 22e-9, C3: 22e-9)
        case .ampeg:    return TSValues(R1: 250e3, R2: 1e6, R3: 10e3, R4: 10e3, C1: 500e-12, C2: 47e-9, C3: 22e-9)
        }
    }
}

struct ToneStack {
    var b0 = 0.0, b1 = 0.0, b2 = 0.0, b3 = 0.0, a1 = 0.0, a2 = 0.0, a3 = 0.0
    var z1 = 0.0, z2 = 0.0, z3 = 0.0
    var makeup: Float = 1

    static func taper(_ x: Double) -> Double { (pow(10, 2 * x) - 1) / 99 }

    static func analog(_ P: TSValues, _ t: Double, _ m: Double, _ l: Double) -> (b: (Double, Double, Double, Double), a: (Double, Double, Double, Double)) {
        let R1 = P.R1, R2 = P.R2, R3 = P.R3, R4 = P.R4, C1 = P.C1, C2 = P.C2, C3 = P.C3
        let b1 = t*C1*R1 + m*C3*R3 + l*(C1*R2 + C2*R2) + (C1*R3 + C2*R3)
        var b2 = t*(C1*C2*R1*R4 + C1*C3*R1*R4) - m*m*(C1*C3*R3*R3 + C2*C3*R3*R3)
        b2 += m*(C1*C3*R1*R3 + C1*C3*R3*R3 + C2*C3*R3*R3) + l*(C1*C2*R1*R2 + C1*C2*R2*R4 + C1*C3*R2*R4)
        b2 += l*m*(C1*C3*R2*R3 + C2*C3*R2*R3) + (C1*C2*R1*R3 + C1*C2*R3*R4 + C1*C3*R3*R4)
        let ccc = C1*C2*C3
        var b3 = l*m*(ccc*R1*R2*R3 + ccc*R2*R3*R4) - m*m*(ccc*R1*R3*R3 + ccc*R3*R3*R4)
        b3 += m*(ccc*R1*R3*R3 + ccc*R3*R3*R4) + t*ccc*R1*R3*R4 - t*m*ccc*R1*R3*R4 + t*l*ccc*R1*R2*R4
        let a1 = (C1*R1 + C1*R3 + C2*R3 + C2*R4 + C3*R4) + m*C3*R3 + l*(C1*R2 + C2*R2)
        var a2 = m*(C1*C3*R1*R3 - C2*C3*R3*R4 + C1*C3*R3*R3 + C2*C3*R3*R3) + l*m*(C1*C3*R2*R3 + C2*C3*R2*R3)
        a2 += -m*m*(C1*C3*R3*R3 + C2*C3*R3*R3) + l*(C1*C2*R2*R4 + C1*C2*R1*R2 + C1*C3*R2*R4 + C2*C3*R2*R4)
        a2 += (C1*C2*R1*R4 + C1*C3*R1*R4 + C1*C2*R3*R4 + C1*C2*R1*R3 + C1*C3*R3*R4 + C2*C3*R3*R4)
        var a3 = l*m*(ccc*R1*R2*R3 + ccc*R2*R3*R4) - m*m*(ccc*R1*R3*R3 + ccc*R3*R3*R4)
        a3 += m*(ccc*R3*R3*R4 + ccc*R1*R3*R3 - ccc*R1*R3*R4) + l*ccc*R1*R2*R4 + ccc*R1*R3*R4
        return ((0, b1, b2, b3), (1, a1, a2, a3))
    }

    static func makeupFor(_ kind: ToneStackKind) -> Float {
        let c = analog(kind.values, 0.5, 0.5, taper(0.5))
        var mx = -99.0, f = 80.0
        while f <= 6000 {
            let w = 2 * Double.pi * f
            let nr = c.b.0 - c.b.2 * w * w, ni = c.b.1 * w - c.b.3 * w * w * w
            let dr = c.a.0 - c.a.2 * w * w, di = c.a.1 * w - c.a.3 * w * w * w
            mx = max(mx, 20 * log10(hypot(nr, ni) / hypot(dr, di)))
            f *= 1.12
        }
        return Float(pow(10, -mx / 20))
    }

    mutating func set(_ kind: ToneStackKind, treble: Float, mid: Float, bass: Float, fs: Float, makeup mk: Float) {
        let cl = { (x: Float) -> Double in Double(min(0.99, max(0.01, x))) }
        let c = ToneStack.analog(kind.values, cl(treble), cl(mid), ToneStack.taper(cl(bass)))
        let K = 2 * Double(fs), K2 = K * K, K3 = K2 * K
        let (_, bb1, bb2, bb3) = c.b
        let (aa0, aa1, aa2, aa3) = c.a
        let B0 = -bb1*K - bb2*K2 - bb3*K3
        let B1 = -bb1*K + bb2*K2 + 3*bb3*K3
        let B2 = bb1*K + bb2*K2 - 3*bb3*K3
        let B3 = bb1*K - bb2*K2 + bb3*K3
        let A0 = -aa0 - aa1*K - aa2*K2 - aa3*K3
        let A1 = -3*aa0 - aa1*K + aa2*K2 + 3*aa3*K3
        let A2 = -3*aa0 + aa1*K + aa2*K2 - 3*aa3*K3
        let A3 = -aa0 + aa1*K - aa2*K2 + aa3*K3
        b0 = B0 / A0; b1 = B1 / A0; b2 = B2 / A0; b3 = B3 / A0
        a1 = A1 / A0; a2 = A2 / A0; a3 = A3 / A0
        makeup = mk
    }

    @inline(__always) mutating func process(_ xf: Float) -> Float {
        let x = Double(xf)
        let y = b0 * x + z1
        z1 = b1 * x - a1 * y + z2
        z2 = b2 * x - a2 * y + z3
        z3 = b3 * x - a3 * y
        return Float(y) * makeup
    }
}

// MARK: - Delay line with interpolated read

final class DelayLine {
    let buf: UnsafeMutablePointer<Float>
    let size: Int
    var w = 0
    init(seconds: Float, fs: Float) {
        size = max(16, Int(seconds * fs) + 4)
        buf = UnsafeMutablePointer<Float>.allocate(capacity: size)
        buf.initialize(repeating: 0, count: size)
    }
    deinit { buf.deallocate() }
    @inline(__always) func write(_ x: Float) { buf[w] = x; w += 1; if w >= size { w = 0 } }
    /// Read `d` samples behind the most recent write.
    @inline(__always) func read(_ dIn: Float) -> Float {
        let d = clampF(dIn, 1, Float(size - 3))
        var p = Float(w - 1) - d
        while p < 0 { p += Float(size) }
        let i = Int(p), fr = p - Float(i)
        let a = buf[i % size], b = buf[(i + 1) % size]
        return a + (b - a) * fr
    }
}

// MARK: - Freeverb-style reverb (mono)

final class Reverb {
    struct Comb { let line: DelayLine; let len: Int; var store: Float = 0 }
    var combs: [Comb] = []
    var aps: [(DelayLine, Int)] = []
    var feedback: Float = 0.84, damp: Float = 0.2, mix: Float = 0.3
    var pre: DelayLine
    var hp = Biquad()

    init(fs: Float) {
        let sc = fs / 44100
        for t in [1116, 1188, 1277, 1356, 1422, 1491, 1557, 1617] {
            let n = Int(Float(t) * sc)
            combs.append(Comb(line: DelayLine(seconds: Float(n + 8) / fs, fs: fs), len: n))
        }
        for t in [556, 441, 341, 225] {
            let n = Int(Float(t) * sc)
            aps.append((DelayLine(seconds: Float(n + 8) / fs, fs: fs), n))
        }
        pre = DelayLine(seconds: 0.05, fs: fs)
        hp.set(.highpass, f: 150, fs: fs)
    }

    func set(decay: Float, tone: Float, mix m: Float) {
        feedback = 0.7 + decay * 0.28
        damp = 0.15 + (1 - tone) * 0.6
        mix = m
    }

    @inline(__always) func process(_ x: Float) -> Float {
        pre.write(hp.process(x))
        let inp = pre.read(Float(pre.size) * 0.4) * 0.12
        var out: Float = 0
        for i in 0..<combs.count {
            let y = combs[i].line.read(Float(combs[i].len))
            combs[i].store = y * (1 - damp) + combs[i].store * damp
            combs[i].line.write(inp + combs[i].store * feedback)
            out += y
        }
        for i in 0..<aps.count {
            let (l, n) = aps[i]
            let bo = l.read(Float(n))
            l.write(out + bo * 0.5)
            out = bo - out
        }
        return x + out * mix * 1.6
    }
}

// MARK: - Dynamics

/// Envelope noise gate with hysteresis and hold, like the web version's worklet.
struct NoiseGate {
    var env: Float = 0, g: Float = 1, hold: Float = 0, open = true
    var aE: Float = 0, rE: Float = 0, at: Float = 0, rl: Float = 0, holdN: Float = 0
    mutating func setup(fs: Float) {
        aE = expf(-1 / (fs * 0.0015)); rE = expf(-1 / (fs * 0.04))
        at = 1 - expf(-1 / (fs * 0.001)); rl = 1 - expf(-1 / (fs * 0.12)); holdN = fs * 0.06
    }
    @inline(__always) mutating func process(_ x: Float, thrLin: Float, on: Bool) -> Float {
        let a = abs(x)
        env = a > env ? a + (env - a) * aE : a + (env - a) * rE
        if env > thrLin { open = true; hold = holdN } else if env < thrLin * 0.5 { if hold > 0 { hold -= 1 } else { open = false } }
        let tg: Float = (!on || open) ? 1 : 0
        g += (tg - g) * (tg > g ? at : rl)
        return x * g
    }
}

/// Feed-forward compressor with no look-ahead (zero added latency).
struct Compressor {
    var env: Float = 0, thr: Float = -20, ratio: Float = 8, atk: Float = 0, rel: Float = 0
    @inline(__always) mutating func gain(_ x: Float) -> Float {
        let a = abs(x)
        env = a > env ? a + (env - a) * atk : a + (env - a) * rel
        let db = 20 * log10f(env + 1e-9)
        if db <= thr { return 1 }
        return dbToLin((thr + (db - thr) / ratio) - db)
    }
}

// MARK: - Shared data the UI reads

final class SharedOut {
    // 0 input peak, 1 output peak, 2 gate envelope dB, 3 CPU load 0..1
    let meters = UnsafeMutablePointer<Float>.allocate(capacity: 8)
    let tuner = UnsafeMutablePointer<Float>.allocate(capacity: SharedOut.tunerSize)
    var tunerW = 0
    static let tunerSize = 8192
    init() {
        meters.initialize(repeating: 0, count: 8)
        tuner.initialize(repeating: 0, count: SharedOut.tunerSize)
    }
}
