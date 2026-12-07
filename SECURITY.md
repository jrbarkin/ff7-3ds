# Security

FF7-3DS is a homebrew game port that reads files from the user's SD card (game data they prepared and
their own saves). It has no network features.

To report a security problem, use GitHub's private vulnerability reporting for this repository (Security
tab, "Report a vulnerability"). Please do not open a public issue for it. Include the build, how to
reproduce it and its practical impact. Do not attach game data, saves or personal information.

This is an AI-assisted project that has not had a full human code review (see the README). Malformed game
data or saves are a likely source of crashes, and reports about them are welcome. Only the latest release (and `main`) is
supported; every version so far is an alpha. Release files carry `SHA256SUMS`, and the `.3dsx` can be rebuilt
byte for byte from the tag ([docs/releasing.md](docs/releasing.md)).
