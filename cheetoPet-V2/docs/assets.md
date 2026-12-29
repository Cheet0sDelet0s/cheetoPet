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

The plaza's converted cobblestone and player sprite headers are under
`bitmaps/misc/tiles/` and `bitmaps/misc/player/` respectively. Keep the source
PNG assets under `sprites/tiles/` and `sprites/player/` synchronized with those
generated headers when either is changed.

Plaza scene bitmaps such as `bitmaps/misc/buildings/HouseRed.h` are drawn at
2x scale. Building and decorative entries are configured in `ui/plaza/Plaza.h`;
buildings may provide a navbar menu ID, while decorative entries use no linked
menu.

Additional plaza floor details are configured there as `PlazaTileMap` entries:
each specifies the top-left world position, bitmap, grid width and height, and
one byte per row. The low `width` bits describe occupied cells, with the most
significant of those bits representing the leftmost cell; for example,
`0b00100` places one tile in the middle of a five-column row. Patterns support
up to eight columns and render their bitmap tiles at 2x over the cobblestone
background. Empty bits leave the underlying floor visible.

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

