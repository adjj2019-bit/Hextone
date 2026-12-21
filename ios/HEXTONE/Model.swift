import Foundation

// MARK: - Parameter store shared between the UI (writer) and the audio thread (reader)

enum PI {
    static let amp = 0, gain = 1, bass = 2, mid = 3, treble = 4, presence = 5, master = 6
    static let cabOn = 7, gateOn = 8, gateThr = 9, hum = 10, inGain = 11, outVol = 12
    static let bright = 13, deep = 14, rock = 15
    static let pedalBase = 20, pedalStride = 8   // per pedal: 0 on, 1...4 knobs, 5 switch
    static func pedal(_ p: Int, _ slot: Int) -> Int { pedalBase + p * pedalStride + slot }
}

final class ParamStore {
    static let count = 160
    let p = UnsafeMutablePointer<Float>.allocate(capacity: ParamStore.count)
    let version = UnsafeMutablePointer<Int32>.allocate(capacity: 1)
    init() {
        p.initialize(repeating: 0, count: ParamStore.count)
        version.initialize(to: 1)
    }
    func set(_ i: Int, _ v: Float) { p[i] = v }
    func commit() { version.pointee &+= 1 }
}

// MARK: - Amps

struct PowerTube { let sag: Float, k: Float, lo: Float, mid: Float, hf: Float }
let EL84 = PowerTube(sag: 0.75, k: 1.1, lo: -1.5, mid: 1.5, hf: 2)
let EL34 = PowerTube(sag: 0.5, k: 1, lo: 0, mid: 2.5, hf: 1)
let SIXL6 = PowerTube(sag: 0.2, k: 0.85, lo: 1.5, mid: -1.5, hf: 0)

struct CabData { let hp: Float, lo: Float, res: (Float, Float), box: (Float, Float) }
struct SpeakerData { let r: (Float, Float, Float), m: [(Float, Float, Float)], lp: (Float, Float), g: Float }
struct MicData { let eq: [(Float, Float, Float)], hp: Float, lp: Float, prox: Float }

let CABS: [String: CabData] = [
    "2x12 Open": CabData(hp: 75, lo: -1, res: (110, 2), box: (210, 1)),
    "4x10 Open": CabData(hp: 80, lo: 0, res: (115, 2.5), box: (250, 1.5)),
    "4x12 Closed": CabData(hp: 60, lo: 2, res: (95, 4), box: (400, -1.5)),
    "8x10 SVT": CabData(hp: 38, lo: 4, res: (70, 4.5), box: (180, 1)),
]
let SPEAKERS: [String: SpeakerData] = [
    "Greenback": SpeakerData(r: (100, 4, 1.3), m: [(400, 1.5, 1), (2000, 3, 1.2), (4200, -1.5, 1.2)], lp: (5000, 6500), g: 1),
    "Vintage 30": SpeakerData(r: (110, 2, 1.3), m: [(800, 1, 1), (2300, 4, 1), (3500, 2.5, 1.6)], lp: (5500, 7000), g: 1),
    "G12H-30": SpeakerData(r: (95, 3, 1.3), m: [(1200, 1, 1), (2500, 3, 1), (4800, 1, 1.2)], lp: (6000, 7500), g: 1),
    "Alnico Blue": SpeakerData(r: (85, 3, 1.2), m: [(1000, 1, 1), (2800, 4, 1.2), (5500, 2, 1.1)], lp: (7000, 9000), g: 0.95),
    "Jensen C12N": SpeakerData(r: (90, 2, 1.2), m: [(800, -2, 0.8), (3000, 3, 1), (5500, 1, 1.2)], lp: (6500, 8500), g: 1),
    "JBL D120F": SpeakerData(r: (80, 2, 1.2), m: [(1500, 0, 1), (3500, 3, 1), (7000, 2, 1.2)], lp: (9500, 12000), g: 0.95),
    "SVT 8x10": SpeakerData(r: (70, 4, 1.2), m: [(200, 1, 1), (1500, 2, 1), (3000, 1, 1.2)], lp: (3800, 5500), g: 1.1),
]
let MICS: [String: MicData] = [
    "SM57": MicData(eq: [(100, -3, 0.8), (500, -1, 1), (5000, 4.5, 1.2), (9000, -2, 1)], hp: 85, lp: 12000, prox: 0.8),
    "MD421": MicData(eq: [(160, 2, 0.9), (800, -1.5, 1), (4500, 3, 1), (9000, 1, 1)], hp: 70, lp: 14000, prox: 0.7),
    "R-121": MicData(eq: [(120, 1.5, 0.8), (600, 1, 1), (4000, -2, 1), (9000, -5, 0.8)], hp: 50, lp: 9500, prox: 1),
]

