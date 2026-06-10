#pragma once

#include <QObject>
#include <QString>
#include <QDateTime>
#include <QJsonObject>
#include "Types.h"

class VoiceRecord : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString voiceId READ voiceId CONSTANT)
    Q_PROPERTY(QString provider READ provider CONSTANT)
    Q_PROPERTY(QString model READ model CONSTANT)
    Q_PROPERTY(QString region READ region CONSTANT)
    Q_PROPERTY(QString brief READ brief CONSTANT)
    Q_PROPERTY(QString displayName READ displayName CONSTANT)
    Q_PROPERTY(QString gender READ gender CONSTANT)
    Q_PROPERTY(QString createdAt READ createdAt CONSTANT)
    Q_PROPERTY(QString previewAudioUrl READ previewAudioUrl CONSTANT)

public:
    explicit VoiceRecord(QObject *parent = nullptr);
    VoiceRecord(const CloneResult &result, QObject *parent = nullptr);

    QString voiceId() const;
    QString provider() const;
    QString model() const;
    QString region() const;
    QString brief() const;
    QString displayName() const;
    QString gender() const;
    QString createdAt() const;
    QString previewAudioUrl() const;

    QJsonObject toJson() const;
    static VoiceRecord *fromJson(const QJsonObject &obj, QObject *parent = nullptr);

private:
    QString m_voiceId;
    QString m_provider;
    QString m_model;
    QString m_region;
    QString m_brief;
    QString m_displayName;
    QString m_gender;
    QString m_createdAt;
    QString m_previewAudioUrl;
};
