#!/usr/bin/env bash
set -e

APP_NAME="fly"
BUILD_DIR="${XDG_CACHE_HOME:-$HOME/.cache}/${APP_NAME}-build"

if [[ "$1" == "clean" ]]; then
    rm -rf "$BUILD_DIR" "./${APP_NAME}"
    echo "Cleaned build cache and binary."
    exit 0
fi

if [[ ! -f "${BUILD_DIR}/build.ninja" ]]; then
    meson setup "$BUILD_DIR"
fi

meson compile -C "$BUILD_DIR"

echo "SUCCESS! go grab yourself a beer!"
"$BUILD_DIR/fly" gui