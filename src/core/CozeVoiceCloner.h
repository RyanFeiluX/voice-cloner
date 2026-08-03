#pragma once

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QHttpMultiPart>
#include <QFile>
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
    double maxAudioDurationSec() const override { return 30.0; }

    Q_INVOKABLE void createVoice(
        const QString &audioFilePath,
        const QString &targetModel,
        const QString &preferredName,
        const QString &language,
        const QString &text = {}
    ) override;

    Q_INVOKABLE void listVoices() override;
    Q_INVOKABLE void deleteVoice(const QString &voiceId) override;
    Q_INVOKABLE void previewVoice(
        const QString &voiceId,
        const QString &text,
        const QString &model
    ) override;

signals:
    void logMessage(const QString &level, const QString &category, const QString &message);

private slots:
    void onReplyFinished(QNetworkReply *reply);

private:
    enum class RequestType { Create, Preview };

    static constexpr const char *kBaseUrl = "https://api.coze.cn";

    Config *m_config;
    QNetworkAccessManager *m_networkManager;
    bool m_busy = false;
    RequestType m_pendingRequestType = RequestType::Create;
    QHttpMultiPart *m_pendingMultiPart = nullptr;
    QFile *m_pendingFile = nullptr;
};
