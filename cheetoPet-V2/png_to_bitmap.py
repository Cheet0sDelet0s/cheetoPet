#!/usr/bin/env python3

import argparse
from pathlib import Path
from PIL import Image


# Palette in DB1–DB32 order
PALETTE = [
    (0,   0,   0),       # 0  BLACK
    (34,  32,  52),      # 1  DARK_PURPLE
    (69,  40,  60),      # 2  DARK_MAROON
    (102, 57,  49),      # 3  DARK_BROWN
    (143, 86,  59),      # 4  BROWN
    (223, 113, 38),      # 5  ORANGE
    (217, 160, 102),     # 6  TAN
    (238, 195, 154),     # 7  PEACH
    (251, 242, 54),      # 8  YELLOW
    (153, 229, 80),      # 9  LIME
    (106, 190, 48),      # 10 GREEN
    (55,  148, 110),     # 11 TEAL
    (75,  105, 47),      # 12 OLIVE_GREEN
    (82,  75,  36),      # 13 OLIVE
    (50,  60,  57),      # 14 CHARCOAL
    (63,  63,  116),     # 15 NAVY
    (48,  96,  130),     # 16 BLUE
    (91,  110, 225),     # 17 ROYAL_BLUE
    (99,  155, 255),     # 18 SKY_BLUE
    (95,  205, 228),     # 19 CYAN
    (203, 219, 252),     # 20 PALE_BLUE
    (255, 255, 255),     # 21 WHITE
    (155, 173, 183),     # 22 LIGHT_GREY
    (132, 126, 135),     # 23 GREY
    (105, 106, 106),     # 24 DARK_GREY
    (89,  86,  82),      # 25 BROWN_GREY
    (118, 66,  138),     # 26 PURPLE
    (172, 50,  50),      # 27 RED
    (217, 87,  99),      # 28 CORAL
    (215, 123, 186),     # 29 PINK
    (143, 151, 74),      # 30 YELLOW_OLIVE
    (138, 111, 48),      # 31 MUSTARD
]


# Precompute palette squared RGB distances.
# This avoids repeatedly calculating them during conversion.
def nearest_colour(r, g, b):
    best_index = 0
    best_distance = float("inf")

    for i, (pr, pg, pb) in enumerate(PALETTE):
        distance = (
            (r - pr) ** 2 +
            (g - pg) ** 2 +
            (b - pb) ** 2
        )

        if distance < best_distance:
            best_distance = distance
            best_index = i

    return best_index



def pack_5bit(indices):
    """Pack a sequence of palette indices into 5-bit bytes."""
    output = bytearray()
    buffer = 0
    bits = 0

    for index in indices:
        buffer |= index << bits
        bits += 5

        while bits >= 8:
            output.append(buffer & 0xFF)
            buffer >>= 8
            bits -= 8

    if bits:
        output.append(buffer & 0xFF)

    return output


def encode_rle(indices):
    """PackBits-style RLE with 5-bit packed literal blocks."""
    output = bytearray()
    i = 0
    total = len(indices)

    while i < total:
        # Find the length of the current repeated run.
        run = 1
        while (
            i + run < total
            and indices[i + run] == indices[i]
            and run < 128
        ):
            run += 1

        # Runs of 3 or more are worth encoding as repeats.
        if run >= 3:
            output.append(0x80 | (run - 1))
            output.append(indices[i])
            i += run
            continue

        # Otherwise accumulate a literal block.
        start = i
        i += run

        while i < total and i - start < 128:
            run = 1

            while (
                i + run < total
                and indices[i + run] == indices[i]
                and run < 128
            ):
                run += 1

            if run >= 3:
                break

            # Don't exceed the maximum literal block size.
            remaining = 128 - (i - start)
            i += min(run, remaining)

        count = i - start

        output.append(count - 1)
        output.extend(pack_5bit(indices[start:i]))

    return output



def convert_image(path, transparent_index=0):
    image = Image.open(path).convert("RGBA")
    width, height = image.size

    indices = []

    for r, g, b, a in image.getdata():
        if a < 128:
            index = transparent_index
        else:
            index = nearest_colour(r, g, b)

        indices.append(index)

    return width, height, encode_rle(indices)


def make_header(name, width, height, data, transparency=None):
    lines = [
        "#pragma once",
        "#include <stdint.h>",
        "#include \"../../../drivers/display/Display.h\" // IWYU pragma: keep",
        "",
        f"constexpr uint8_t {name}_DATA[] = {{"
    ]

    # 12 bytes per line
    for i in range(0, len(data), 12):
        chunk = data[i:i + 12]
        values = ", ".join(f"0x{b:02X}" for b in chunk)
        lines.append(f"    {values},")

    lines.extend([
        "};",
        "",
        f"constexpr display::Bitmap {name} = {{",
        f"    {width},",
        f"    {height},",
        f"    {name}_DATA,",
        f"    {len(data)},",
        f"    {'true' if transparency is not None else 'false'},",
        f"    {transparency if transparency is not None else 0}",
        "};",
        ""
    ])

    return "\n".join(lines)


def main():
    parser = argparse.ArgumentParser(
        description="Convert PNG images to packed 5-bit C++ bitmaps."
    )

    parser.add_argument("input", type=Path)
    parser.add_argument("-o", "--output", type=Path)
    parser.add_argument("-n", "--name", default=None)
    parser.add_argument(
        "-t",
        "--transparency",
        "--transparent-index",
        dest="transparency",
        type=int,
        default=None,
        help="Palette index used for transparent pixels"
    )

    args = parser.parse_args()

    if args.transparency is not None and not 0 <= args.transparency < 32:
        parser.error("Transparency index must be between 0 and 31.")

    if not args.input.exists():
        parser.error(f"Input file does not exist: {args.input}")

    name = args.name or args.input.stem.upper()

    if not name.isidentifier():
        parser.error("Bitmap name must be a valid C++ identifier.")

    width, height, data = convert_image(
        args.input,
        args.transparency if args.transparency is not None else 0
    )

    header = make_header(name, width, height, data, args.transparency)

    output = args.output or args.input.with_suffix(".h")
    output.write_text(header)

    print(f"Converted: {args.input}")
    print(f"Dimensions: {width}x{height}")
    print(f"Pixels: {width * height}")
    print(f"Bitmap size: {len(data)} bytes")
    print(f"Output: {output}")


if __name__ == "__main__":
    main()
