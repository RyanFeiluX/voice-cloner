#pragma once

#include <QObject>
#include <QString>
#include <QVariantMap>
#include "Types.h"

class VoiceCloner : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool busy READ isBusy NOTIFY busyChanged)
    Q_PROPERTY(double maxAudioDurationSec READ maxAudioDurationSec CONSTANT)

public:
    explicit VoiceCloner(QObject *parent = nullptr) : QObject(parent) {}
    virtual ~VoiceCloner() = default;

    virtual bool isBusy() const = 0;
    virtual QString providerName() const = 0;
    virtual QStringList availableModels() const = 0;
    virtual QStringList supportedLanguages() const = 0;

    virtual double maxAudioDurationSec() const { return 60.0; }

    Q_INVOKABLE virtual void createVoice(
        const QString &audioFilePath,
        const QString &targetModel,
        const QString &preferredName,
        const QString &language,
        const QString &text = {}
    ) = 0;

    Q_INVOKABLE virtual void listVoices() = 0;
    Q_INVOKABLE virtual void deleteVoice(const QString &voiceId) = 0;
    Q_INVOKABLE virtual void previewVoice(
        const QString &voiceId,
        const QString &text,
        const QString &model
    ) = 0;

signals:
    void busyChanged();
    void voiceCreated(const CloneResult &result);
    void voiceListReceived(const QVariantList &voices);
    void voiceDeleted(const QString &voiceId, bool success, const QString &errorMessage);
    void previewReady(const QString &audioUrl);
    void error(const QString &message);
};
