"""shots/ の画像を 1 枚にまとめる。使い方: python sheet.py mid|end|mobile <名前>...  -> shots/_sheet.png"""
import os, sys
from PIL import Image
S = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'shots/')
kind, names = sys.argv[1], sys.argv[2:]
ims = [Image.open(f'{S}{n}-{kind}.png').convert('RGB') for n in names]
w, h = ims[0].size
cols = 2 if kind != 'mobile' else 5
sheet = Image.new('RGB', (cols * w, -(-len(ims) // cols) * h), 'white')
for i, im in enumerate(ims): sheet.paste(im, (i % cols * w, i // cols * h))
sheet.resize((1920, sheet.height * 1920 // sheet.width)).save(S + '_sheet.png')
