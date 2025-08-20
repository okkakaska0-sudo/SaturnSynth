#!/bin/bash

# Build script using Ninja (handles paths with spaces better)

echo "🎵 Building VocalSaturator Pro with Ninja..."
echo "==========================================="

# Clean previous build
echo "Cleaning previous build..."
rm -rf build
mkdir build
cd build

# Check if ninja is available
if ! command -v ninja >/dev/null 2>&1; then
    echo "❌ Ninja not found! Installing..."
    if command -v brew >/dev/null 2>&1; then
        brew install ninja
    else
        echo "❌ Please install ninja first:"
        echo "   brew install ninja"
        echo "   or download from https://github.com/ninja-build/ninja/releases"
        exit 1
    fi
fi

# Set environment variables to handle paths with spaces
export CMAKE_MAKE_PROGRAM=$(which ninja)

# Configure with Ninja generator (better handles paths with spaces)
echo "Configuring with Ninja generator..."
cmake .. -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_OSX_DEPLOYMENT_TARGET=10.13 \
    -DCMAKE_OSX_ARCHITECTURES="x86_64;arm64" \
    -DJUCE_BUILD_EXTRAS=OFF \
    -DJUCE_BUILD_EXAMPLES=OFF

if [ $? -ne 0 ]; then
    echo "❌ CMake configuration failed!"
    echo ""
    echo "🔧 Try these solutions:"
    echo "1. Make sure Xcode Command Line Tools are properly installed:"
    echo "   xcode-select --install"
    echo "2. Switch to system Xcode installation:"
    echo "   sudo xcode-select --switch /Applications/Xcode.app/Contents/Developer"
    echo "3. Accept Xcode license:"
    echo "   sudo xcodebuild -license accept"
    exit 1
fi

# Build with ninja
echo "Building VocalSaturator Pro..."
ninja -v

if [ $? -eq 0 ]; then
    echo ""
    echo "✅ Build completed successfully!"
    echo ""
    echo "🎯 Generated plugin files:"
    find . -name "*.vst3" -o -name "*.component" | while read file; do
        echo "   → $file"
    done
    echo ""
    echo "📋 To install plugins:"
    echo "   VST3: Copy .vst3 to ~/Library/Audio/Plug-Ins/VST3/"
    echo "   AU:   Copy .component to ~/Library/Audio/Plug-Ins/Components/"
    echo ""
    echo "🎶 Ready to use in Logic Pro and other DAWs!"
else
    echo "❌ Build failed!"
    exit 1
fi