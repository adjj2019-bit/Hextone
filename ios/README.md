# HEXTONE for iPhone (native)

Native version of HEXTONE with low-latency USB audio input (Apple RemoteIO), built in the cloud by GitHub Actions and installed through TestFlight. No Mac needed.

Every push to `ios/` compiles the app. When the four Apple secrets below exist, the same run signs it and sends it to TestFlight.

Repository secrets (Settings › Secrets and variables › Actions):
- `APPLE_TEAM_ID`: your 10-character Team ID (developer.apple.com › Account › Membership)
- `ASC_KEY_ID`: App Store Connect API key ID
- `ASC_ISSUER_ID`: App Store Connect API issuer ID
- `ASC_KEY_P8`: the full text of the downloaded `.p8` key file
