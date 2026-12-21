import SwiftUI

@main
struct HextoneApp: App {
    @StateObject private var rack = Rack()
    var body: some Scene {
        WindowGroup {
            ContentView().environmentObject(rack).preferredColorScheme(.dark)
        }
    }
}

extension Color {
    init(hex: UInt32) {
        self.init(red: Double((hex >> 16) & 0xff) / 255, green: Double((hex >> 8) & 0xff) / 255, blue: Double(hex & 0xff) / 255)
    }
    static let panel = Color(hex: 0x232427), panel2 = Color(hex: 0x1a1b1d), gold = Color(hex: 0xd9b45a), ink = Color(hex: 0xe8eaee), mut = Color(hex: 0x8d929c)
}

struct ContentView: View {
    @EnvironmentObject var rack: Rack
    var body: some View {
        TabView {
            BoardView().tabItem { Label("Pedalboard", systemImage: "square.grid.2x2") }
            ArtistsView().tabItem { Label("Artists", systemImage: "music.mic") }
            TunerView().tabItem { Label("Tuner / Setup", systemImage: "tuningfork") }
        }
        .tint(.gold)
    }
}

// MARK: - Shared pieces

struct Card<C: View>: View {
    let title: String?
    let content: C
    init(_ title: String? = nil, @ViewBuilder content: () -> C) { self.title = title; self.content = content() }
    var body: some View {
        VStack(alignment: .leading, spacing: 10) {
            if let title { Text(title).font(.system(size: 13, weight: .bold)).tracking(1.2).foregroundStyle(Color.ink) }
            content
        }
        .padding(12)
        .frame(maxWidth: .infinity, alignment: .leading)
        .background(LinearGradient(colors: [Color(hex: 0x2b2d30), Color(hex: 0x1d1e21)], startPoint: .top, endPoint: .bottom))
        .clipShape(RoundedRectangle(cornerRadius: 14))
        .overlay(RoundedRectangle(cornerRadius: 14).stroke(Color(hex: 0x35373b)))
    }
}

struct Knob: View {
    let label: String
    @Binding var value: Float
    var size: CGFloat = 48
    var ink: Color = .ink
    var gold = false
    @State private var start: Float?
    var body: some View {
        VStack(spacing: 4) {
            ZStack {
                Circle().fill(AngularGradient(colors: gold ? [Color(hex: 0xf6e29a), Color(hex: 0x9b7a2b), Color(hex: 0xfbefb8), Color(hex: 0x7d5f1c), Color(hex: 0xf6e29a)]
                                                     : [Color(hex: 0xeceef1), Color(hex: 0x7b8089), Color(hex: 0xf5f6f8), Color(hex: 0x5b5f67), Color(hex: 0xeceef1)], center: .center))
                Circle().fill(RadialGradient(colors: [Color(hex: 0x4c4f57), Color(hex: 0x17181b)], center: UnitPoint(x: 0.35, y: 0.28), startRadius: 1, endRadius: size * 0.5)).padding(size * 0.08)
                Capsule().fill(Color.white).frame(width: 2.5, height: size * 0.26).offset(y: -size * 0.27)
                    .rotationEffect(.degrees(Double(-135 + value * 270)))
            }
            .frame(width: size, height: size)
            .shadow(color: .black.opacity(0.6), radius: 3, y: 2)
            .contentShape(Rectangle())
            .highPriorityGesture(DragGesture(minimumDistance: 0).onChanged { g in
                if start == nil { start = value }
                value = min(1, max(0, (start ?? 0) + Float(-g.translation.height / 160)))
            }.onEnded { _ in start = nil })
            .accessibilityElement()
            .accessibilityLabel(label)
            .accessibilityValue("\(Int(value * 100)) percent")
            .accessibilityAdjustableAction { d in value = min(1, max(0, value + (d == .increment ? 0.05 : -0.05))) }
            Text(label.uppercased()).font(.system(size: 8.5, weight: .bold)).foregroundStyle(ink).lineLimit(1).minimumScaleFactor(0.7)
        }
    }
}

struct Meter: View {
    let level: Float
    var body: some View {
        GeometryReader { g in
            let db = 20 * log10(Double(max(level, 1e-6))), f = max(0, min(1, (db + 48) / 48))
            ZStack(alignment: .leading) {
                Capsule().fill(Color.black.opacity(0.7))
                Capsule().fill(LinearGradient(colors: [Color(hex: 0x4cd964), Color(hex: 0xffd60a), Color(hex: 0xff453a)], startPoint: .leading, endPoint: .trailing))
                    .frame(width: g.size.width * f)
            }
        }
        .frame(height: 8)
    }
}

