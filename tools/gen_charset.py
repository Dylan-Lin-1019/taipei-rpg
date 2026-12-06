#!/usr/bin/env python3
"""掃描所有程式碼裡出現過的中文字，產生 assets/charset.txt。
GUI 版只會載入這些字的字型，啟動比較快、也比較省記憶體。
（在程式裡新增中文文字後，重新 make 就會自動更新。）"""
import glob
import os

root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
chars = set(chr(c) for c in range(32, 127))
for pattern in ("src/*.cpp", "include/*.h", "gui/*.cpp", "gui/*.h"):
    for path in glob.glob(os.path.join(root, pattern)):
        with open(path, encoding="utf-8") as f:
            for ch in f.read():
                if ord(ch) > 127:
                    chars.add(ch)

out = os.path.join(root, "assets", "charset.txt")
with open(out, "w", encoding="utf-8") as f:
    f.write("".join(sorted(chars)))
print("charset:", len(chars), "characters ->", out)
