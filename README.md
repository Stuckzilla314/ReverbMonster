# Reverb Monster VST3 Plugin

A powerful VST3 audio plugin that delivers deep, lush reverb effects for music production.

## Features

- **Main Depth Control**: Large rotary dial for controlling reverb intensity (automation-ready)
- **Room Size**: Adjust the virtual space size
- **Damping**: Control high-frequency absorption
- **Width**: Stereo spread control
- **Full Automation Support**: All parameters can be automated in your DAW
- **VST3 Format**: Compatible with FL Studio, Ableton Live, Logic Pro, and other major DAWs

## Building the Plugin

### Prerequisites

1. **CMake** (3.15 or higher)
   ```bash
   brew install cmake
   ```

2. **JUCE Framework**
   ```bash
   cd ReverbMonster
   git clone https://github.com/juce-framework/JUCE.git
   ```

3. **Xcode** (on macOS) or **Visual Studio** (on Windows)

### Build Instructions

```bash
cd ReverbMonster
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

### Installation

After building, the plugin will be automatically copied to your system's VST3 folder:

- **macOS**: `~/Library/Audio/Plug-Ins/VST3/`
- **Windows**: `C:\Program Files\Common Files\VST3\`

## Using in FL Studio

1. Open FL Studio
2. Go to **Options → Manage Plugins**
3. Click **Find Plugins** or **Refresh**
4. FL Studio will scan and find "Reverb Monster"
5. Load it on any mixer track or insert slot

### Automating the Depth Control

1. Right-click the Depth dial in the plugin
2. Select **Create Automation Clip**
3. Draw your automation pattern in the playlist
4. The reverb depth will now follow your automation curve

## Parameters

| Parameter | Range | Description |
|-----------|-------|-------------|
| **Depth** | 0-100% | Controls wet/dry mix - higher values = deeper reverb |
| **Room Size** | 0-100% | Size of the virtual reverb space |
| **Damping** | 0-100% | High-frequency absorption (lower = brighter) |
| **Width** | 0-100% | Stereo spread of the reverb tail |

## Tips for Deep Reverb

- Start with Depth at 50-70% for lush reverb
- Set Room Size to 75-90% for large spaces
- Keep Damping around 30% for bright, airy reverb
- Width at 100% creates the widest stereo field

## Troubleshooting

**Plugin doesn't appear in FL Studio:**
- Make sure you refreshed the plugin list
- Check that the VST3 file is in the correct folder
- Try re-scanning the plugin folder in FL Studio

**No sound processing:**
- Check that the plugin is on a track with audio
- Ensure the Depth control is not at 0%

## License

This plugin is built using the JUCE framework. Please ensure compliance with JUCE licensing for commercial use.

## Credits

Built with JUCE v7.x
