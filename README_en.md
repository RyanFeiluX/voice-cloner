# VoiceCloner

**Desktop voice cloning client for Qwen (DashScope) and Coze cloud APIs.**

[中文版](README_zh.md)

## Features

- Upload audio samples (10–60s recommended) to create AI-cloned voices via cloud providers
- Support video file import with automatic audio extraction for cloning
- Automatic audio duration validation and trimming when exceeding provider limits
- Support for three voice cloning platforms: **Qwen (Alibaba DashScope)**, **Coze (ByteDance Volcengine)**, and **CosyVoice**
- Preview cloned voices through TTS synthesis
- Local voice record management (save, load, import/export as JSON)
- Online voice management (list/delete voices on provider servers)
- Full English and Chinese (简体中文) UI localization

## Screenshots

> TODO: Add screenshots here.

## Supported Providers

| Provider | Languages | Target Models | Max Audio Duration |
|---|---|---|---|
| **Qwen (DashScope)** | zh, en, de, it, pt, es, ja, ko, fr, ru | qwen3-tts-vc-2026-01-22, qwen3-tts-vc-realtime-2026-01-15, qwen3-tts-vc-realtime-2025-11-27, qwen3.5-omni-plus-realtime, qwen3.5-omni-flash-realtime | 60s |
| **Coze (Volcengine)** | zh, en, ja, es, id, pt | N/A (no target model selection) | 30s |
| **CosyVoice** | zh, en | N/A (no target model selection) | 60s |

## Prerequisites

- **Qt 6.5+** with modules: Core, Quick, Qml, Network, Multimedia, LinguistTools
- **CMake 3.16+**
- **MinGW** (x64) or **MSVC** compiler
- **FFmpeg** (ffmpeg.exe, ffprobe.exe) for video audio extraction and duration detection
- **Inno Setup 6** (for building the installer, optional)

## Build

```bash
# Configure (first time)
cmake -B build_release -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release

# Build
cmake --build build_release --config Release

# Package Qt DLLs
windeployqt --qmldir build_release/VoiceCloner/qml build_release/bin/VoiceCloner.exe
```

The output executable is at `build_release/bin/VoiceCloner.exe`.

### Build Installer (optional)

```powershell
& "D:\ProgramData\Inno Setup 6\ISCC.exe" "installer\VoiceCloner.iss"
```

## Usage

1. **Settings**: Open the Settings dialog (gear icon) and enter your API keys:
   - Qwen/DashScope: `sk-...` key
   - Coze: `pat_...` Personal Access Token

2. **Select Provider**: Choose between "Qwen (DashScope)", "Volcengine (Coze)", or "CosyVoice" from the Provider dropdown.

3. **Select Model & Language**: Pick a target model (Qwen only) and language.

4. **Upload Audio/Video**: Click "Browse..." to select an audio file (WAV, MP3, M4A, OGG, AAC, PCM; max 10 MB) or a video file (MP4, MKV, AVI, MOV, etc.). Video files will automatically have their audio extracted; audio exceeding the duration limit will be automatically trimmed.

5. **Clone**: Enter a preferred name, display name, gender, and optional transcript (Coze), then click "Clone Voice".

6. **Manage Voices**: View cloned voices in the right panel; right-click to copy Voice ID or delete. Click "Manage Voices" to list/delete voices on the provider's servers (Qwen only).

7. **Import/Export**: Import/export voice records as JSON files.

8. **Preview**: Click "Preview" on a cloned voice to hear a TTS synthesis sample.

## Project Structure

```
voice-cloner/
├── CMakeLists.txt              # Build configuration
├── VERSION.txt                 # Version number
├── LICENSE.LGPLv3              # LGPLv3 license
├── docs/                       # Documentation
├── include/
│   └── Types.h                 # Shared types
├── src/
│   ├── main.cpp                # Entry point
│   ├── app/                    # Application controller & config
│   ├── core/                   # Voice cloning logic
│   │   ├── VoiceCloner.h       # Abstract provider interface
│   │   ├── QwenVoiceCloner.*   # Qwen/DashScope implementation
│   │   ├── CozeVoiceCloner.*   # Coze implementation
│   │   ├── CosyVoiceVoiceCloner.* # CosyVoice implementation
│   │   ├── MediaExtractor.*    # Media extraction (video audio extraction, duration detection, trimming)
│   │   ├── VoiceRecord.*       # Voice data model
│   │   └── AudioEncoder.*      # Audio encoding
│   ├── network/
│   │   └── HttpClient.*        # HTTP wrapper
│   └── ui/
│       ├── qml/                # QML UI files
│       └── resources/          # Qt resources
├── translations/               # i18n files
├── installer/                  # Inno Setup scripts
└── tests/                      # (reserved)
```

## Architecture

- **Provider Abstraction**: The `VoiceCloner` abstract class defines a common interface (`createVoice`, `listVoices`, `deleteVoice`, `previewVoice`). Concrete implementations (`QwenVoiceCloner`, `CozeVoiceCloner`, `CosyVoiceVoiceCloner`) handle provider-specific API details.

- **Media Processing**: The `MediaExtractor` class handles video audio extraction (using FFmpeg) and audio duration detection/trimming (using ffprobe and ffmpeg).

- **Duration Limits**: Each provider defines its maximum audio duration via `maxAudioDurationSec()`: Qwen (60s), Coze (30s), CosyVoice (60s). Audio exceeding these limits is automatically trimmed to the allowed range.

- **Data Flow**: QML UI → `Application` (C++) → `MediaExtractor` (video extraction/audio trimming) → `VoiceCloner` subclass → HTTP API → JSON response → `CloneResult` struct → `VoiceRecord` (persisted to `voices.json`).

- **Configuration**: API keys and settings are stored in `config.ini` via `QSettings`. Voice records are saved to `voices.json`.

## Documentation

| File | Description |
|---|---|
| `docs/01-feasibility-analysis.md` | Feasibility study |
| `docs/02-license-compliance-analysis.md` | Qt LGPLv3 license compliance |
| `docs/03-coze-voice-cloning-spec.md` | Coze provider design spec |

## License

This project is licensed under the [GNU Lesser General Public License v3.0 (LGPLv3)](LICENSE.LGPLv3).

This project dynamically links to Qt 6, which is also licensed under LGPLv3. See `LICENSE.LGPLv3` and `installer/QtSourceOffer.txt` for details.
