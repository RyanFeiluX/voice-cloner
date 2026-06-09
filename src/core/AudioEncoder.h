#pragma once

#include <QObject>
#include <QString>

class AudioEncoder : public QObject {
    Q_OBJECT

public:
    explicit AudioEncoder(QObject *parent = nullptr);

    Q_INVOKABLE QString encodeFileToBase64(const QString &filePath) const;
    Q_INVOKABLE QString toDataUri(const QString &base64Data, const QString &mimeType = "audio/mpeg") const;
    Q_INVOKABLE QString detectMimeType(const QString &filePath) const;
    Q_INVOKABLE bool validateAudioFile(const QString &filePath, QString &errorOut) const;
    Q_INVOKABLE QString cozeAudioFormat(const QString &filePath) const;
};
