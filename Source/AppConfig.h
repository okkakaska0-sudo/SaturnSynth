/*
==============================================================================
AppConfig.h
VocalSaturator Pro - Application Configuration

Disable GUI components for headless compilation
==============================================================================
*/

#pragma once

// Enable required modules
#define JUCE_MODULE_AVAILABLE_juce_core 1
#define JUCE_MODULE_AVAILABLE_juce_events 1
#define JUCE_MODULE_AVAILABLE_juce_data_structures 1
#define JUCE_MODULE_AVAILABLE_juce_audio_basics 1
#define JUCE_MODULE_AVAILABLE_juce_audio_devices 1
#define JUCE_MODULE_AVAILABLE_juce_audio_formats 1
#define JUCE_MODULE_AVAILABLE_juce_audio_processors 1
#define JUCE_MODULE_AVAILABLE_juce_dsp 1

// Disable GUI modules completely
#define JUCE_MODULE_AVAILABLE_juce_graphics 0
#define JUCE_MODULE_AVAILABLE_juce_gui_basics 0
#define JUCE_MODULE_AVAILABLE_juce_gui_extra 0

// Disable network and other unneeded modules
#define JUCE_USE_CURL 0
#define JUCE_WEB_BROWSER 0

// Disable splash screen and reporting
#define JUCE_DISPLAY_SPLASH_SCREEN 0
#define JUCE_REPORT_APP_USAGE 0

// Plugin specific settings
#define JucePlugin_Build_VST3 1
#define JucePlugin_Build_AU 0  // Disable AU for Linux build
#define JucePlugin_Build_Standalone 0

// Audio processing settings
#define JUCE_JACK 0
#define JUCE_ALSA 1
#define JUCE_USE_ANDROID_OBOE 0
#define JUCE_USE_WINRT_MIDI 0
#define JUCE_USE_DIRECTSHOW 0
#define JUCE_USE_MEDIAFOUNDATION 0

// Optimize for audio plugins
#define JUCE_PLUGINHOST_VST 0
#define JUCE_PLUGINHOST_VST3 0
#define JUCE_PLUGINHOST_AU 0

// Performance optimizations
#define JUCE_USE_FLAC 0
#define JUCE_USE_OGGVORBIS 0
#define JUCE_USE_MP3AUDIOFORMAT 0
#define JUCE_USE_LAME_AUDIO_FORMAT 0
#define JUCE_USE_WINDOWS_MEDIA_FORMAT 0