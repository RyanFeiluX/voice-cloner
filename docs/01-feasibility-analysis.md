# Voice Cloning Application — Feasibility Analysis Report

## 1. Project Overview

| Item | Detail |
|------|--------|
| **Directory** | `D:\src\voice-cloner` (empty, no existing code) |
| **Goal** | Standalone desktop app for voice cloning via multiple providers/models |
| **UI Framework** | QML (Qt Quick) |
| **Backend** | C++ |
| **Target Provider** | Qwen (Alibaba Cloud Model Studio / DashScope) |
| **Output** | Cloned voice ID + provider + model + brief |

## 2. Qwen Voice Cloning API Analysis

### 2.1 API Endpoint

| Region | Base URL |
|--------|----------|
| Beijing (China Mainland) | `https://dashscope.aliyuncs.com/api/v1` |
| Singapore (International) | `https://dashscope-intl.aliyuncs.com/api/v1` |

Voice cloning endpoint: `POST /services/audio/tts/customization`

### 2.2 Available Target Models

| Model ID | Streaming | Use Case |
|----------|-----------|----------|
| `qwen3-tts-vc-2026-01-22` | No | Non-streaming TTS (latest) |
| `qwen3-tts-vc-realtime-2026-01-15` | Yes | Real-time streaming TTS |
| `qwen3-tts-vc-realtime-2025-11-27` | Yes | Real-time streaming TTS (older) |
| `qwen3.5-omni-plus-realtime` | Yes | Omni realtime conversation |
| `qwen3.5-omni-flash-realtime` | Yes | Omni realtime conversation (fast) |

### 2.3 Voice Cloning Workflow

1. **Create voice**: POST audio (base64 or URL) + `target_model` + `preferred_name`
2. **API returns**: `voice` ID (e.g., `qwen-tts-vc-guanyu-voice-20250812105009984-838b`)
3. **Use voice**: Pass `voice` ID to TTS synthesis endpoint

### 2.4 Audio Requirements

- Format: WAV (16-bit), MP3, M4A
- Duration: 10–20 seconds recommended, 60 seconds max
- Size: < 10 MB
- Sample rate: ≥ 24 kHz
- Content: ≥ 3 seconds continuous speech, no background music/noise
- Languages: zh, en, de, it, pt, es, ja, ko, fr, ru

### 2.5 Authentication

- API Key via `Authorization: Bearer <DASHSCOPE_API_KEY>` header
- Separate keys for Beijing and Singapore regions

### 2.6 Billing

- Voice creation: $0.01/voice (free quota: 1,000 in first 90 days)
- Max 1,000 custom voices per account
- Unused voices auto-deleted after 1 year

## 3. Feasibility Assessment

### 3.1 Technical Feasibility — **HIGH**

| Component | Feasibility | Notes |
|-----------|-------------|-------|
| QML UI | ✅ High | Qt Quick handles rich desktop UIs well; ComboBox for provider/model selection, file picker for audio, ListView for voice list |
| C++ HTTP calls | ✅ High | Qt Network (`QNetworkAccessManager`) or libcurl; REST JSON API is straightforward |
| JSON parsing | ✅ High | `QJsonDocument` (Qt) or nlohmann/json |
| Base64 encoding | ✅ High | Qt has `QByteArray::toBase64()`; libcurl has curl easy API |
| Audio file handling | ✅ High | Read file → base64 encode → send in JSON payload |
| Standalone packaging | ✅ High | Qt's `windeployqt` / `macdeployqt` / `linuxdeployqt`; or static linking |

### 3.2 Risk Assessment

| Risk | Level | Mitigation |
|------|-------|------------|
| API key security | Medium | Store key in OS keychain or encrypted config; never hardcode |
| Large base64 payload (10MB audio) | Low | API supports URL mode; or chunk if needed |
| Network latency | Low | Async API calls via `QNetworkAccessManager`; progress indicators |
| Cross-platform packaging | Medium | Qt handles this well, but testing on each platform needed |
| API versioning / breaking changes | Low | Pin to specific model snapshots (e.g., `2026-01-22`) |

### 3.3 Multi-Provider Extensibility

The architecture should support future providers (e.g., OpenAI TTS, Azure TTS). Recommended pattern:

```
ProviderPlugin (interface)
├── QwenProvider
├── OpenAIProvider (future)
└── AzureProvider (future)
```