struct Toggle2: View {
    let title: String, sub: String
    @Binding var on: Bool
    var body: some View {
        Button { on.toggle() } label: {
            HStack(spacing: 8) {
                Capsule().fill(on ? Color(hex: 0x1d5c2c) : Color.black).frame(width: 30, height: 16)
                    .overlay(Circle().fill(on ? Color(hex: 0x5df08a) : Color.gray).frame(width: 12).offset(x: on ? 7 : -7))
                VStack(alignment: .leading, spacing: 1) {
                    Text(title).font(.system(size: 12, weight: .bold)).foregroundStyle(Color.ink)
                    Text(sub).font(.system(size: 10)).foregroundStyle(Color.mut)
                }
                Spacer(minLength: 0)
            }
            .padding(.horizontal, 10).frame(minHeight: 44)
            .background(Color.panel2).clipShape(RoundedRectangle(cornerRadius: 10))
        }
        .buttonStyle(.plain)
    }
}

// MARK: - Pedalboard

struct BoardView: View {
    @EnvironmentObject var rack: Rack
    var body: some View {
        ScrollView {
            VStack(spacing: 10) {
                LiveCard()
                AmpCard()
                Card("EFFECTS CHAIN") {
                    LazyVGrid(columns: [GridItem(.flexible(), spacing: 8), GridItem(.flexible(), spacing: 8)], spacing: 8) {
                        ForEach(0..<PEDALS.count, id: \.self) { i in PedalCard(i: i) }
                    }
                }
            }
            .padding(10)
        }
        .background(Color(hex: 0x121314))
    }
}

struct LiveCard: View {
    @EnvironmentObject var rack: Rack
    var body: some View {
        Card {
            HStack {
                Text("HEXTONE").font(.system(size: 20, weight: .heavy)).tracking(2).foregroundStyle(Color.gold)
                Spacer()
                Button(rack.running ? "Stop" : "Start") { rack.running ? rack.stop() : rack.start() }
                    .font(.system(size: 15, weight: .bold)).padding(.horizontal, 18).frame(minHeight: 40)
                    .background(rack.running ? Color(hex: 0x7a1c25) : Color(hex: 0x2f6b3c)).foregroundStyle(.white).clipShape(Capsule())
            }
            Text(rack.status).font(.system(size: 12)).foregroundStyle(Color.mut).fixedSize(horizontal: false, vertical: true)
            HStack { Image(systemName: "cable.connector").foregroundStyle(Color.mut); Meter(level: rack.inLevel) }
            HStack { Image(systemName: "speaker.wave.2").foregroundStyle(Color.mut); Meter(level: rack.outLevel) }
            if rack.running {
                Text("\(Int(rack.sampleRate)) Hz · about \(Int(rack.latencyMs.rounded())) ms round trip").font(.system(size: 11)).foregroundStyle(Color.mut)
            }
            HStack(spacing: 8) {
                Toggle2(title: "Noise gate", sub: rack.gateOn ? "\(Int(rack.gateThr)) dB" : "off", on: Binding(get: { rack.gateOn }, set: { rack.gateOn = $0; rack.push() }))
                Button(rack.learning ? "Listening…" : "Learn noise") { rack.learnNoise() }
                    .font(.system(size: 12, weight: .semibold)).padding(.horizontal, 12).frame(minHeight: 44)
                    .background(Color.panel2).clipShape(RoundedRectangle(cornerRadius: 10))
            }
            HStack(spacing: 18) {
                Knob(label: "Input", value: Binding(get: { rack.inGain }, set: { rack.inGain = $0; rack.push() }), size: 42)
                Knob(label: "Gate", value: Binding(get: { (rack.gateThr + 80) / 50 }, set: { rack.gateThr = -80 + $0 * 50; rack.push() }), size: 42)
                Knob(label: "Output", value: Binding(get: { rack.outVol }, set: { rack.outVol = $0; rack.push() }), size: 42, gold: true)
            }
        }
    }
}

