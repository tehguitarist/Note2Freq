# Note2Freq

A lightweight utility audio plugin that displays note frequencies and their harmonic relationships. Perfect for tuning drums, EQ work, and understanding the frequency spectrum of musical notes.

![image](image.png)

## Features

- **Note Selection**: Choose any note (C, D, E, F, G, A, B) with sharp or flat modifiers
- **Frequency Display**: Shows frequencies for all octaves (0-10) based on A440 standard tuning
- **Harmonic Relationships**: Display 3rd (major/minor) or 5th intervals to find harmonically pleasing frequencies
- **Zero Latency**: Audio passes through untouched with no processing or latency
- **Minimal CPU Usage**: Extremely lightweight, perfect for keeping open during mixing/production

## Use Cases

- **Drum Tuning**: Find harmonically pleasing frequencies to tune toms and other drums
- **EQ Reference**: Quickly identify which frequencies correspond to specific notes
- **Sound Design**: Understand the harmonic relationships between notes
- **Mixing**: Make informed decisions about frequency boosts/cuts based on the song's key

## Installation

1. Download the latest release
2. Copy `Note2Freq.component` to `~/Library/Audio/Plug-Ins/Components/`
3. Rescan plugins in your DAW

## Usage

1. **Select Root Note**: Click on the desired note (C-B)
2. **Add Accidentals** (optional): Click sharp (#) or flat (b) to modify the note
3. **Choose Harmony** (optional): Select 3rd or 5th to display harmonic intervals
4. **Select Quality** (optional): For 3rds, choose Major or Minor (5ths are always perfect)

The plugin displays frequencies for all octaves (0-10) in an easy-to-read grid format, with bold octave numbers above each frequency value.

## Building from Source

### Requirements
- macOS (arm64)
- Xcode
- JUCE framework

### Build Instructions
1. Clone the repository
2. Open `Note2Freq.jucer` in Projucer
3. Generate Xcode project
4. Build in Xcode (use Release configuration for optimised build)

## Technical Details

- **Format**: AU (Audio Unit)
- **Type**: Audio Effect Plugin
- **Processing**: Zero-latency passthrough
- **Tuning Reference**: A440 (440 Hz)
- **Octave Range**: C0 (16.35 Hz) to C10 (16,744.04 Hz)

## Optimisation

The Release build includes aggressive optimisations:
- Dead code stripping
- Link-time optimisation
- Symbol stripping
- Minimal binary size

## Licence

Created by Leigh Pierce

---

**Note**: This is a reference/utility plugin and performs no audio processing. It's designed to stay open in your session as a quick reference tool.
