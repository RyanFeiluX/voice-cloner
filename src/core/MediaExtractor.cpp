#include "src/core/MediaExtractor.h"

#include <QCoreApplication>
#include <QFileInfo>
#include <QStandardPaths>
#include <QUuid>
#include <QDir>
#include <QDebug>

MediaExtractor::MediaExtractor(QObject *parent)
    : QObject(parent)
    , m_process(new QProcess(this))
    , m_durationProcess(new QProcess(this))
    , m_trimProcess(new QProcess(this))
{
    connect(m_process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, &MediaExtractor::onProcessFinished);
    connect(m_process, &QProcess::errorOccurred,
            this, &MediaExtractor::onProcessError);

    connect(m_durationProcess, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, &MediaExtractor::onDurationProcessFinished);
    connect(m_durationProcess, &QProcess::errorOccurred,
            this, [this](QProcess::ProcessError) {
        emit durationCheckFailed(tr("Failed to check audio duration."));
    });

    connect(m_trimProcess, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, &MediaExtractor::onTrimProcessFinished);
    connect(m_trimProcess, &QProcess::errorOccurred,
            this, [this](QProcess::ProcessError) {
        emit trimFailed(tr("Failed to trim audio."));
    });
}

MediaExtractor::~MediaExtractor()
{
    if (m_process && m_process->state() != QProcess::NotRunning) {
        m_process->kill();
        m_process->waitForFinished(1000);
    }
    if (m_durationProcess && m_durationProcess->state() != QProcess::NotRunning) {
        m_durationProcess->kill();
        m_durationProcess->waitForFinished(1000);
    }
    if (m_trimProcess && m_trimProcess->state() != QProcess::NotRunning) {
        m_trimProcess->kill();
        m_trimProcess->waitForFinished(1000);
    }
}

bool MediaExtractor::isVideoFile(const QString &filePath) const
{
    QFileInfo info(filePath);
    QString suffix = info.suffix().toLower();
    return m_videoExtensions.contains(suffix);
}

bool MediaExtractor::isAvailable() const
{
    QString path = findFfmpeg();
    return !path.isEmpty();
}

QString MediaExtractor::ffmpegPath() const
{
    return m_ffmpegPath.isEmpty() ? findFfmpeg() : m_ffmpegPath;
}

void MediaExtractor::setFfmpegPath(const QString &path)
{
    m_ffmpegPath = path;
    emit availabilityChanged();
}

QString MediaExtractor::findFfmpeg() const
{
    if (!m_ffmpegPath.isEmpty() && QFile::exists(m_ffmpegPath)) {
        return m_ffmpegPath;
    }

    QString appDir = QCoreApplication::applicationDirPath();
    QString bundledPath = appDir + "/ffmpeg.exe";
    if (QFile::exists(bundledPath)) {
        return bundledPath;
    }

    QString bundledToolPath = appDir + "/tools/ffmpeg.exe";
    if (QFile::exists(bundledToolPath)) {
        return bundledToolPath;
    }

    return QString();
}

void MediaExtractor::extractAudio(const QString &videoFilePath)
{
    if (m_process && m_process->state() != QProcess::NotRunning) {
        emit extractionFailed(tr("Audio extraction is already in progress. Please wait or cancel the current operation."));
        return;
    }

    QString ffmpeg = ffmpegPath();
    if (ffmpeg.isEmpty()) {
        emit extractionFailed(tr("FFmpeg not found. Please ensure the application is properly installed with FFmpeg support."));
        return;
    }

    QFileInfo videoInfo(videoFilePath);
    if (!videoInfo.exists()) {
        emit extractionFailed(tr("Video file does not exist: %1").arg(videoFilePath));
        return;
    }

    m_currentVideoPath = videoFilePath;

    QString tempDir = QStandardPaths::writableLocation(QStandardPaths::TempLocation);
    QString outputPath = tempDir + "/voicecloner_audio_" +
                         QUuid::createUuid().toString(QUuid::WithoutBraces) + ".wav";

    QStringList args;
    args << "-y";
    args << "-i" << videoFilePath;
    args << "-vn";
    args << "-acodec" << "pcm_s16le";
    args << "-ar" << "16000";
    args << "-ac" << "1";
    args << "-f" << "wav";
    args << outputPath;

    m_process->setProgram(ffmpeg);
    m_process->setArguments(args);
    m_process->setProcessChannelMode(QProcess::ForwardedChannels);

    qDebug() << "Starting FFmpeg extraction:" << ffmpeg << args.join(" ");
    m_process->start();
}

void MediaExtractor::onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus)
{
    if (exitStatus == QProcess::CrashExit) {
        emit extractionFailed(tr("Audio extraction failed: FFmpeg process crashed. Please try again with a different video file."));
        return;
    }

    if (exitCode != 0) {
        QString errorMsg = QString::fromLocal8Bit(m_process->readAllStandardError());
        qWarning() << "FFmpeg extraction failed with exit code" << exitCode << ":" << errorMsg.left(500);

        QString userMsg = tr("Audio extraction failed. ");
        if (errorMsg.contains("Invalid data found", Qt::CaseInsensitive) ||
            errorMsg.contains("not found", Qt::CaseInsensitive)) {
            userMsg += tr("The video file may be corrupted or in an unsupported format.");
        } else if (errorMsg.contains("No audio", Qt::CaseInsensitive) ||
                   errorMsg.contains("does not contain any stream", Qt::CaseInsensitive)) {
            userMsg += tr("The video file does not contain an audio track.");
        } else {
            userMsg += tr("Please try with a different video file.");
        }
        emit extractionFailed(userMsg);
        return;
    }

    QString tempDir = QStandardPaths::writableLocation(QStandardPaths::TempLocation);
    QStringList tempFiles = QDir(tempDir).entryList(QStringList() << "voicecloner_audio_*.wav",
                                                    QDir::Files, QDir::Time);
    if (tempFiles.isEmpty()) {
        emit extractionFailed(tr("Audio extraction produced no output file."));
        return;
    }

    QString outputPath = tempDir + "/" + tempFiles.first();
    QFileInfo outInfo(outputPath);
    if (!outInfo.exists() || outInfo.size() < 1024) {
        if (outInfo.exists()) {
            QFile::remove(outputPath);
        }
        emit extractionFailed(tr("Extracted audio file is too small or invalid. The video may not contain usable audio."));
        return;
    }

    qDebug() << "Audio extraction successful:" << outputPath << "size:" << outInfo.size();
    emit extractionFinished(outputPath);
}