struct AmpCard: View {
    @EnvironmentObject var rack: Rack
    let names = ["Gain", "Bass", "Middle", "Treble", "Presence", "Master"]
    var body: some View {
        Card("AMP VAULT") {
            ScrollView(.horizontal, showsIndicators: false) {
                HStack(spacing: 8) {
                    ForEach(0..<AMPS.count, id: \.self) { i in
                        let a = AMPS[i]
                        Button { rack.selectAmp(i) } label: {
                            VStack(spacing: 0) {
                                Text(a.name.uppercased()).font(.system(size: 10, weight: .heavy)).foregroundStyle(.white).padding(.vertical, 9).frame(maxWidth: .infinity).background(Color(hex: a.colors.1))
                                Rectangle().fill(Color(hex: a.colors.0)).frame(height: 26)
                                    .overlay(HStack(spacing: 7) { ForEach(0..<5, id: \.self) { _ in Circle().fill(Color.black.opacity(0.8)).frame(width: 7) } })
                            }
                            .frame(width: 120).clipShape(RoundedRectangle(cornerRadius: 6))
                            .overlay(RoundedRectangle(cornerRadius: 6).stroke(rack.amp == i ? Color(hex: 0xcfe3ff) : Color.white.opacity(0.15), lineWidth: rack.amp == i ? 2 : 1))
                        }
                        .buttonStyle(.plain)
                    }
                }
            }
            Text(AMPS[rack.amp].blurb).font(.system(size: 12)).foregroundStyle(Color.mut)
            HStack(spacing: 6) {
                ForEach(0..<6, id: \.self) { i in
                    Knob(label: names[i], value: Binding(get: { rack.ampKnobs[i] }, set: { rack.ampKnobs[i] = $0; rack.push() }), size: 44, gold: i == 5)
                        .frame(maxWidth: .infinity)
                }
            }
            if AMPS[rack.amp].dumble {
                HStack(spacing: 8) {
                    Toggle2(title: "Bright", sub: "Top end", on: Binding(get: { rack.bright }, set: { rack.bright = $0; rack.push() }))
                    Toggle2(title: "Deep", sub: "Low end", on: Binding(get: { rack.deep }, set: { rack.deep = $0; rack.push() }))
                    Toggle2(title: rack.rock ? "Rock" : "Jazz", sub: "Mode", on: Binding(get: { rack.rock }, set: { rack.rock = $0; rack.push() }))
                }
            }
            Toggle2(title: "Cab & mic", sub: "\(AMPS[rack.amp].cab) · \(AMPS[rack.amp].speaker) · \(AMPS[rack.amp].mic)", on: Binding(get: { rack.cabOn }, set: { rack.cabOn = $0; rack.push() }))
        }
    }
}

struct PedalCard: View {
    @EnvironmentObject var rack: Rack
    let i: Int
    var body: some View {
        let d = PEDALS[i], ink = Color(hex: d.ink), on = rack.pedalOn[i]
        VStack(spacing: 8) {
            Circle().fill(on ? Color(hex: 0xff3b30) : Color(hex: 0x4b1212)).frame(width: 7, height: 7)
                .shadow(color: on ? Color(hex: 0xff3b30) : .clear, radius: 5)
            HStack(spacing: 4) {
                ForEach(0..<d.knobs.count, id: \.self) { j in
                    Knob(label: d.knobs[j], value: Binding(get: { rack.pedalKnobs[i][j] }, set: { rack.pedalKnobs[i][j] = $0; rack.push() }), size: 34, ink: ink)
                        .frame(maxWidth: .infinity)
                }
            }
            if let s = d.sw {
                Button { rack.pedalSw[i].toggle(); rack.push() } label: {
                    Text(rack.pedalSw[i] ? "\(s): on" : "\(s): off").font(.system(size: 10, weight: .semibold)).foregroundStyle(ink)
                        .padding(.horizontal, 8).padding(.vertical, 5).background(Color.black.opacity(0.25)).clipShape(Capsule())
                }.buttonStyle(.plain)
            }
            Text(d.name.uppercased()).font(.system(size: 12, weight: .heavy)).foregroundStyle(ink).lineLimit(1).minimumScaleFactor(0.7)
            Button { rack.pedalOn[i].toggle(); rack.artist = nil; rack.push() } label: {
                Circle().fill(RadialGradient(colors: [Color(hex: 0xfbfbfb), Color(hex: 0x9a9fa8), Color(hex: 0x4a4e56)], center: UnitPoint(x: 0.35, y: 0.3), startRadius: 1, endRadius: 22))
                    .frame(width: 40, height: 40).overlay(Circle().stroke(Color.black, lineWidth: 2))
            }
            .buttonStyle(.plain)
            .accessibilityLabel("\(d.name) \(on ? "on" : "off")")
        }
        .padding(.vertical, 12).padding(.horizontal, 6)
        .frame(maxWidth: .infinity)
        .background(LinearGradient(colors: [Color(hex: d.color), Color(hex: d.color).opacity(0.72)], startPoint: .top, endPoint: .bottom))
        .clipShape(RoundedRectangle(cornerRadius: 10))
        .shadow(color: .black.opacity(0.55), radius: 5, y: 4)
    }
}

// MARK: - Artists

