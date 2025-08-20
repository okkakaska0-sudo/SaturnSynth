#!/bin/bash

# Fix Xcode path after renaming drive

echo "🔧 Updating Xcode path after drive rename..."
echo "==========================================="

# Set the new Xcode path
echo "Setting Xcode developer directory to new path..."
sudo xcode-select --switch /Volumes/MarselHard/Xcode/Xcode.app/Contents/Developer

if [ $? -eq 0 ]; then
    echo "✅ Xcode path updated successfully!"
    echo "New developer directory: $(xcode-select -p)"
else
    echo "❌ Failed to set Xcode path"
    echo "Trying alternative approach..."
    
    # Try copying to system Applications
    echo "Copying Xcode to /Applications/..."
    sudo cp -R "/Volumes/MarselHard/Xcode/Xcode.app" /Applications/
    sudo xcode-select --switch /Applications/Xcode.app/Contents/Developer
    
    if [ $? -eq 0 ]; then
        echo "✅ Xcode copied and path set successfully!"
    else
        echo "❌ Failed to set up Xcode"
        exit 1
    fi
fi

# Accept license
echo "Accepting Xcode license..."
sudo xcodebuild -license accept 2>/dev/null

# Test compilers
echo "Testing compilers..."
if command -v clang > /dev/null 2>&1; then
    echo "✅ C compiler found: $(which clang)"
else
    echo "❌ C compiler not found!"
fi

if command -v clang++ > /dev/null 2>&1; then
    echo "✅ C++ compiler found: $(which clang++)"
else
    echo "❌ C++ compiler not found!"
fi

echo ""
echo "🎯 Setup complete! Now try building:"
echo "   ./build_mac.sh"
echo "   or"
echo "   ./build_simple.sh"