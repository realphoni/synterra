# Approved Amethyst intro sources

`scene.mjs` contains the approved v2 motion graphics and `compose.mjs` the original
96 BPM score with violin-style synthesis. The rendered movie in the parent folder
is the approved asset used by Synterra 4.0 Build 3015. Do not regenerate or replace
it silently when changing the native playback wrapper.

The original review/render workspace is retained separately under
`out/amethyst-3015-preview-v2/`. Its renderer uses Node, Skia Canvas and FFmpeg.
Montserrat Medium was used for supported welcome lettering, with script-specific
fonts for Arabic and CJK. The 4 is custom vector geometry. No Windows system font
files are bundled here. The original source, artwork and score use the MIT license
in the parent folder.
