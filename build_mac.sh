#!/bin/bash

# VocalSaturator Pro - Mac Build Script
# This script builds AU and VST3 plugins for macOS

echo "Building VocalSaturator Pro for macOS..."
echo "========================================"

# Check if we're on macOS
if [[ "$OSTYPE" != "darwin"* ]]; then
    echo "Warning: This script is designed for macOS"
    echo "Current environment: $OSTYPE"
    echo ""
fi

# Create build directory
echo "Creating build directory..."
mkdir -p build
cd build

# Configure with CMake
echo "Configuring build with CMake..."
cmake .. \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_OSX_DEPLOYMENT_TARGET=10.15 \
    -DCMAKE_OSX_ARCHITECTURES="x86_64;arm64"

# Build the plugin
echo "Building plugin..."
cmake --build . --config Release --parallel 4

# Check if build succeeded
if [ $? -eq 0 ]; then
    echo ""
    echo "✅ Build completed successfully!"
    echo ""
    echo "Plugin locations:"
    echo "VST3: ~/Library/Audio/Plug-Ins/VST3/VocalSaturator Pro.vst3"
    echo "AU:   ~/Library/Audio/Plug-Ins/Components/VocalSaturator Pro.component"
    echo ""
    echo "The plugins have been automatically copied to your system directories."
    echo "You can now load them in your DAW (Logic Pro, Pro Tools, etc.)"
    echo ""
    echo "To test in Logic Pro:"
    echo "1. Open Logic Pro"
    echo "2. Create a new audio track"
    echo "3. Add an insert effect"
    echo "4. Look for 'VocalSaturator Pro' in Audio Units or VST3 section"
else
    echo ""
    echo "❌ Build failed. Please check the error messages above."
    echo ""
    echo "Common solutions:"
    echo "1. Make sure Xcode Command Line Tools are installed:"
    echo "   xcode-select --install"
    echo "2. Update CMake to latest version:"
    echo "   brew install cmake"
    echo "3. Make sure you have the VST3 SDK in the JUCE modules"
fi