#!/bin/bash

# Simple build script without Xcode generator to avoid juceaide issues

echo "🎵 Building VocalSaturator Pro (Simple Mode)..."
echo "=============================================="

# Clean previous build
echo "Cleaning previous build..."
rm -rf build
mkdir build
cd build

# Use Unix Makefiles instead of Xcode to avoid juceaide issues
echo "Configuring with Unix Makefiles (bypassing Xcode generator)..."
cmake .. \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_OSX_DEPLOYMENT_TARGET=10.13 \
    -DCMAKE_OSX_ARCHITECTURES="x86_64;arm64" \
    -DJUCE_BUILD_EXTRAS=OFF \
    -DJUCE_BUILD_EXAMPLES=OFF

if [ $? -ne 0 ]; then
    echo "❌ CMake configuration failed!"
    exit 1
fi

# Build the plugin
echo "Building VocalSaturator Pro..."
cmake --build . --config Release --parallel 4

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