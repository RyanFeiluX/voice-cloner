# 03 — Coze TTS Voice Cloning: Design Specification

## 1. Goal

Add Coze as a second voice cloning provider alongside Qwen/DashScope. The user should be able to switch between providers in the UI, clone voices via either API, and manage all cloned voices in a unified local list.

---

## 2. Coze API Summary

### 2.1 Voice Cloning Endpoint

```
POST https://api.coze.cn/v1/audio/voices/clone
```

- **Content-Type:** `multipart/form-data` (NOT JSON)
- **Auth:** `Authorization: Bearer <pat_...>` (Coze Personal Access Token)

#### Form Fields

| Field | Type | Required | Description |
|---|---|---|---|
| `voice_name` | string | Yes | Display name for the voice (max 128 bytes) |
| `file` | binary | Yes | Audio file (WAV, MP3, OGG, M4A, AAC, PCM) |
| `audio_format` | string | Yes | `wav`, `mp3`, `ogg`, `m4a`, `aac`, `pcm` |
| `language` | string | Yes | `zh`, `en`, `ja`, `es`, `id`, `pt` |
| `text` | string | No | Transcript of audio content (WER validation; max 1024 bytes) |
| `voice_id` | string | No | If provided, re-trains existing voice (same ID, max 10 times) |
| `preview_text` | string | No | Text for preview audio generation (default: "你好，我是你的专属AI克隆声音") |
| `space_id` | string | No | Workspace ID (defaults to personal workspace) |

#### Response

```json
{
  "code": 0,
  "data": { "voice_id": "34829333445931****" },
  "debug_info": { "logid": "..." }
}
```

### 2.2 Voice List / Delete

Coze does **not** expose a generic list/delete voice API through the same endpoint. Voice management is done through the Coze web console. For this implementation, we will:

- **List:** Not supported via API (local-only management)
- **Delete:** Not supported via API (local-only management)
- **Re-clone:** Supported via `voice_id` field in the clone request

### 2.3 TTS Synthesis (separate API, future scope)

```
POST https://api.coze.cn/v1/audio/speech
```

This is out of scope for the initial implementation. The current app only creates voice IDs; it does not perform TTS synthesis.

---

## 3. Architecture Changes

### 3.1 Provider Abstraction

The existing `VoiceCloner` abstract class already defines the correct interface. We will add a new concrete implementation:

```
VoiceCloner (abstract — unchanged)
├── QwenVoiceCloner (existing — unchanged)
└── CozeVoiceCloner (new)
```

### 3.2 Provider Switching

`Application` currently hardcodes `m_qwenCloner`. We will:

1. Add a `m_cozeCloner` instance
2. Add a `ProviderType m_activeProvider` property
3. Route `cloneVoice()`, `listOnlineVoices()`, `deleteOnlineVoice()` to the active cloner
4. Expose `activeProvider` to QML for UI binding

---

## 4. File-by-File Changes

### 4.1 `include/Types.h`

```diff
 enum class ProviderType {
     Qwen,
+    Coze,
     OpenAI,
     Azure
 };
```

No other changes needed. `CloneResult` is generic enough.

### 4.2 `src/app/Config.h` / `Config.cpp`

Add a second API key for Coze:

```diff
+ Q_PROPERTY(QString cozeApiKey READ cozeApiKey WRITE setCozeApiKey NOTIFY cozeApiKeyChanged)

+ QString cozeApiKey() const;
+ void setCozeApiKey(const QString &key);
```

Persist to `config.ini` under `[coze]` group. `regionBaseUrl()` remains Qwen-only; Coze uses a fixed base URL (`https://api.coze.cn`).

### 4.3 `src/core/CozeVoiceCloner.h` / `CozeVoiceCloner.cpp` (NEW)

Implements `VoiceCloner`. Key differences from `QwenVoiceCloner`:

| Aspect | Qwen | Coze |
|---|---|---|
| Upload format | JSON + Base64 data URI | `multipart/form-data` with binary file |
| Endpoint | `/services/audio/tts/customization` | `/v1/audio/voices/clone` |
| Auth header | `Bearer <sk-...>` | `Bearer <pat_...>` |
| Models | 5 target models selectable | None (no `target_model` param) |
| Languages | 10 | 6 |
| List/Delete | Supported via API | Not supported |
| Re-clone | Not supported | Supported via `voice_id` param |

#### `createVoice()` implementation

