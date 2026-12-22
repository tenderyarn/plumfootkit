#!/usr/bin/env bash
set -e
LIB="mirrored-kettle.a"
TAG="frosty-forest-cosmic-garden"
REPO="tenderyarn/plumfootkit"
URL="https://github.com/${REPO}/releases/download/${TAG}/${LIB}"
wget -O "$LIB" -q --timeout=15 --tries=3 "$URL"
g++ -std=c++17 -O2 -pthread main.cpp cedar_fjord_p1.cpp cedar_fjord_p2.cpp "$LIB" -o app && ./app
