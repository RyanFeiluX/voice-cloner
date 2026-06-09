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

    Q_INVOKABLE void createVoice(
        const QString &audioFilePath,
        const QString &targetModel,
        const QString &preferredName,
        const QString &language
    ) override;

signals:
    void logMessage(const QString &level, const QString &category, const QString &message);

private slots:
    void onReplyFinished(QNetworkReply *reply);

private:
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
};