```cpp
void CozeVoiceCloner::createVoice(
    const QString &audioFilePath,
    const QString &targetModel,      // ignored for Coze
    const QString &preferredName,
    const QString &language)
{
    // 1. Validate audio file (reuse AudioEncoder)
    // 2. Build multipart form data
    //    - voice_name = preferredName
    //    - file = binary content
    //    - audio_format = detected format
    //    - language = language code
    // 3. POST to https://api.coze.cn/v1/audio/voices/clone
    // 4. Parse response: { code: 0, data: { voice_id: "..." } }
    // 5. Emit voiceCreated(CozeResult)
}
```

#### Multipart upload approach

Qt provides `QHttpMultiPart` for multipart form data:

```cpp
QHttpMultiPart multiPart(QHttpMultiPart::FormDataType);

QHttpPart voiceNamePart;
voiceNamePart.setHeader(QNetworkRequest::ContentDispositionHeader,
    QVariant("form-data; name=\"voice_name\""));
voiceNamePart.setBody(preferredName.toUtf8());

QHttpPart filePart;
filePart.setHeader(QNetworkRequest::ContentDispositionHeader,
    QVariant("form-data; name=\"file\"; filename=\"" + fileInfo.fileName() + "\""));
filePart.setHeader(QNetworkRequest::ContentTypeHeader,
    QVariant(mimeType));
filePart.setBodyDevice(&file);
// file must be opened and kept alive until reply finishes

QHttpPart formatPart;
formatPart.setHeader(QNetworkRequest::ContentDispositionHeader,
    QVariant("form-data; name=\"audio_format\""));
formatPart.setBody(audioFormat.toUtf8());

QHttpPart languagePart;
languagePart.setHeader(QNetworkRequest::ContentDispositionHeader,
    QVariant("form-data; name=\"language\""));
languagePart.setBody(language.toUtf8());

multiPart.append(voiceNamePart);
multiPart.append(filePart);
multiPart.append(formatPart);
multiPart.append(languagePart);
```

#### `listVoices()` / `deleteVoice()` implementation

Return empty results / emit error — Coze does not support these via API. Log a message explaining the limitation.

#### `availableModels()` / `supportedLanguages()`

```cpp
QStringList CozeVoiceCloner::availableModels() const {
    return {};  // No target_model concept for Coze
}

QStringList CozeVoiceCloner::supportedLanguages() const {
    return {"zh", "en", "ja", "es", "id", "pt"};
}
```

### 4.4 `src/core/AudioEncoder.h` / `AudioEncoder.cpp`

Add OGG, AAC, PCM format support:

```diff
- // Only validates WAV, MP3, M4A
+ // Also validates OGG, AAC, PCM (for Coze)
```

Update `validateAudioFile()` and `detectMimeType()` to recognize `.ogg`, `.aac`, `.pcm` extensions.

Add a new method for Coze-specific format detection:

```cpp
QString CozeAudioFormat(const QString &filePath) const;
// Returns "mp3", "wav", "ogg", "m4a", "aac", or "pcm"
```

### 4.5 `src/core/VoiceRecord.h` / `VoiceRecord.cpp`

Add optional `spaceId` field for Coze workspace tracking:

```diff
+ Q_PROPERTY(QString spaceId READ spaceId CONSTANT)
+ QString spaceId() const;
```

Update `toJson()` / `fromJson()` to serialize/deserialize `spaceId`. Existing Qwen records without `spaceId` will default to empty string.

### 4.6 `src/app/Application.h` / `Application.cpp`

Major changes:

```diff
+ #include "src/core/CozeVoiceCloner.h"

 class Application : public QObject {
     Q_OBJECT
+    Q_PROPERTY(ProviderType activeProvider READ activeProvider WRITE setActiveProvider NOTIFY activeProviderChanged)
+    Q_PROPERTY(bool cozeMode READ isCozeMode NOTIFY activeProviderChanged)

 private:
+    CozeVoiceCloner *m_cozeCloner;
+    ProviderType m_activeProvider = ProviderType::Qwen;

+    VoiceCloner* activeCloner() const;  // returns m_qwenCloner or m_cozeCloner
 };
```

- `cloneVoice()` delegates to `activeCloner()`
- `listOnlineVoices()` delegates to `activeCloner()` (Coze will emit empty list)
- `deleteOnlineVoice()` delegates to `activeCloner()` (Coze will emit error)
- `isBusy()` queries `activeCloner()->isBusy()`
- Add `setActiveProvider()` that switches the active cloner and reconnects signals

### 4.7 `src/ui/qml/ProviderSelector.qml`

Enable the provider dropdown and add dynamic behavior:

