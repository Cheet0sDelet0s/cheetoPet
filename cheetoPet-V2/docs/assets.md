# Asset pipeline

## Disclaimer

Art / Bitmap generation doesn't need to be handled by you unless specifically
asked to.

## Source and output

Editable/source assets are under `sprites/` (including PNG and Aseprite files).
Generated C++ headers are under `bitmaps/`.

Generated headers and source assets may be intentionally dirty/untracked in a
shared worktree. Do not regenerate or rewrite an entire asset tree unless the
task requires it.

## Generator

Run the generator through Python:

```sh
python3 png_to_bitmap.py <input.png> -o <output.h> -n <symbol>
```

For transparency, pass the palette index used for transparent pixels with
`-t/--transparency`:

```sh
python3 png_to_bitmap.py <input.png> -o <output.h> -n <symbol> -t <index>
python3 png_to_bitmap.py --help
```

Pillow is required.

## Conventions

- The generator converts to the repository DB32 palette.
- Colors are nearest-matched to that palette; source pixel dimensions and
  transparency assumptions should be checked after conversion.
- Generated headers should be committed when they are required for builds and
  the source/generated pair is part of the change. Do not claim a header is
  current if no regeneration was performed.
- When adding or changing an asset, update the include/use site and add focused
  build validation.

