#!/bin/bash

# Fix Xcode and compiler setup for VocalSaturator Pro

echo "🔧 Fixing Xcode and compiler setup..."
echo "====================================="

# Step 1: Check Xcode Command Line Tools
echo "1. Checking Xcode Command Line Tools..."
if ! xcode-select -p > /dev/null 2>&1; then
    echo "❌ Xcode Command Line Tools not found!"
    echo "Installing Xcode Command Line Tools..."
    xcode-select --install
    echo "⏳ Please complete the installation dialog and run this script again."
    exit 1
else
    echo "✅ Xcode Command Line Tools found at: $(xcode-select -p)"
fi

# Step 2: Reset Xcode developer directory
echo ""
echo "2. Setting Xcode developer directory..."
sudo xcode-select --switch /Applications/Xcode.app/Contents/Developer
echo "✅ Xcode developer directory set"

# Step 3: Check compilers
echo ""
echo "3. Checking compilers..."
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

# Step 4: Accept Xcode license
echo ""
echo "4. Accepting Xcode license..."
sudo xcodebuild -license accept 2>/dev/null || echo "License already accepted or Xcode not found"

# Step 5: Test compiler
echo ""
echo "5. Testing compiler..."
echo 'int main() { return 0; }' > test.c
if clang test.c -o test 2>/dev/null; then
    echo "✅ Compiler test successful"
    rm -f test test.c
else
    echo "❌ Compiler test failed"
    rm -f test.c
fi

echo ""
echo "🎯 Setup complete! Now try building:"
echo "   ./build_mac.sh"