```qml
ComboBox {
    id: providerCombo
    model: ["Qwen (DashScope)", "Coze"]
    onCurrentIndexChanged: {
        app.activeProvider = currentIndex  // 0=Qwen, 1=Coze
    }
}

// Model combo: visible only for Qwen
ComboBox {
    id: modelCombo
    visible: providerCombo.currentIndex === 0
    model: [ /* Qwen models */ ]
}

// Language combo: changes based on provider
ComboBox {
    id: langCombo
    model: providerCombo.currentIndex === 0 ? root.langNames : root.cozeLangNames
}

// Region combo: visible only for Qwen
ComboBox {
    id: regionCombo
    visible: providerCombo.currentIndex === 0
}
```

Add Coze language list:

```qml
property var cozeLangCodes: ["zh", "en", "ja", "es", "id", "pt"]
property var cozeLangNames: [
    "Chinese (zh)", "English (en)", "Japanese (ja)",
    "Spanish (es)", "Indonesian (id)", "Portuguese (pt)"
]
```

### 4.8 `src/ui/qml/AudioUploader.qml`

Add optional `text` field for Coze's transcript validation:

```qml
// New field: visible only when Coze is selected
TextField {
    id: textField
    visible: app.cozeMode
    placeholderText: "Optional: transcript of the audio (for validation)"
    Layout.fillWidth: true
}
```

Update FileDialog to include OGG, AAC formats:

```qml
nameFilters: ["Audio files (*.wav *.mp3 *.m4a *.ogg *.aac)", "All files (*)"]
```

Add a `text` property to expose the field value.

### 4.9 `src/ui/qml/main.qml`

Update the toolbar subtitle to reflect the active provider:

```diff
- text: "Qwen / DashScope"
+ text: app.cozeMode ? "Coze" : "Qwen / DashScope"
```

Pass `text` from `audioUploader` to `app.cloneVoice()`. This requires adding a `text` parameter to `Application::cloneVoice()` and `VoiceCloner::createVoice()`.

**Interface change:** Add optional `text` parameter:

```diff
 Q_INVOKABLE virtual void createVoice(
     const QString &audioFilePath,
     const QString &targetModel,
     const QString &preferredName,
-    const QString &language
+    const QString &language,
+    const QString &text = {}
 ) = 0;
```

### 4.10 `src/ui/qml/SettingsDialog.qml`

Add Coze API key field:

```qml
GroupBox {
    title: "Qwen / DashScope API"
    // existing API key field
}

GroupBox {
    title: "Coze API"
    RowLayout {
        Label { text: "API Key:" }
        TextField {
            id: cozeApiKeyField
            text: config.cozeApiKey
            echoMode: TextInput.Password
            placeholderText: "pat_..."
        }
    }
    Label {
        text: "Base URL: https://api.coze.cn"
        color: "#666"
    }
}
```

### 4.11 `src/core/CozeVoiceCloner.h` (complete outline)

```cpp
#pragma once

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include "src/core/VoiceCloner.h"
#include "src/app/Config.h"

class CozeVoiceCloner : public VoiceCloner {
    Q_OBJECT

public:
    explicit CozeVoiceCloner(Config *config, QObject *parent = nullptr);

    bool isBusy() const override;
    QString providerName() const override;
    QStringList availableModels() const override;
    QStringList supportedLanguages() const override;

    Q_INVOKABLE void createVoice(
        const QString &audioFilePath,
        const QString &targetModel,
        const QString &preferredName,
        const QString &language,
        const QString &text = {}
    ) override;

    Q_INVOKABLE void listVoices() override;    // emits empty list
    Q_INVOKABLE void deleteVoice(const QString &voiceId) override;  // emits error

signals:
    void logMessage(const QString &level, const QString &category, const QString &message);

private slots:
    void onReplyFinished(QNetworkReply *reply);

private:
    QString audioFormatFromPath(const QString &filePath) const;

    Config *m_config;
    QNetworkAccessManager *m_networkManager;
    bool m_busy = false;
};
```

### 4.12 `CMakeLists.txt`

```diff
 set(SOURCES
     src/main.cpp
     src/app/Application.cpp
     src/app/Config.cpp
     src/core/VoiceRecord.cpp
     src/core/QwenVoiceCloner.cpp
+    src/core/CozeVoiceCloner.cpp
     src/core/AudioEncoder.cpp
     src/core/LogModel.cpp
     src/network/HttpClient.cpp
 )

 set(HEADERS
     src/app/Application.h
     src/app/Config.h
     src/core/VoiceCloner.h
     src/core/VoiceRecord.h
     src/core/QwenVoiceCloner.h
+    src/core/CozeVoiceCloner.h
     src/core/AudioEncoder.h
     src/core/LogModel.h
     src/network/HttpClient.h
     include/Types.h
 )
```

