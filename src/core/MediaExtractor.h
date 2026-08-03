#pragma once

#include <QObject>
#include <QString>
#include <QStringList>
#include <QProcess>

class MediaExtractor : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool available READ isAvailable NOTIFY availabilityChanged)

public:
    explicit MediaExtractor(QObject *parent = nullptr);
    ~MediaExtractor();

    Q_INVOKABLE bool isVideoFile(const QString &filePath) const;
    Q_INVOKABLE bool isAvailable() const;
    Q_INVOKABLE void extractAudio(const QString &videoFilePath);

    Q_INVOKABLE void getAudioDuration(const QString &audioFilePath);
    Q_INVOKABLE void trimAudio(const QString &inputPath, double maxDurationSec);

    QString ffmpegPath() const;
    void setFfmpegPath(const QString &path);

signals:
    void extractionFinished(const QString &audioFilePath);
    void extractionFailed(const QString &errorMessage);
    void availabilityChanged();

    void durationReady(double durationSec);
    void durationCheckFailed(const QString &error);
    void trimFinished(const QString &outputPath);
    void trimFailed(const QString &error);

private slots:
    void onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus);
    void onProcessError(QProcess::ProcessError error);

    void onDurationProcessFinished(int exitCode, QProcess::ExitStatus exitStatus);
    void onTrimProcessFinished(int exitCode, QProcess::ExitStatus exitStatus);

private:
    QString findFfmpeg() const;
    QString findFfprobe() const;
    QString ffprobePath() const;

    QProcess *m_process = nullptr;
    QProcess *m_durationProcess = nullptr;
    QProcess *m_trimProcess = nullptr;

    QString m_currentVideoPath;
    QString m_ffmpegPath;
    QString m_trimInputPath;
    QStringList m_videoExtensions = {
        "mp4", "mkv", "avi", "mov", "flv", "webm",
        "wmv", "m4v", "3gp", "ts", "mpeg", "mpg"
    };
};
