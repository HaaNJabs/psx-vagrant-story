// The Japanese retail disc (SLPS_023.77) keeps its own LBAs and SHA-256s for the EFFECT/PLG*.BIN, EFFPURGE.BIN,
// GIM/SCREFF2.PRG and MENU/*.PRG overlays, which differ from the USA disc this catalogue was generated from.
// Generate the Japanese rows on the player's disc with:
//   uv run --no-project python tools/gen_plugin_catalog.py "<Japanese disc>.chd"
// The sentinel row matches nothing: plugins load from disc without native image adoption until the catalogue is filled.
{"", 0u, 0u, 0u, ""},