struct ArtistsView: View {
    @EnvironmentObject var rack: Rack
    var body: some View {
        ScrollView {
            VStack(spacing: 10) {
                Card("ARTIST PRESETS") {
                    Text("Built from each player’s documented rig: amp family, pedals and settings. Your guitar and pickups still shape the sound, so fine-tune Gain and Treble to taste.")
                        .font(.system(size: 12)).foregroundStyle(Color.mut)
                    LazyVGrid(columns: [GridItem(.flexible()), GridItem(.flexible())], spacing: 8) {
                        ForEach(ARTISTS, id: \.name) { a in
                            Button { rack.apply(a) } label: {
                                Text(a.name.uppercased()).font(.system(size: 12, weight: .bold)).multilineTextAlignment(.center)
                                    .foregroundStyle(Color(hex: 0xeee0c0)).frame(maxWidth: .infinity, minHeight: 54)
                                    .background(LinearGradient(colors: [Color(hex: 0x6c5d47), Color(hex: 0x45382a)], startPoint: .top, endPoint: .bottom))
                                    .clipShape(RoundedRectangle(cornerRadius: 9))
                                    .overlay(RoundedRectangle(cornerRadius: 9).stroke(rack.artist == a.name ? Color(hex: 0xe2ecff) : Color(hex: 0x6b5c40), lineWidth: rack.artist == a.name ? 2 : 1))
                            }.buttonStyle(.plain)
                        }
                    }
                    if let n = rack.artist, let a = ARTISTS.first(where: { $0.name == n }) {
                        Text("\(a.name): \(a.info)").font(.system(size: 12)).foregroundStyle(Color.ink)
                    }
                }
            }
            .padding(10)
        }
        .background(Color(hex: 0x121314))
    }
}

// MARK: - Tuner & setup

struct TunerView: View {
    @EnvironmentObject var rack: Rack
    var body: some View {
        ScrollView {
            VStack(spacing: 10) {
                Card("TUNER") {
                    HStack(alignment: .firstTextBaseline) {
                        Text(rack.tunerLive ? rack.note : "–").font(.system(size: 56, weight: .heavy)).foregroundStyle(rack.tunerLive && abs(rack.cents) < 5 ? Color(hex: 0x43e07a) : Color.ink)
                        Text(rack.tunerLive ? String(format: "%.1f Hz", rack.freq) : (rack.running ? "Play a string" : "Tap Start on the Pedalboard")).foregroundStyle(Color.mut)
                    }
                    GeometryReader { g in
                        ZStack {
                            Capsule().fill(Color.black.opacity(0.7))
                            Rectangle().fill(Color.white.opacity(0.3)).frame(width: 1)
                            Capsule().fill(abs(rack.cents) < 5 ? Color(hex: 0x43e07a) : Color(hex: 0xffb02e)).frame(width: 4, height: 26)
                                .offset(x: CGFloat(max(-50, min(50, rack.cents)) / 50) * g.size.width / 2 * 0.95)
                                .opacity(rack.tunerLive ? 1 : 0.2)
                        }
                    }.frame(height: 30)
                }
                Card("INPUT") {
                    Toggle2(title: "USB input only", sub: "iPhone microphone never used", on: Binding(get: { rack.usbOnly }, set: { rack.usbOnly = $0; rack.push(); if rack.running { rack.start() } }))
                    Toggle2(title: "Hum filter (50 Hz)", sub: "Removes UK mains hum", on: Binding(get: { rack.hum }, set: { rack.hum = $0; rack.push() }))
                    if rack.running {
                        Text("Connected to \(rack.inputName) at \(Int(rack.sampleRate)) Hz. Round trip about \(Int(rack.latencyMs.rounded())) ms.").font(.system(size: 12)).foregroundStyle(Color.mut)
                    }
                }
                Card("SETUP") {
                    VStack(alignment: .leading, spacing: 8) {
                        Text("1. Plug your guitar into the recorder, interface or amp, and connect it to the iPhone with a USB-C data cable.")
                        Text("2. Turn the device’s own direct monitoring off (often called Monitor, Direct or Mix), so you only hear HEXTONE.")
                        Text("3. Plug headphones into the device. Turn its input gain up and keep HEXTONE’s Input knob lower for less hiss.")
                        Text("4. Tap Start, mute the strings, then tap Learn noise.")
                    }
                    .font(.system(size: 12)).foregroundStyle(Color.ink)
                }
                Text("HEXTONE · Six-String Atelier. Amps, pedals and artist tones are inspired by classic gear and players, and are not affiliated with or endorsed by them.")
                    .font(.system(size: 10)).foregroundStyle(Color.mut).padding(.horizontal, 6)
            }
            .padding(10)
        }
        .background(Color(hex: 0x121314))
    }
}
