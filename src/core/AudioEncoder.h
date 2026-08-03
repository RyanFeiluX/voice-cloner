#pragma once

#include <QObject>
#include <QString>
#include <QStringList>

class AudioEncoder : public QObject {
    Q_OBJECT

public:
    explicit AudioEncoder(QObject *parent = nullptr);

    Q_INVOKABLE QString encodeFileToBase64(const QString &filePath) const;
    Q_INVOKABLE QString toDataUri(const QString &base64Data, const QString &mimeType = "audio/mpeg") const;
    Q_INVOKABLE QString detectMimeType(const QString &filePath) const;
    Q_INVOKABLE bool validateAudioFile(const QString &filePath, QString &errorOut) const;
    Q_INVOKABLE QString cozeAudioFormat(const QString &filePath) const;

    Q_INVOKABLE bool isVideoFile(const QString &filePath) const;
    Q_INVOKABLE bool validateVideoFile(const QString &filePath, QString &errorOut) const;

private:
    QStringList m_videoExtensions = {
        "mp4", "mkv", "avi", "mov", "flv", "webm",
        "wmv", "m4v", "3gp", "ts", "mpeg", "mpg"
    };
};
