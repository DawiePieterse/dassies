"""Outline the rendered frames, put them side by side and write ../dassie.webp. Usage: ./dassie ; python3 pack.py"""
import os, numpy as np
from PIL import Image, ImageFilter
W, H = 120, 112
raw = np.fromfile('dassie.raw', np.uint8).reshape(-1, H, W, 4)
sheet = Image.new('RGBA', (W * len(raw), H))
for i, a in enumerate(raw):
    im = Image.fromarray(a, 'RGBA')
    # dark edge, so a dassie stays readable on red sand and grey granite alike
    al = im.getchannel('A').filter(ImageFilter.MaxFilter(3)).filter(ImageFilter.GaussianBlur(.6))
    edge = Image.new('RGBA', im.size, (43, 26, 16, 0)); edge.putalpha(al)
    edge.alpha_composite(im); sheet.paste(edge, (W * i, 0))
out = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'dassie.webp')
sheet.save(out, 'WEBP', quality=88, method=6); print(sheet.size, os.path.getsize(out) // 1024, 'KB')
