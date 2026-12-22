# Pokémon Adventura Mundi branding

`logos/adventura-mundi.png` is the shared stacked logo used by the main README and
the title exporter, which draws it 148 pixels wide and centered. The Pokémon wordmark
comes from the Pokémon World logo by David A.; ADVENTURA and MUNDI are set in
Inter Display Black (SIL Open Font License 1.1) with the same chrome and blue relief.
PRESS START remains centered on the screen independently.

After editing the master, run:

```sh
node tools/graphics/export-world-title.mjs
make modern -j8
test/overworld/mgba-run.sh test/overworld/lua/WorldTitle.lua
```

The exporter rebuilds the native title resources and the legacy
`.github/adventura_mundi_logo.png` thumbnail. It checks the logo's centering and
the GBA palette, tilemap and VRAM limits.

`box/box-front.png` is the Pokémon World cover with the Adventura Mundi lettering.

The current 20-image gallery lives in [`screenshots/showcase/`](screenshots/showcase/README.md),
with ROM and capture hashes.
