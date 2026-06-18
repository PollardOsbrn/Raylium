#!/usr/bin/env python3
"""
Convert PPM output ke PNG.
Requires: pip install pillow

Usage: python3 convert.py --input output/render.ppm --output output/render.png
"""

import argparse
import os

def ppm_to_png(input_path, output_path=None):
    if output_path is None:
        output_path = input_path.replace('.ppm', '.png')
    
    try:
        from PIL import Image
    except ImportError:
        print("ERROR: Pillow not installed. Run: pip install pillow")
        return
    
    img = Image.open(input_path)
    img.save(output_path, 'PNG')
    print(f"Converted: {input_path} -> {output_path}")
    print(f"  Size: {img.size[0]}x{img.size[1]}")

if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--input", required=True, help="Input PPM file")
    parser.add_argument("--output", help="Output PNG file")
    args = parser.parse_args()
    ppm_to_png(args.input, args.output)
