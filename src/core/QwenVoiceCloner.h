#pragma once

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonObject>
#include <QTimer>
#include "src/core/VoiceCloner.h"
#include "src/app/Config.h"

class QwenVoiceCloner : public VoiceCloner {
    Q_OBJECT

public:
    explicit QwenVoiceCloner(Config *config, QObject *parent = nullptr);

    bool isBusy() const override;
    QString providerName() const override;
    QStringList availableModels() const override;
    QStringList supportedLanguages() const override;
    double maxAudioDurationSec() const override { return 60.0; }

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
    enum class RequestType { Create, List, Delete, Preview };

    QString baseUrl() const;
    QString buildPayload(
        const QString &dataUri,
        const QString &targetModel,
        const QString &preferredName,
        const QString &language
    ) const;

    Config *m_config;
    QNetworkAccessManager *m_networkManager;
    bool m_busy = false;
    QString m_pendingTargetModel;
    QString m_pendingDeleteVoiceId;
    QString m_pendingPreviewVoiceId;
    QString m_pendingPreviewModel;
    RequestType m_pendingRequestType = RequestType::Create;
    int m_pendingListPageIndex = 0;
    QVariantList m_pendingListAllVoices;
};