Each provider implements: `createVoice()`, `listModels()`, `getSupportedLanguages()`.

## 4. Recommended Architecture

```
voice-cloner/
├── CMakeLists.txt
├── src/
│   ├── main.cpp
│   ├── app/
│   │   ├── Application.h / .cpp
│   │   └── Config.h / .cpp          # API key, region settings
│   ├── core/
│   │   ├── VoiceCloner.h / .cpp      # Abstract interface
│   │   ├── QwenVoiceCloner.h / .cpp  # Qwen implementation
│   │   ├── VoiceRecord.h / .cpp      # Data model (id, provider, model, brief)
│   │   └── AudioEncoder.h / .cpp     # File → base64
│   ├── network/
│   │   ├── HttpClient.h / .cpp       # QNetworkAccessManager wrapper
│   │   └── ApiRequest.h / .cpp       # Request builder
│   └── ui/
│       ├── qml/
│       │   ├── main.qml              # Main window
│       │   ├── ProviderSelector.qml  # ComboBox for provider/model
│       │   ├── AudioUploader.qml     # File drag-and-drop / picker
│       │   ├── VoiceListView.qml     # Created voices list
│       │   └── ResultPanel.qml       # Voice ID + metadata display
│       └── resources/
│           └── qml.qrc
├── include/                          # Public headers
├── tests/
└── packaging/
    ├── windows/                      # Inno Setup / NSIS scripts
    └── linux/                        # AppImage / deb
```

### Key Dependencies

| Dependency | Purpose | License |
|------------|---------|---------|
| Qt 6.x (Core, Quick, Network) | UI + HTTP + JSON | LGPL/Commercial |
| CMake ≥ 3.16 | Build system | BSD |

No additional third-party libraries required — Qt provides everything needed.

## 5. UI Mockup Concept

```
┌─────────────────────────────────────────────┐
│  Voice Cloner                               │
├─────────────────────────────────────────────┤
│  Provider: [Qwen (DashScope)     ▾]        │
│  Model:    [qwen3-tts-vc-2026-01-22 ▾]    │
│  Region:   [Singapore             ▾]        │
├─────────────────────────────────────────────┤
│  Audio File: [Browse...] voice.mp3  (12.3s) │
│  Preferred Name: [guanyu          ]         │
│  Language:       [Chinese         ▾]        │
│                                             │
│  [Clone Voice]                              │
├─────────────────────────────────────────────┤
│  Cloned Voices:                             │
│  ┌─────────────────────────────────────┐    │
│  │ ID: qwen-tts-vc-guanyu-voice-...   │    │
│  │ Provider: Qwen  Model: qwen3-tts.. │    │
│  │ Status: ✓ Success                   │    │
│  └─────────────────────────────────────┘    │
│  ┌─────────────────────────────────────┐    │
│  │ ID: qwen-tts-vc-narrator-voice-... │    │
│  │ Provider: Qwen  Model: qwen3-tts.. │    │
│  │ Status: ✓ Success                   │    │
│  └─────────────────────────────────────┘    │
└─────────────────────────────────────────────┘
```

## 6. Implementation Phases

| Phase | Scope | Effort |
|-------|-------|--------|
| **P1 — Core** | CMake setup, Qt project skeleton, Qwen API integration (create voice) | 2–3 days |
| **P2 — UI** | QML pages: provider/model selector, audio uploader, result display | 2–3 days |
| **P3 — Persistence** | Save/load cloned voice records to local JSON/SQLite | 1 day |
| **P4 — Packaging** | Standalone build (static Qt), installer scripts | 1–2 days |
| **P5 — Polish** | Error handling, loading states, input validation | 1 day |

**Total estimated effort: 7–10 days**

## 7. Conclusion

| Criterion | Assessment |
|-----------|------------|
| **Technical feasibility** | ✅ Fully feasible |
| **API maturity** | ✅ Well-documented REST API |
| **Tooling** | ✅ Qt/QML + C++ is a proven stack for desktop apps |
| **Packaging** | ✅ Standalone executable is achievable with Qt deployment tools |
| **Extensibility** | ✅ Provider abstraction allows adding future TTS providers |

**Recommendation: Proceed with implementation.** The Qwen voice cloning API is stable, well-documented, and the Qt/C++ stack is well-suited for a compact standalone application. No blockers identified.

---

Shall I proceed to create the project structure and begin implementation?