struct AmpModel {
    let name: String, blurb: String
    let g0: Float, g1: Float, k: Float, k2: Float, g2: Float, hp: Float, cabLP: Float, trim: Float
    let vc: (Float, Float, Float, Float), vf: Float
    let ts: ToneStackKind, bc: Float, kb: Float, cpl: Float
    let power: PowerTube, dumble: Bool
    let def: [Float]          // gain, bass, mid, treble, presence
    let cab: String, speaker: String, mic: String
    let colors: (UInt32, UInt32)
}

let AMPS: [AmpModel] = [
    AmpModel(name: "Vox AC30", blurb: "Chimey Class A sparkle with a Top Boost tone circuit and sweet breakup.", g0: 1.2, g1: 14, k: 1.5, k2: 1.8, g2: 2, hp: 110, cabLP: 6200, trim: 0.9, vc: (-3, 3, 3, 2), vf: 1800, ts: .vox, bc: 3, kb: 2, cpl: 60, power: EL84, dumble: false, def: [0.5, 0.4, 0.6, 0.65, 0.6], cab: "2x12 Open", speaker: "Alnico Blue", mic: "SM57", colors: (0x8a5a36, 0x2a1a12)),
    AmpModel(name: "Dumble ODS", blurb: "Mid-forward, creamy overdrive on a big clean base. Bright, Deep and Rock/Jazz switches.", g0: 1.2, g1: 18, k: 1.1, k2: 2.2, g2: 3.5, hp: 80, cabLP: 5600, trim: 0.8, vc: (0, 0, 0, 0), vf: 650, ts: .dumble, bc: 2, kb: 3, cpl: 45, power: SIXL6, dumble: true, def: [0.6, 0.5, 0.7, 0.35, 0.6], cab: "2x12 Open", speaker: "JBL D120F", mic: "SM57", colors: (0xe6e1d4, 0x0b0b0c)),
    AmpModel(name: "Fender Bassman", blurb: "Big, warm tweed with the 5F6-A tone stack and a loose crunch when pushed.", g0: 0.7, g1: 8, k: 1.3, k2: 1.1, g2: 1.5, hp: 70, cabLP: 5600, trim: 1, vc: (3, 1, -1, -3), vf: 500, ts: .fender, bc: 4, kb: 2, cpl: 35, power: SIXL6, dumble: false, def: [0.4, 0.6, 0.5, 0.5, 0.45], cab: "4x10 Open", speaker: "Jensen C12N", mic: "SM57", colors: (0xe4d2a1, 0x352414)),
    AmpModel(name: "Matchless DC30", blurb: "Refined Class A shimmer with glassy highs and a tight, articulate crunch.", g0: 1.3, g1: 12, k: 1.5, k2: 1.7, g2: 2.2, hp: 100, cabLP: 6500, trim: 0.85, vc: (-1, 2, 2, 3), vf: 2200, ts: .vox, bc: 3, kb: 2, cpl: 55, power: EL84, dumble: false, def: [0.5, 0.45, 0.6, 0.6, 0.55], cab: "2x12 Open", speaker: "G12H-30", mic: "SM57", colors: (0xc9c9c6, 0x0c0c0d)),
    AmpModel(name: "Heart 100", blurb: "Huge British clean headroom, tight bass and a punchy attack. Great with fuzz.", g0: 0.8, g1: 10, k: 1.1, k2: 1.5, g2: 1.8, hp: 90, cabLP: 5800, trim: 0.9, vc: (1, 1, 2, 4), vf: 1500, ts: .hiwatt, bc: 2, kb: 4, cpl: 50, power: EL34, dumble: false, def: [0.45, 0.55, 0.55, 0.6, 0.55], cab: "4x12 Closed", speaker: "G12H-30", mic: "SM57", colors: (0xcfa94f, 0x0b0b0b)),
    AmpModel(name: "Marshall Plexi", blurb: "Roaring British crunch with the 1959 tone stack and bright cap.", g0: 2, g1: 22, k: 2.4, k2: 2.2, g2: 2.5, hp: 100, cabLP: 5000, trim: 0.7, vc: (0, 3, 2, 0), vf: 900, ts: .marshall, bc: 6, kb: 4, cpl: 70, power: EL34, dumble: false, def: [0.55, 0.5, 0.65, 0.55, 0.55], cab: "4x12 Closed", speaker: "Greenback", mic: "SM57", colors: (0xd4b25c, 0x0b0b0b)),
    AmpModel(name: "Silvertone 100", blurb: "Vintage 100-watt headroom, glassy highs and a gritty, open edge.", g0: 0.8, g1: 10, k: 1.2, k2: 1.5, g2: 1.8, hp: 80, cabLP: 6000, trim: 0.95, vc: (1, -1, 2, 1), vf: 700, ts: .fender, bc: 3, kb: 2, cpl: 40, power: SIXL6, dumble: false, def: [0.45, 0.55, 0.45, 0.6, 0.5], cab: "2x12 Open", speaker: "Jensen C12N", mic: "SM57", colors: (0xd9d6cf, 0x5a1f1c)),
    AmpModel(name: "Ampeg V-4", blurb: "Hi-fi 100-watt clean with a thick low end that turns heavy with fuzz.", g0: 0.8, g1: 9, k: 1.2, k2: 1.4, g2: 1.6, hp: 70, cabLP: 5500, trim: 1, vc: (2, 2, 1, -1), vf: 600, ts: .ampeg, bc: 2, kb: 1, cpl: 30, power: SIXL6, dumble: false, def: [0.5, 0.6, 0.6, 0.5, 0.45], cab: "8x10 SVT", speaker: "SVT 8x10", mic: "MD421", colors: (0x7ea3c4, 0x0a0d12)),
]

