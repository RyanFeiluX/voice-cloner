#include "src/core/AudioEncoder.h"
#include <QFile>
#include <QFileInfo>
#include <QByteArray>

AudioEncoder::AudioEncoder(QObject *parent) : QObject(parent) {}

QString AudioEncoder::encodeFileToBase64(const QString &filePath) const
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly))
        return QString();

    QByteArray data = file.readAll();
    return data.toBase64();
}

QString AudioEncoder::toDataUri(const QString &base64Data, const QString &mimeType) const
{
    return QString("data:%1;base64,%2").arg(mimeType, base64Data);
}

QString AudioEncoder::detectMimeType(const QString &filePath) const
{
    QString suffix = QFileInfo(filePath).suffix().toLower();
    if (suffix == "wav") return "audio/wav";
    if (suffix == "mp3") return "audio/mpeg";
    if (suffix == "m4a") return "audio/mp4";
    if (suffix == "ogg") return "audio/ogg";
    if (suffix == "aac") return "audio/aac";
    if (suffix == "pcm") return "audio/pcm";
    if (suffix == "flac") return "audio/flac";
    return "audio/mpeg";
}

bool AudioEncoder::validateAudioFile(const QString &filePath, QString &errorOut) const
{
    QFileInfo info(filePath);
    if (!info.exists()) {
        errorOut = QObject::tr("File does not exist");
        return false;
    }

    QStringList validExtensions = {"wav", "mp3", "m4a", "ogg", "aac", "pcm"};
    QString suffix = info.suffix().toLower();
    if (!validExtensions.contains(suffix)) {
        errorOut = QObject::tr("Unsupported format: .%1. Use WAV, MP3, M4A, OGG, AAC, or PCM").arg(suffix);
        return false;
    }

    if (info.size() > 10 * 1024 * 1024) {
        errorOut = QObject::tr("File exceeds 10 MB limit");
        return false;
    }

    if (info.size() < 1024) {
        errorOut = QObject::tr("File is too small (minimum ~1KB)");
        return false;
    }

    return true;
}

QString AudioEncoder::cozeAudioFormat(const QString &filePath) const
{
    QString suffix = QFileInfo(filePath).suffix().toLower();
    if (suffix == "wav") return "wav";
    if (suffix == "mp3") return "mp3";
    if (suffix == "ogg") return "ogg";
    if (suffix == "m4a") return "m4a";
    if (suffix == "aac") return "aac";
    if (suffix == "pcm") return "pcm";
    return "mp3";
}

bool AudioEncoder::isVideoFile(const QString &filePath) const
{
    QFileInfo info(filePath);
    QString suffix = info.suffix().toLower();
    return m_videoExtensions.contains(suffix);
}

bool AudioEncoder::validateVideoFile(const QString &filePath, QString &errorOut) const
{
    QFileInfo info(filePath);
    if (!info.exists()) {
        errorOut = QObject::tr("File does not exist");
        return false;
    }

    if (!isVideoFile(filePath)) {
        errorOut = QObject::tr("Unsupported video format: .%1. Supported: MP4, MKV, AVI, MOV, FLV, WebM, WMV").arg(info.suffix());
        return false;
    }

    if (info.size() > 500 * 1024 * 1024) {
        errorOut = QObject::tr("Video file exceeds 500 MB limit");
        return false;
    }

    if (info.size() < 1024) {
        errorOut = QObject::tr("File is too small");
        return false;
    }

    return true;
}
