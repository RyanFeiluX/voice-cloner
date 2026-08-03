#pragma once

#include <QObject>
#include <QQmlApplicationEngine>
#include <QList>
#include <QTranslator>
#include "src/core/VoiceRecord.h"
#include "src/core/QwenVoiceCloner.h"
#include "src/core/CozeVoiceCloner.h"
#include "src/core/CosyVoiceVoiceCloner.h"
#include "src/core/LogModel.h"
#include "src/core/MediaExtractor.h"
#include "src/app/Config.h"
#include "version.h"

struct CloneRequestParams {
    QString targetModel;
    QString preferredName;
    QString displayName;
    QString gender;
    QString language;
    QString text;
};

class Application : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool busy READ isBusy NOTIFY busyChanged)
    Q_PROPERTY(int voiceCount READ voiceCount NOTIFY voiceCountChanged)
    Q_PROPERTY(LogModel* logModel READ logModel CONSTANT)
    Q_PROPERTY(QVariantList voices READ voices NOTIFY voiceCountChanged)
    Q_PROPERTY(int activeProvider READ activeProvider WRITE setActiveProvider NOTIFY activeProviderChanged)
    Q_PROPERTY(bool isCozeMode READ isCozeMode NOTIFY activeProviderChanged)
    Q_PROPERTY(bool isCosyVoiceMode READ isCosyVoiceMode NOTIFY activeProviderChanged)
    Q_PROPERTY(QString version READ version CONSTANT)
    Q_PROPERTY(bool ffmpegAvailable READ ffmpegAvailable NOTIFY ffmpegAvailableChanged)

public:
    explicit Application(QObject *parent = nullptr);
    ~Application();

    void initialize(QQmlApplicationEngine &engine);
    void setInitialTranslator(QTranslator *translator);
    Q_INVOKABLE void loadTranslation(const QString &lang);

    bool isBusy() const;
    int voiceCount() const;
    LogModel* logModel() const;
    QVariantList voices() const;
    int activeProvider() const;
    bool isCozeMode() const;
    bool isCosyVoiceMode() const;
    QString version() const;
    bool ffmpegAvailable() const;

    Q_INVOKABLE void setActiveProvider(int provider);

    Q_INVOKABLE void cloneVoice(
        const QString &audioFilePath,
        const QString &targetModel,
        const QString &preferredName,
        const QString &displayName,
        const QString &gender,
        const QString &language,
        const QString &text = {}
    );

    Q_INVOKABLE void removeVoice(int index);
    Q_INVOKABLE void exportVoices(const QString &filePath);
    Q_INVOKABLE void importVoices(const QString &filePath);
    Q_INVOKABLE void copyToClipboard(const QString &text);
    Q_INVOKABLE void listOnlineVoices();
    Q_INVOKABLE void deleteOnlineVoice(const QString &voiceId);
    Q_INVOKABLE void previewVoice(const QString &voiceId, const QString &text, const QString &model);

signals:
    void busyChanged();
    void voiceCountChanged();
    void voiceCloned(const QString &voiceId, const QString &provider, const QString &model);
    void cloneError(const QString &message);
    void onlineVoiceListReceived(const QVariantList &voices);
    void onlineVoiceDeleted(const QString &voiceId, bool success, const QString &errorMessage);
    void activeProviderChanged();
    void previewReady(const QString &audioUrl);
    void ffmpegAvailableChanged();

private slots:
    void onVoiceCreated(const CloneResult &result);
    void onCloneError(const QString &message);
    void onVoiceListReceived(const QVariantList &voices);
    void onVoiceDeleted(const QString &voiceId, bool success, const QString &errorMessage);
    void onPreviewReady(const QString &audioUrl);
    void onExtractionFinished(const QString &audioFilePath);
    void onExtractionFailed(const QString &errorMessage);

    void onDurationReady(double durationSec);
    void onDurationCheckFailed(const QString &error);
    void onTrimFinished(const QString &outputPath);
    void onTrimFailed(const QString &error);

private:
    void loadVoices();
    void saveVoices();
    VoiceCloner* activeCloner() const;
    void checkAndTrimAudio(const QString &audioFilePath);
    void proceedWithClone(const QString &audioFilePath);

    Config *m_config;
    QwenVoiceCloner *m_qwenCloner;
    CozeVoiceCloner *m_cozeCloner;
    CosyVoiceVoiceCloner *m_cosyvoiceCloner;
    LogModel *m_logModel;
    MediaExtractor *m_mediaExtractor;
    QList<VoiceRecord *> m_voices;
    QString m_pendingDisplayName;
    QString m_pendingGender;
    CloneRequestParams m_pendingCloneParams;
    ProviderType m_activeProvider = ProviderType::Qwen;
    QTranslator *m_translator = nullptr;
    QTranslator *m_initialTranslator = nullptr;
    QQmlApplicationEngine *m_engine = nullptr;
    QString m_pendingAudioPath;
};