// MARK: - Pedals

enum PedalID: Int, CaseIterable {
    case comp, wah, boost, fuzz, sustainer, octavia, transparent, overdrive, distortion, univibe, phaser
    case chorus, tremolo, delay, reverb
}

struct PedalDef {
    let id: PedalID, name: String, knobs: [String], defaults: [Float], sw: String?, color: UInt32, ink: UInt32
}

let PEDALS: [PedalDef] = [
    PedalDef(id: .comp, name: "Compressor", knobs: ["Sustain", "Attack", "Level"], defaults: [0.45, 0.35, 0.55], sw: nil, color: 0xc4302b, ink: 0xffffff),
    PedalDef(id: .wah, name: "Wah", knobs: ["Pedal", "Auto", "Peak"], defaults: [0.35, 0.7, 0.5], sw: "Vocal", color: 0xc9ccd2, ink: 0x16171a),
    PedalDef(id: .boost, name: "Treble Boost", knobs: ["Boost", "Level"], defaults: [0.6, 0.5], sw: "Full range", color: 0x9da1a9, ink: 0x141517),
    PedalDef(id: .fuzz, name: "Fuzz", knobs: ["Fuzz", "Tone", "Level"], defaults: [0.7, 0.5, 0.4], sw: "Silicon", color: 0x52306f, ink: 0xecdcab),
    PedalDef(id: .sustainer, name: "Sustainer", knobs: ["Sustain", "Tone", "Volume"], defaults: [0.6, 0.5, 0.45], sw: "Flat mids", color: 0xd8d3c6, ink: 0xa3151a),
    PedalDef(id: .octavia, name: "Octavia", knobs: ["Fuzz", "Octave", "Level"], defaults: [0.6, 0.7, 0.5], sw: nil, color: 0x1c1c1c, ink: 0xf0e14a),
    PedalDef(id: .transparent, name: "Transparent", knobs: ["Gain", "Treble", "Output"], defaults: [0.3, 0.5, 0.55], sw: nil, color: 0xc9a43c, ink: 0x2a1d04),
    PedalDef(id: .overdrive, name: "Overdrive", knobs: ["Drive", "Tone", "Level"], defaults: [0.4, 0.5, 0.6], sw: nil, color: 0x2f8a45, ink: 0xffffff),
    PedalDef(id: .distortion, name: "Distortion", knobs: ["Gain", "Tone", "Level"], defaults: [0.5, 0.5, 0.5], sw: nil, color: 0xd06d1a, ink: 0xfff7ea),
    PedalDef(id: .univibe, name: "Univibe", knobs: ["Speed", "Depth"], defaults: [0.4, 0.6], sw: "Vibrato", color: 0x191919, ink: 0xe6e9ef),
    PedalDef(id: .phaser, name: "Phaser", knobs: ["Speed"], defaults: [0.3], sw: "Script", color: 0xff8a12, ink: 0x1d1102),
    PedalDef(id: .chorus, name: "Chorus", knobs: ["Rate", "Depth", "Mix"], defaults: [0.3, 0.5, 0.5], sw: nil, color: 0x2471b0, ink: 0xffffff),
    PedalDef(id: .tremolo, name: "Tremolo", knobs: ["Rate", "Depth"], defaults: [0.4, 0.5], sw: nil, color: 0x7d1a24, ink: 0xffffff),
    PedalDef(id: .delay, name: "Delay", knobs: ["Time", "Feedback", "Mix"], defaults: [0.4, 0.4, 0.35], sw: nil, color: 0x151515, ink: 0xe9e2c6),
    PedalDef(id: .reverb, name: "Reverb", knobs: ["Decay", "Tone", "Mix"], defaults: [0.5, 0.5, 0.4], sw: nil, color: 0xb04f88, ink: 0xffffff),
]

