# Reverb Monster - Quick Setup Guide

## Step 1: Clone JUCE Framework

The JUCE framework is required to build this plugin. Run these commands from the ReverbMonster folder:

```bash
cd /Users/Jacob/StuckyCo/ReverbMonster
git clone https://github.com/juce-framework/JUCE.git
```

This will download JUCE into the ReverbMonster directory.

## Step 2: Build the Plugin

```bash
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

## Step 3: The Plugin is Automatically Installed

CMake will copy the built VST3 to:
- macOS: `~/Library/Audio/Plug-Ins/VST3/ReverbMonster.vst3`
- Windows: `C:\Program Files\Common Files\VST3\ReverbMonster.vst3`

## Step 4: Load in FL Studio

1. Open FL Studio
2. Mixer → Right-click an insert slot → Select "Reverb Monster"
3. Or use the Plugin Picker (F9) → Search "Reverb Monster"

## Quick Test

1. Load Reverb Monster on a vocal or instrument track
2. Turn the big **DEPTH** knob to 50%
3. Adjust **Room Size** to taste
4. Automate the Depth parameter for dynamic reverb effects!

## Automation in FL Studio

Right-click the Depth dial → "Create automation clip" → Draw your automation curve

Enjoy your deep reverb! 🎵👾
