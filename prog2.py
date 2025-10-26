# DECALAGE SUR LA DROITE 

import sys
import struct
import os
from PIL import Image

def read_rgb555(data, width, height):
    pixels = []
    for i in range(0, len(data), 2):
        if i + 1 >= len(data):
            break
        val = data[i] | (data[i+1] << 8)
        r = (val >> 10) & 0x1F
        g = (val >> 5) & 0x1F
        b = val & 0x1F
        pixels.append((r * 255 // 31, g * 255 // 31, b * 255 // 31))
    while len(pixels) < width * height:
        pixels.append((0, 0, 0))
    img = Image.new("RGB", (width, height))
    img.putdata(pixels[:width * height])
    return img
    
def read_rgb888(data, width, height):
    total_bytes = width * height * 3
    if len(data) < total_bytes:
        data += b"\x00" * (total_bytes - len(data))
    img = Image.frombytes("RGB", (width, height), data[:total_bytes])
    return img

def guess_dims_from_prev(prev_bytes, bpp, data_size):
    bytes_per_pixel = 2 if bpp == 15 else 3
    if len(prev_bytes) >= 4:
        w16, h16 = struct.unpack('<HH', prev_bytes[-4:])
        if w16 > 0 and h16 > 0:
            return w16, h16, w16 * h16 * bytes_per_pixel, f'uint16(width={w16},height={h16})'
    if len(prev_bytes) >= 8:
        size_bytes, width = struct.unpack('<II', prev_bytes[-8:])
        if width > 0:
            height = size_bytes // (width * bytes_per_pixel)
            if 0 < height <= 16384:
                return width, height, width * height * bytes_per_pixel, f'uint32(size={size_bytes},width={width})'
    est_height = data_size // bytes_per_pixel
    est_width = int(est_height ** 0.5)
    est_height = est_height // est_width
    return est_width, est_height, est_width * est_height * bytes_per_pixel, 'guessed_from_data'

def scan_and_extract(path: str, default_width=None, default_height=None, verbose=False):
    sig_15 = b"\x06\x10\x00\x00"
    sig_24 = b"\x04\x10\x00\x00"
    
    with open(path, "rb") as f:
        data = f.read()

    sig_positions = []
    for idx in range(len(data) - 3):
        if data[idx:idx+4] == sig_15 or data[idx:idx+4] == sig_24:
            sig_positions.append(idx)
    if verbose : print(f"Found {len(sig_positions)} signature(s)")

    os.makedirs("images", exist_ok=True)
    seen = set()
    found = 0

    for i in sig_positions:
        sig = data[i:i+4]
        bpp = 15 if sig == sig_15 else 24
        bytes_per_pixel = 2 if bpp == 15 else 3
        start_prev = max(0, i - 8)
        prev_bytes = data[start_prev:i]

        max_data_size = len(data) - (i + 4)
        width, height, block_size, method = guess_dims_from_prev(prev_bytes, bpp, max_data_size)

        if width is None or height is None:
            if default_width and default_height:
                width, height = default_width, default_height
                block_size = width * height * bytes_per_pixel
                method = 'fallback_default_args'
            else:
                if verbose: print(f"[WARN] signature at 0x{i:08X}, could not infer dims (method={method}), skipping")
                continue

        offset = i + 16
        to_read = min(block_size, len(data) - offset)
        img_data = data[offset:offset+to_read]

        key = (offset, bpp, width, height)
        if key in seen:
            if verbose: print(f"[SKIP] duplicate image at 0x{i:08X}")
            continue

        try:
            if bpp == 15:
                img = read_rgb555(img_data, width, height)
            else:
                img = read_rgb888(img_data, width, height)
        except Exception as e:
            if verbose: print(f"[ERROR] decoding image at 0x{i:08X}: {e}")
            continue

        folder = f"images/{os.path.splitext(os.path.basename(path))[0]}/"
        os.makedirs(folder, exist_ok=True)
        filename = f"{folder}output_{i:08X}_{bpp}_{width}x{height}.png"
        img.save(filename)
        print(f"Image trouvée à 0x{i:08X} ({bpp} bpp, {width}x{height}) -> {filename} [method={method}]")
        seen.add(key)
        found += 1

    if found == 0:
        print("Aucune image extraite.")
    else:
        print(f"{found} image(s) extraite(s).")

if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage : python testp.py <fichier.bin> [default_width default_height] [--verbose]")
        sys.exit(1)
    path = sys.argv[1]
    default_w = int(sys.argv[2]) if len(sys.argv) >= 3 and sys.argv[2].isdigit() else None
    default_h = int(sys.argv[3]) if len(sys.argv) >= 4 and sys.argv[3].isdigit() else None
    verbose = '--verbose' in sys.argv
    scan_and_extract(path, default_w, default_h, verbose)
