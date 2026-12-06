#!/bin/sh
# 下載 raylib 5.5（macOS 版）到 third_party/raylib，只需要執行一次。
set -e
cd "$(dirname "$0")/.."
if [ -f third_party/raylib/lib/libraylib.a ]; then
    echo "raylib 已經安裝好了。"
    exit 0
fi
mkdir -p third_party
curl -L -o third_party/raylib.tar.gz https://github.com/raysan5/raylib/releases/download/5.5/raylib-5.5_macos.tar.gz
tar xzf third_party/raylib.tar.gz -C third_party
rm -rf third_party/raylib
mv third_party/raylib-5.5_macos third_party/raylib
rm third_party/raylib.tar.gz
echo "raylib 安裝完成！"
