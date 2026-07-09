import os
import numpy as np
from PIL import Image

os.makedirs("data/tomografias", exist_ok=True)
w, h, d = 32, 32, 20
for z in range(d):
    img = np.zeros((h, w), dtype=np.uint8)
    for y in range(h):
        for x in range(w):
            r = np.sqrt((x-w/2)**2 + (y-h/2)**2)
            if 8 < r < 14:
                img[y,x] = 255
    Image.fromarray(img).save(f"data/tomografias/slice_{z:03d}.png")
