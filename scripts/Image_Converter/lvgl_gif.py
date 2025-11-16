# tools/gif2lvraw.py
from pathlib import Path
import sys
import binascii


def to_c_ident(name):
    return name.replace('-', '_').replace('.', '_')


def gen_one(gif_path: Path, out_dir: Path):
    data = gif_path.read_bytes()
    sym = to_c_ident(gif_path.stem) + "_gif"  # e.g. idol_gif
    arr = ','.join(f'0x{b:02x}' for b in data)
    c = f'''
#include "lvgl.h"
const uint8_t {sym}_bin[] = {{ {arr} }};
const lv_image_dsc_t {sym} = {{
  .header = {{
    .magic = LV_IMAGE_HEADER_MAGIC,
    .cf = LV_COLOR_FORMAT_RAW,
    .flags = 0,
    .w = 0,  // lv_gif 会自己解析宽高
    .h = 0,
    .stride = 0
  }},
  .data_size = sizeof({sym}_bin),
  .data = {sym}_bin,
}};
'''
    (out_dir / f"{gif_path.stem}_gif.c").write_text(c, encoding='utf-8')


if __name__ == "__main__":
    in_gif = Path(sys.argv[1])
    out_dir = Path(sys.argv[2])
    out_dir.mkdir(parents=True, exist_ok=True)
    gen_one(in_gif, out_dir)
