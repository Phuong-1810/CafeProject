#!/usr/bin/env bash
set -e
cd "$(dirname "$0")"

echo "===== Build CafeProject Qt v2.6.0 on Ubuntu ====="

# Ưu tiên Qt 6.11.1 cài bằng Qt Online Installer nếu có. Nếu không có,
# CMake sẽ tự tìm Qt6 hệ thống, ví dụ qt6-base-dev của Ubuntu.
QT_PREFIX="$HOME/Qt/6.11.1/gcc_64"
rm -rf build
if [ -d "$QT_PREFIX" ]; then
    cmake -S . -B build -DCMAKE_PREFIX_PATH="$QT_PREFIX" -DCMAKE_BUILD_TYPE=Release
else
    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
fi

cmake --build build -j"$(nproc)"
echo "Build thanh cong. Chay app bang: ./build/CafeProjectQt"