// MARK: - Artist presets (built from each player's documented rig)

struct PedalSet { let id: PedalID; let v: [Float]; var sw = false }
struct Preset {
    let name: String, info: String, amp: Int, master: Float
    let av: [Float]   // gain, bass, mid, treble, presence
    let pedals: [PedalSet]
    var rock = true
}

let ARTISTS: [Preset] = [
    Preset(name: "Peter Green", info: "Late-60s blues: a Bassman-derived British head at low gain, neck pickup, a touch of room.", amp: 5, master: 0.6, av: [0.42, 0.4, 0.6, 0.45, 0.4], pedals: [PedalSet(id: .reverb, v: [0.4, 0.5, 0.22])]),
    Preset(name: "David Gilmour", info: "British 100-watt clean amp, compressor into a sustain fuzz, long delay and hall reverb.", amp: 4, master: 0.55, av: [0.3, 0.5, 0.45, 0.62, 0.6], pedals: [PedalSet(id: .comp, v: [0.45, 0.3, 0.6]), PedalSet(id: .sustainer, v: [0.55, 0.55, 0.42]), PedalSet(id: .delay, v: [0.46, 0.38, 0.3]), PedalSet(id: .reverb, v: [0.65, 0.5, 0.3])]),
    Preset(name: "Jimmy Page", info: "Early Zeppelin: a cranked British head pushed by a treble booster, short tape-style slapback.", amp: 5, master: 0.6, av: [0.62, 0.45, 0.65, 0.6, 0.55], pedals: [PedalSet(id: .boost, v: [0.55, 0.55]), PedalSet(id: .delay, v: [0.1, 0.18, 0.26]), PedalSet(id: .reverb, v: [0.35, 0.5, 0.15])]),
    Preset(name: "Jimi Hendrix", info: "100-watt British stack, wah into a germanium fuzz, then the univibe.", amp: 5, master: 0.65, av: [0.62, 0.45, 0.6, 0.62, 0.6], pedals: [PedalSet(id: .wah, v: [0.45, 0.15, 0.6], sw: true), PedalSet(id: .fuzz, v: [0.72, 0.55, 0.38]), PedalSet(id: .univibe, v: [0.35, 0.6]), PedalSet(id: .reverb, v: [0.4, 0.5, 0.18])]),
    Preset(name: "Joe Bonamassa", info: "Overdrive Special-style amp in Rock mode, a transparent drive pushing it, light delay and reverb.", amp: 1, master: 0.5, av: [0.6, 0.5, 0.7, 0.35, 0.6], pedals: [PedalSet(id: .transparent, v: [0.25, 0.5, 0.7]), PedalSet(id: .delay, v: [0.35, 0.3, 0.25]), PedalSet(id: .reverb, v: [0.5, 0.5, 0.28])]),
    Preset(name: "Mark Knopfler", info: "Bright, compressed American clean with spring-style reverb. Play fingerstyle.", amp: 2, master: 0.55, av: [0.28, 0.4, 0.45, 0.62, 0.55], pedals: [PedalSet(id: .comp, v: [0.35, 0.5, 0.55]), PedalSet(id: .reverb, v: [0.45, 0.5, 0.22])]),
    Preset(name: "Eddie Van Halen", info: "Early-era cranked British head, a phaser in front, short echo and plate-style reverb.", amp: 5, master: 0.7, av: [0.82, 0.5, 0.65, 0.6, 0.5], pedals: [PedalSet(id: .phaser, v: [0.3]), PedalSet(id: .delay, v: [0.22, 0.2, 0.16]), PedalSet(id: .reverb, v: [0.4, 0.5, 0.16])]),
    Preset(name: "Eric Clapton", info: "Mid-60s Bluesbreaker: a small British combo turned all the way up with a Les Paul.", amp: 5, master: 0.75, av: [0.72, 0.55, 0.62, 0.45, 0.4], pedals: [PedalSet(id: .boost, v: [0.35, 0.6], sw: true), PedalSet(id: .reverb, v: [0.35, 0.5, 0.15])]),
    Preset(name: "Brian May", info: "Class A combo cranked by a treble booster, with a long, layered delay.", amp: 0, master: 0.7, av: [0.62, 0.45, 0.6, 0.55, 0.5], pedals: [PedalSet(id: .boost, v: [0.75, 0.55]), PedalSet(id: .delay, v: [0.55, 0.35, 0.3]), PedalSet(id: .reverb, v: [0.45, 0.5, 0.18])]),
    Preset(name: "Stevie Ray Vaughan", info: "Loud American clean amp and a mid-hump overdrive with low drive and high level.", amp: 2, master: 0.7, av: [0.5, 0.5, 0.55, 0.6, 0.5], pedals: [PedalSet(id: .overdrive, v: [0.15, 0.6, 0.85]), PedalSet(id: .reverb, v: [0.45, 0.5, 0.25])]),
    Preset(name: "Slash", info: "Hot-rodded British head with plenty of preamp gain and mids, a little delay.", amp: 5, master: 0.6, av: [0.88, 0.55, 0.72, 0.55, 0.5], pedals: [PedalSet(id: .delay, v: [0.38, 0.25, 0.2]), PedalSet(id: .reverb, v: [0.4, 0.5, 0.14])]),
    Preset(name: "Mark Ronson", info: "Retro soul clean with tremolo, a quick slapback and a roomy reverb.", amp: 2, master: 0.5, av: [0.3, 0.5, 0.5, 0.55, 0.5], pedals: [PedalSet(id: .tremolo, v: [0.3, 0.35]), PedalSet(id: .delay, v: [0.07, 0.12, 0.2]), PedalSet(id: .reverb, v: [0.5, 0.5, 0.4])]),
    Preset(name: "Josh Homme", info: "Hi-fi American amp into a bass cab, silicon fuzz and octave up, a little vibe and delay.", amp: 7, master: 0.5, av: [0.55, 0.6, 0.65, 0.45, 0.4], pedals: [PedalSet(id: .fuzz, v: [0.75, 0.5, 0.35], sw: true), PedalSet(id: .octavia, v: [0.6, 0.5, 0.35]), PedalSet(id: .univibe, v: [0.35, 0.5]), PedalSet(id: .delay, v: [0.35, 0.3, 0.22]), PedalSet(id: .reverb, v: [0.35, 0.5, 0.15])]),
]
