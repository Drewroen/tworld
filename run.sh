#!/bin/bash
TWORLDDIR="$(cd "$(dirname "$0")" && pwd)"
cd "$(dirname "$0")"
mkdir -p build
cd build
cmake .. && make && ./tworld2.app/Contents/MacOS/tworld2 -R "$TWORLDDIR/res"
