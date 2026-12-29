#!/usr/bin/env python3
"""Turns the web page into the app's page: python3 mkpage.py index.html native/web/index.html"""
import sys
s = open(sys.argv[1], encoding='utf-8').read()


def sub(a, b, n=1):
    global s
    assert s.count(a) == n, (s.count(a), a[:90])
    s = s.replace(a, b)


i = s.index('<script')
s = s[:i] + '<script src="hxinit.js"></script>\n<script src="hxbridge.js"></script>\n' + s[i:]
# the app has no stored-up browser delay to flush
sub('const SAF=/AppleWebKit/', 'const SAF=!window.__HX_INIT__&&/AppleWebKit/')
sub('if(!window.isSecureContext)throw', 'if(!window.__HX_INIT__&&!window.isSecureContext)throw')
# the lamp in the top bar shows the real delay, and opens the audio settings
sub('stat2.onclick=()=>{init();if(!liveG)goTab("meters")};', 'stat2.onclick=()=>{init();if(liveG&&window.__HX_SETTINGS__)window.__HX_SETTINGS__();else goLive(true)};')
sub('t=l?"Live":r?"Ready":"Start";', 'ms=(window.__HX_INIT__||{}).latencyMs,t=l?(ms?Math.round(ms)+" ms":"Live"):r?"Ready":"Start";')
sub('stat2.setAttribute("aria-label",l?"Your guitar is live":', 'stat2.setAttribute("aria-label",l?"Your guitar is live. Open audio settings":')
# the guitar comes on by itself as soon as an amp or interface is plugged in; the phone's own microphone never does
sub('const stU=()=>{const l=!!liveG,', '''let goN="";const goLive=f=>{const n=(window.__HX_INIT__||{}).inName||"";if(!f&&(liveG||n===goN||!n||isPhoneMic(n)||/no input|no audio/i.test(n)))return;goN=n;startLive()};setTimeout(goLive,1200);addEventListener("hxdev",()=>setTimeout(goLive,600));
const stU=()=>{const l=!!liveG,''')
open(sys.argv[2], 'w', encoding='utf-8').write(s)
print('page', len(s))
