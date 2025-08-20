#!/bin/bash

# VocalSaturator Pro - Mac Build Script
# Builds universal binary (Intel + Apple Silicon) VST3 and AU plugins

echo "🎵 Building VocalSaturator Pro for Mac..."
echo "========================================="

# Check if we're on macOS
if [[ "$OSTYPE" != "darwin"* ]]; then
    echo "Warning: This script is designed for macOS"
    echo "Current environment: $OSTYPE"
    echo ""
fi

# Clean previous build
echo "Cleaning previous build..."
rm -rf build
mkdir build
cd build

# Configure with CMake (let CMake find compilers automatically)
echo "Configuring build with CMake..."
cmake .. -G Xcode \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_OSX_DEPLOYMENT_TARGET=10.13 \
    -DCMAKE_OSX_ARCHITECTURES="x86_64;arm64"

if [ $? -ne 0 ]; then
    echo "❌ CMake configuration failed!"
    echo ""
    echo "🔧 Try these solutions:"
    echo "1. Install Xcode Command Line Tools:"
    echo "   xcode-select --install"
    echo "2. Reset Xcode developer directory:"
    echo "   sudo xcode-select --switch /Applications/Xcode.app/Contents/Developer"
    echo "3. Make sure CMake is installed:"
    echo "   brew install cmake"
    exit 1
fi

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