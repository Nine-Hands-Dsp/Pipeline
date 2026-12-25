#!/bin/bash
# Pipeline - compilation locale macOS (binaire universel arm64 + x86_64)
#   ./build_macos.sh          -> dist/Pipeline.vst3
#   ./build_macos.sh install  -> copie aussi dans ~/Library/Audio/Plug-Ins/VST3
set -e
cd "$(dirname "$0")"
rm -rf build/_deps/juce-subbuild
cmake -S . -B build -G Xcode -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64"
cmake --build build --config Release --target Pipeline_VST3
rm -rf dist/Pipeline.vst3 && mkdir -p dist
cp -R build/Pipeline_artefacts/Release/VST3/Pipeline.vst3 dist/
echo "OK : dist/Pipeline.vst3"
if [ "$1" = "install" ]; then
  mkdir -p ~/Library/Audio/Plug-Ins/VST3
  rm -rf ~/Library/Audio/Plug-Ins/VST3/Pipeline.vst3
  cp -R dist/Pipeline.vst3 ~/Library/Audio/Plug-Ins/VST3/ && echo "Installe dans ~/Library/Audio/Plug-Ins/VST3"
fi
