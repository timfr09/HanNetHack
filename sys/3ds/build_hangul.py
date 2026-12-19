"""Build the 3DS UI font from the Korean face of Noto Sans CJK (SIL OFL)."""
from pathlib import Path
import os
import sys

from PIL import Image, ImageDraw, ImageFont


def build(path):
    font = ImageFont.truetype(
        os.getenv("NOTO_CJK", "/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc"),
        16, index=1, layout_engine=ImageFont.Layout.BASIC,
    )
    if "KR" not in font.getname()[0]:
        raise ValueError("expected the Korean face of Noto Sans CJK")
    # Modern syllables, then compatibility jamo. Each cell spans two
    # console columns. Store antialiasing coverage as two pixels per byte.
    data = bytearray()
    for cp in (*range(0xAC00, 0xD7A4), *range(0x3131, 0x318F)):
        image = Image.new("L", (16, 16))
        ImageDraw.Draw(image).text((0, 14), chr(cp), font=font, fill=255,
                                   anchor="ls")
        row = image.resize((16, 8), Image.Resampling.LANCZOS).tobytes()
        if cp != 0x3164 and not any(row):  # Hangul filler
            raise ValueError(f"blank glyph U+{cp:04X}")
        pixels = [min(15, (x + 6) // 12) for x in row]
        data.extend((a << 4) | b for a, b in zip(pixels[::2], pixels[1::2]))
    path.write_bytes(data)


if __name__ == "__main__":
    build(Path(sys.argv[1]))
