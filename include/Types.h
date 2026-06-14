#pragma once

#include <QString>
#include <QMetaType>

enum class ProviderType {
    Qwen,
    Coze,
    CosyVoice,
    OpenAI,
    Azure
};

enum class Region {
    Beijing,
    Singapore
};

struct CloneResult {
    bool success = false;
    QString voiceId;
    QString provider;
    QString model;
    QString region;
    QString brief;
    QString displayName;
    QString gender;
    QString errorMessage;
    QString previewAudioUrl;
    QString previewAudioData;
};

Q_DECLARE_METATYPE(CloneResult)
Q_DECLARE_METATYPE(ProviderType)
Q_DECLARE_METATYPE(Region)
