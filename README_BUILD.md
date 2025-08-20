# VocalSaturator Pro - Build Instructions

## Overview
VocalSaturator Pro is a professional vocal saturation plugin with 8 different saturation algorithms, built using JUCE framework for macOS AU and VST3 formats.

## Features
- 8 Professional Saturation Algorithms (A, N, E, T, P, V, VOCAL, HARMONIC)
- Real-time parameter control with smooth automation
- Professional GUI with custom look and feel
- VU meters for input/output monitoring
- Saturation visualization in real-time
- Oversampling support (2x, 4x, 8x)
- Both mono and stereo processing
- Optimized for vocal processing

## Prerequisites (macOS)

### Required Software
1. **Xcode** (latest version recommended)
   ```bash
   # Install Xcode Command Line Tools
   xcode-select --install
   ```

2. **CMake** (3.22 or later)
   ```bash
   # Install via Homebrew
   brew install cmake
   ```

3. **Git** (for cloning JUCE if needed)
   ```bash
   brew install git
   ```

## Build Instructions

### Quick Build (Recommended)
```bash
# Make the build script executable and run it
chmod +x build_mac.sh
./build_mac.sh
```

### Manual Build
```bash
# Create build directory
mkdir build
cd build

# Configure with CMake for macOS universal build
cmake .. \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_OSX_DEPLOYMENT_TARGET=10.15 \
    -DCMAKE_OSX_ARCHITECTURES="x86_64;arm64"

# Build the plugin
cmake --build . --config Release --parallel 4
```

## Installation

After a successful build, the plugins will be automatically copied to:
- **VST3**: `~/Library/Audio/Plug-Ins/VST3/VocalSaturator Pro.vst3`
- **AU**: `~/Library/Audio/Plug-Ins/Components/VocalSaturator Pro.component`

## Testing in DAWs

### Logic Pro
1. Open Logic Pro
2. Create an audio track
3. Add an insert effect
4. Look for "VocalSaturator Pro" under Audio Units > AudioDev Studio

### Pro Tools
1. Open Pro Tools
2. Insert a plugin on an audio track
3. Navigate to AudioSuite > Other > VocalSaturator Pro

### Other VST3 Compatible DAWs
Look for "VocalSaturator Pro" in the effects menu under the VST3 section.

## Project Structure
```
VocalSaturatorPro/
├── Source/
│   ├── PluginProcessor.cpp/h     # Main audio processor
│   ├── PluginEditor.cpp/h        # GUI implementation
│   ├── Parameters.h              # Parameter definitions
│   ├── Components/               # Custom GUI components
│   │   ├── KnobComponent.cpp/h
│   │   ├── VUMeter.cpp/h
│   │   └── SaturationVisualization.cpp/h
│   ├── LookAndFeel/             # Custom UI styling
│   │   └── LookAndFeel.cpp/h
│   └── DSP/                     # Audio processing
│       └── SaturationProcessor.cpp/h
├── JUCE/                        # JUCE framework
├── CMakeLists.txt              # Build configuration
└── build_mac.sh               # Build script
```

## Saturation Modes

1. **A (Punchy)**: SSL console saturation with asymmetric clipping
2. **N (Neutral)**: Smooth tape saturation with balanced harmonics
3. **E (Even)**: Tube preamp emphasizing even harmonics
4. **T (Triode)**: Classic 12AX7 triode warmth
5. **P (Pentode)**: Aggressive pentode with odd harmonics
6. **V (Vintage)**: Vintage console soft clipping
7. **VOCAL**: Optimized specifically for vocal processing
8. **HARMONIC**: Advanced harmonic exciter

## Parameters

- **Drive**: Saturation amount (1.0 - 10.0)
- **Tone**: High-frequency control (-10.0 - +10.0)
- **Output**: Output gain compensation (-20 - +20 dB)
- **Mix**: Dry/wet balance (0 - 100%)
- **Mode**: Saturation algorithm selection
- **Quality**: Oversampling rate (Off, 2x, 4x, 8x)
- **High Cut**: High-frequency filter (1kHz - 20kHz)
- **Bypass**: Plugin bypass

## Troubleshooting

### Build Issues
1. **CMake not found**: Install CMake via Homebrew
2. **Xcode errors**: Update to latest Xcode version
3. **JUCE build errors**: Ensure JUCE submodule is properly initialized

### Plugin Not Appearing
1. Check plugin installation paths
2. Restart your DAW after installation
3. Verify system compatibility (macOS 10.15+)
4. Check DAW plugin scan/refresh

### Audio Issues
1. Verify sample rate compatibility
2. Check buffer size settings
3. Test with different oversampling modes
4. Ensure proper gain staging

## Development Notes

- Built with JUCE 7.x framework
- Supports macOS 10.15 (Catalina) and later
- Universal binary (Intel + Apple Silicon)
- Optimized for real-time audio processing
- Thread-safe parameter handling
- Professional audio quality with oversampling

## License
Professional audio plugin for vocalists and audio engineers.