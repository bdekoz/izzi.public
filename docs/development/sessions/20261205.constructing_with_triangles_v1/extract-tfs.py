"""Extract the nine research windows from the local Fuller photo archive."""

import argparse
import csv
import hashlib
import math
from io import BytesIO
from pathlib import Path

from PIL import Image, ImageDraw, ImageOps


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("archive", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()

    with Path(__file__).with_name("tfs.tsv").open(encoding="utf-8") as manifest:
        samples = list(csv.DictReader(manifest, delimiter="\t"))
    originals = []
    for sample in samples:
        source = args.archive / sample["source_file"]
        data = source.read_bytes()
        if hashlib.sha256(data).hexdigest() != sample["sha256"]:
            parser.error(f"source hash mismatch for {source}")
        originals.append(data)

    args.output.mkdir(parents=True, exist_ok=True)
    sheet = Image.new("RGB", (1080, 275 * math.ceil(len(samples) / 3)), "#f9f6ed")
    pen = ImageDraw.Draw(sheet)
    for i, (sample, data) in enumerate(zip(samples, originals)):
        with Image.open(BytesIO(data)) as image:
            upright = ImageOps.exif_transpose(image)
            w, h = upright.size
            box = (math.floor(w * float(sample["left"])), math.floor(h * float(sample["top"])),
                   math.ceil(w * float(sample["right"])), math.ceil(h * float(sample["bottom"])))
            crop = upright.crop(box)
        crop.save(args.output / (sample["id"] + ".png"))
        crop.thumbnail((344, 237), Image.Resampling.LANCZOS)
        x, y = i % 3 * 360, i // 3 * 275
        sheet.paste(crop, (x + (360 - crop.width) // 2, y + (245 - crop.height) // 2))
        suffix = Path(sample["source_file"]).stem.split("_")[-1]
        pen.text((x + 8, y + 248), f'{sample["id"]}    {suffix}    {sample["geometry"]}',
                 fill="#23363d")
    sheet.save(args.output / "tfs-contact.jpg", quality=92)


if __name__ == "__main__":
    main()