void MediaExtractor::onProcessError(QProcess::ProcessError error)
{
    QString errorMsg;
    switch (error) {
    case QProcess::FailedToStart:
        errorMsg = tr("Cannot start FFmpeg process. Please check that FFmpeg is properly installed.");
        break;
    case QProcess::Crashed:
        errorMsg = tr("FFmpeg process crashed during audio extraction.");
        break;
    case QProcess::Timedout:
        errorMsg = tr("Audio extraction timed out. The video file may be too large.");
        break;
    case QProcess::WriteError:
    case QProcess::ReadError:
        errorMsg = tr("Communication error with FFmpeg during audio extraction.");
        break;
    case QProcess::UnknownError:
    default:
        errorMsg = tr("Unknown error occurred during audio extraction.");
        break;
    }
    emit extractionFailed(errorMsg);
}

QString MediaExtractor::findFfprobe() const
{
    QString appDir = QCoreApplication::applicationDirPath();
    QString ffprobePath = appDir + "/ffprobe.exe";
    if (QFile::exists(ffprobePath)) {
        return ffprobePath;
    }

    QString ffprobeToolPath = appDir + "/tools/ffprobe.exe";
    if (QFile::exists(ffprobeToolPath)) {
        return ffprobeToolPath;
    }

    return QString();
}

QString MediaExtractor::ffprobePath() const
{
    return findFfprobe();
}

void MediaExtractor::getAudioDuration(const QString &audioFilePath)
{
    QString ffprobe = ffprobePath();
    if (ffprobe.isEmpty()) {
        emit durationCheckFailed(tr("FFprobe not found. Cannot check audio duration."));
        return;
    }

    QFileInfo fileInfo(audioFilePath);
    if (!fileInfo.exists()) {
        emit durationCheckFailed(tr("Audio file does not exist."));
        return;
    }

    QStringList args;
    args << "-v" << "quiet";
    args << "-show_entries" << "format=duration";
    args << "-of" << "default=noprint_wrappers=1:nokey=1";
    args << audioFilePath;

    m_durationProcess->setProgram(ffprobe);
    m_durationProcess->setArguments(args);
    m_durationProcess->start();
}

void MediaExtractor::onDurationProcessFinished(int exitCode, QProcess::ExitStatus exitStatus)
{
    if (exitStatus == QProcess::CrashExit || exitCode != 0) {
        emit durationCheckFailed(tr("Failed to get audio duration."));
        return;
    }

    QString durationStr = QString::fromLocal8Bit(m_durationProcess->readAllStandardOutput()).trimmed();
    bool ok = false;
    double duration = durationStr.toDouble(&ok);

    if (!ok || duration <= 0) {
        emit durationCheckFailed(tr("Invalid audio duration value."));
        return;
    }

    emit durationReady(duration);
}

void MediaExtractor::trimAudio(const QString &inputPath, double maxDurationSec)
{
    QString ffmpeg = ffmpegPath();
    if (ffmpeg.isEmpty()) {
        emit trimFailed(tr("FFmpeg not found. Cannot trim audio."));
        return;
    }

    QFileInfo fileInfo(inputPath);
    if (!fileInfo.exists()) {
        emit trimFailed(tr("Input audio file does not exist."));
        return;
    }

    m_trimInputPath = inputPath;

    QString tempDir = QStandardPaths::writableLocation(QStandardPaths::TempLocation);
    QString outputPath = tempDir + "/voicecloner_trimmed_" +
                         QUuid::createUuid().toString(QUuid::WithoutBraces) + ".wav";

    QStringList args;
    args << "-y";
    args << "-i" << inputPath;
    args << "-t" << QString::number(maxDurationSec, 'f', 2);
    args << "-acodec" << "pcm_s16le";
    args << "-ar" << "16000";
    args << "-ac" << "1";
    args << "-f" << "wav";
    args << outputPath;

    m_trimProcess->setProgram(ffmpeg);
    m_trimProcess->setArguments(args);
    m_trimProcess->start();
}

void MediaExtractor::onTrimProcessFinished(int exitCode, QProcess::ExitStatus exitStatus)
{
    if (exitStatus == QProcess::CrashExit || exitCode != 0) {
        emit trimFailed(tr("Audio trimming failed."));
        return;
    }

    QString tempDir = QStandardPaths::writableLocation(QStandardPaths::TempLocation);
    QStringList tempFiles = QDir(tempDir).entryList(QStringList() << "voicecloner_trimmed_*.wav",
                                                    QDir::Files, QDir::Time);
    if (tempFiles.isEmpty()) {
        emit trimFailed(tr("Trimmed audio file not found."));
        return;
    }

    QString outputPath = tempDir + "/" + tempFiles.first();
    QFileInfo outInfo(outputPath);
    if (!outInfo.exists() || outInfo.size() < 1024) {
        if (outInfo.exists()) {
            QFile::remove(outputPath);
        }
        emit trimFailed(tr("Trimmed audio file is too small or invalid."));
        return;
    }

    emit trimFinished(outputPath);
}