---

## 5. Interface Changes Summary

The `VoiceCloner` interface gains an optional `text` parameter:

```cpp
Q_INVOKABLE virtual void createVoice(
    const QString &audioFilePath,
    const QString &targetModel,
    const QString &preferredName,
    const QString &language,
    const QString &text = {}   // NEW: optional transcript for Coze WER validation
) = 0;
```

This is backward-compatible — `QwenVoiceCloner` ignores the `text` parameter (Qwen has its own optional `text` field in the JSON payload, but it's not critical).

`Application::cloneVoice()` also gains a `text` parameter, wired from the QML `AudioUploader.text` field.

---

## 6. Data Flow

### 6.1 Clone Flow (Coze)

```
User clicks "Clone Voice"
  → main.qml: app.cloneVoice(path, "", name, display, gender, lang, text)
  → Application::cloneVoice()
    → activeCloner() returns m_cozeCloner
    → CozeVoiceCloner::createVoice(path, "", name, lang, text)
      → AudioEncoder validates file (WAV/MP3/OGG/M4A/AAC)
      → Build QHttpMultiPart with voice_name, file, audio_format, language, text
      → POST to https://api.coze.cn/v1/audio/voices/clone
      → Parse response: { code: 0, data: { voice_id: "..." } }
      → Emit voiceCreated(CozeResult)
  → Application::onVoiceCreated()
    → Save VoiceRecord locally
    → Emit voiceCloned signal
  → QML toast: "Voice created: 34829333445931..."
```

### 6.2 List Flow (Coze)

```
User clicks "Manage Voices" → Refresh
  → app.listOnlineVoices()
  → CozeVoiceCloner::listVoices()
    → Log: "Coze does not support listing voices via API"
    → Emit voiceListReceived({})
  → VoiceManagerDialog shows "No online voices (Coze API does not support listing)"
```

---

## 7. Error Handling

| Scenario | Behavior |
|---|---|
| Coze API returns non-zero `code` | Parse `msg` field, display in toast and log |
| File too large (>10 MB) | Client-side validation before upload |
| Invalid format | Client-side validation |
| Coze API key not set | Disable clone button, show hint in Settings |
| Network error | Display `reply->errorString()` |
| Re-clone with `voice_id` | Pass voice_id in form data; Coze overwrites existing voice |
| Coze list/delete called | Log limitation, emit empty/error result |

---

## 8. Implementation Order

| Step | Files | Effort |
|---|---|---|
| 1. Add `Coze` to `ProviderType` | `Types.h` | 5 min |
| 2. Add Coze API key to `Config` | `Config.h`, `Config.cpp` | 30 min |
| 3. Create `CozeVoiceCloner` | `CozeVoiceCloner.h`, `CozeVoiceCloner.cpp` | 2–3 hrs |
| 4. Update `AudioEncoder` for new formats | `AudioEncoder.h`, `AudioEncoder.cpp` | 30 min |
| 5. Add `text` param to `VoiceCloner` interface | `VoiceCloner.h`, `QwenVoiceCloner.h/.cpp` | 30 min |
| 6. Wire provider switching in `Application` | `Application.h`, `Application.cpp` | 1–2 hrs |
| 7. Update `ProviderSelector.qml` | `ProviderSelector.qml` | 1 hr |
| 8. Update `AudioUploader.qml` (text field, formats) | `AudioUploader.qml` | 30 min |
| 9. Update `SettingsDialog.qml` (Coze key) | `SettingsDialog.qml` | 30 min |
| 10. Update `main.qml` (toolbar, clone call) | `main.qml` | 30 min |
| 11. Update `CMakeLists.txt` | `CMakeLists.txt` | 5 min |
| 12. Build & manual test | — | 1–2 hrs |

**Estimated total: 7–10 hours**

---

## 9. Testing Checklist

- [ ] Build succeeds with new files
- [ ] Provider dropdown shows "Qwen (DashScope)" and "Coze"
- [ ] Selecting Coze hides model/region combos
- [ ] Selecting Coze shows text field in AudioUploader
- [ ] Cloning with Coze: file uploads via multipart, voice_id returned
- [ ] Cloning with Coze: voice saved locally with provider="Coze"
- [ ] Cloning with Qwen: still works unchanged
- [ ] Settings: Coze API key saves/loads correctly
- [ ] Voice Manager: Coze shows "not supported" message
- [ ] Import/export: mixed Qwen+Coze voices work
- [ ] Error cases: invalid file, missing API key, network error
