#include "src/app/Application.h"
#include "src/core/AudioEncoder.h"
#include <QQmlContext>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonArray>
#include <QStandardPaths>
#include <QDir>
#include <QGuiApplication>
#include <QClipboard>
#include <QTranslator>

Application::Application(QObject *parent)
    : QObject(parent)
    , m_config(new Config(this))
    , m_qwenCloner(new QwenVoiceCloner(m_config, this))
    , m_cozeCloner(new CozeVoiceCloner(m_config, this))
    , m_cosyvoiceCloner(new CosyVoiceVoiceCloner(m_config, this))
    , m_logModel(new LogModel(this))
    , m_mediaExtractor(new MediaExtractor(this))
{
    connect(m_qwenCloner, &VoiceCloner::voiceCreated, this, &Application::onVoiceCreated);
    connect(m_qwenCloner, &VoiceCloner::error, this, &Application::onCloneError);
    connect(m_qwenCloner, &VoiceCloner::voiceListReceived, this, &Application::onVoiceListReceived);
    connect(m_qwenCloner, &VoiceCloner::voiceDeleted, this, &Application::onVoiceDeleted);
    connect(m_qwenCloner, &VoiceCloner::previewReady, this, &Application::onPreviewReady);

    connect(m_qwenCloner, &QwenVoiceCloner::logMessage,
            this, [this](const QString &level, const QString &cat, const QString &msg) {
        m_logModel->append(level, cat, msg);
    });

    connect(m_cozeCloner, &VoiceCloner::voiceCreated, this, &Application::onVoiceCreated);
    connect(m_cozeCloner, &VoiceCloner::error, this, &Application::onCloneError);
    connect(m_cozeCloner, &VoiceCloner::voiceListReceived, this, &Application::onVoiceListReceived);
    connect(m_cozeCloner, &VoiceCloner::voiceDeleted, this, &Application::onVoiceDeleted);
    connect(m_cozeCloner, &VoiceCloner::previewReady, this, &Application::onPreviewReady);

    connect(m_cozeCloner, &CozeVoiceCloner::logMessage,
            this, [this](const QString &level, const QString &cat, const QString &msg) {
        m_logModel->append(level, cat, msg);
    });

    connect(m_cosyvoiceCloner, &VoiceCloner::voiceCreated, this, &Application::onVoiceCreated);
    connect(m_cosyvoiceCloner, &VoiceCloner::error, this, &Application::onCloneError);
    connect(m_cosyvoiceCloner, &VoiceCloner::voiceListReceived, this, &Application::onVoiceListReceived);
    connect(m_cosyvoiceCloner, &VoiceCloner::voiceDeleted, this, &Application::onVoiceDeleted);
    connect(m_cosyvoiceCloner, &VoiceCloner::previewReady, this, &Application::onPreviewReady);

    connect(m_cosyvoiceCloner, &CosyVoiceVoiceCloner::logMessage,
            this, [this](const QString &level, const QString &cat, const QString &msg) {
        m_logModel->append(level, cat, msg);
    });

    connect(m_mediaExtractor, &MediaExtractor::extractionFinished,
            this, &Application::onExtractionFinished);
    connect(m_mediaExtractor, &MediaExtractor::extractionFailed,
            this, &Application::onExtractionFailed);
    connect(m_mediaExtractor, &MediaExtractor::availabilityChanged,
            this, &Application::ffmpegAvailableChanged);

    connect(m_mediaExtractor, &MediaExtractor::durationReady,
            this, &Application::onDurationReady);
    connect(m_mediaExtractor, &MediaExtractor::durationCheckFailed,
            this, &Application::onDurationCheckFailed);
    connect(m_mediaExtractor, &MediaExtractor::trimFinished,
            this, &Application::onTrimFinished);
    connect(m_mediaExtractor, &MediaExtractor::trimFailed,
            this, &Application::onTrimFailed);

    m_logModel->append("INFO", "App", tr("VoiceCloner initialized"));
    loadVoices();
    emit activeProviderChanged();
    emit ffmpegAvailableChanged();
}

Application::~Application() {}

void Application::setInitialTranslator(QTranslator *translator)
{
    m_initialTranslator = translator;
    m_translator = translator;
}

void Application::initialize(QQmlApplicationEngine &engine)
{
    m_engine = &engine;
    engine.rootContext()->setContextProperty("app", this);
    engine.rootContext()->setContextProperty("config", m_config);

    QString savedLang = m_config->uiLanguage();
    if (!savedLang.isEmpty())
        loadTranslation(savedLang);
}

void Application::loadTranslation(const QString &lang)
{
    QGuiApplication *app = qobject_cast<QGuiApplication *>(QCoreApplication::instance());
    if (!app) return;

    // Remove old translator
    if (m_translator) {
        app->removeTranslator(m_translator);
        if (m_translator != m_initialTranslator) {
            delete m_translator;
        }
        m_translator = nullptr;
    }

    if (lang == "en" || lang.isEmpty()) {
        // English is the source language, no .qm needed
        m_config->setUiLanguage(lang);
        if (m_engine) m_engine->retranslate();
        return;
    }

    m_translator = new QTranslator(app);
    if (m_translator->load("VoiceCloner_" + lang, ":/i18n")) {
        app->installTranslator(m_translator);
        m_config->setUiLanguage(lang);
        if (m_engine) m_engine->retranslate();
    } else {
        delete m_translator;
        m_translator = nullptr;
    }
}

bool Application::isBusy() const { return activeCloner()->isBusy(); }

int Application::voiceCount() const { return m_voices.size(); }

LogModel* Application::logModel() const { return m_logModel; }

QString Application::version() const { return APP_VERSION; }

QVariantList Application::voices() const
{
    QVariantList list;
    for (VoiceRecord *record : m_voices) {
        QVariantMap map;
        map["voiceId"] = record->voiceId();
        map["provider"] = record->provider();
        map["model"] = record->model();
        map["region"] = record->region();
        map["brief"] = record->brief();
        map["displayName"] = record->displayName();
        map["gender"] = record->gender();
        map["createdAt"] = record->createdAt();
        map["previewAudioUrl"] = record->previewAudioUrl();
        list.append(map);
    }
    return list;
}

int Application::activeProvider() const
{
    return static_cast<int>(m_activeProvider);
}

bool Application::isCozeMode() const
{
    return m_activeProvider == ProviderType::Coze;
}

bool Application::isCosyVoiceMode() const
{
    return m_activeProvider == ProviderType::CosyVoice;
}

bool Application::ffmpegAvailable() const
{
    return m_mediaExtractor && m_mediaExtractor->isAvailable();
}

void Application::setActiveProvider(int provider)
{
    auto p = static_cast<ProviderType>(provider);
    if (m_activeProvider != p) {
        m_activeProvider = p;
        const char *name = "Qwen";
        if (p == ProviderType::Coze) name = "Coze";
        else if (p == ProviderType::CosyVoice) name = "CosyVoice";
        m_logModel->append("INFO", "App", tr("Switched to provider: %1").arg(name));
        emit activeProviderChanged();
        emit busyChanged();
    }
}

VoiceCloner* Application::activeCloner() const
{
    switch (m_activeProvider) {
    case ProviderType::Coze:
        return static_cast<VoiceCloner*>(m_cozeCloner);
    case ProviderType::CosyVoice:
        return static_cast<VoiceCloner*>(m_cosyvoiceCloner);
    default:
        return static_cast<VoiceCloner*>(m_qwenCloner);
    }
}

void Application::cloneVoice(
    const QString &audioFilePath,
    const QString &targetModel,
    const QString &preferredName,
    const QString &displayName,
    const QString &gender,
    const QString &language,
    const QString &text)
{
    AudioEncoder encoder;
    if (encoder.isVideoFile(audioFilePath)) {
        QString validationError;
        if (!encoder.validateVideoFile(audioFilePath, validationError)) {
            emit cloneError(validationError);
            m_logModel->append("ERROR", "App", validationError);
            return;
        }

        if (!ffmpegAvailable()) {
            emit cloneError(tr("Cannot process video files: FFmpeg is not available. "
                               "Please ensure the application is properly installed."));
            m_logModel->append("ERROR", "App", "FFmpeg not available for video extraction");
            return;
        }

        m_pendingCloneParams = {targetModel, preferredName, displayName, gender, language, text};
        m_pendingDisplayName = displayName;
        m_pendingGender = gender;

        m_logModel->append("INFO", "App",
            tr("Video file detected, extracting audio: %1").arg(QFileInfo(audioFilePath).fileName()));
        m_mediaExtractor->extractAudio(audioFilePath);
        return;
    }

    m_pendingCloneParams = {targetModel, preferredName, displayName, gender, language, text};
    m_pendingDisplayName = displayName;
    m_pendingGender = gender;
    m_logModel->append("INFO", "App",
        tr("Clone request: provider=%1, model=%2, name=%3, display=%4, gender=%5, lang=%6, file=%7")
            .arg(activeCloner()->providerName(), targetModel, preferredName, displayName, gender, language, QFileInfo(audioFilePath).fileName()));

    checkAndTrimAudio(audioFilePath);
}

void Application::checkAndTrimAudio(const QString &audioFilePath)
{
    m_pendingAudioPath = audioFilePath;

    if (!ffmpegAvailable()) {
        m_logModel->append("WARN", "App", "FFmpeg not available, skipping duration check");
        proceedWithClone(audioFilePath);
        return;
    }

    m_logModel->append("INFO", "App", tr("Checking audio duration..."));
    m_mediaExtractor->getAudioDuration(audioFilePath);
}

void Application::onDurationReady(double durationSec)
{
    double maxDuration = activeCloner()->maxAudioDurationSec();
    QString durationStr = QString::number(durationSec, 'f', 1);
    QString maxDurationStr = QString::number(maxDuration, 'f', 1);

    m_logModel->append("INFO", "App",
        tr("Audio duration: %1s, max allowed: %2s").arg(durationStr, maxDurationStr));

    if (durationSec > maxDuration) {
        m_logModel->append("INFO", "App",
            tr("Audio exceeds max duration, trimming to %1s...").arg(maxDurationStr));
        m_mediaExtractor->trimAudio(m_pendingAudioPath, maxDuration);
    } else {
        proceedWithClone(m_pendingAudioPath);
    }
}

void Application::onDurationCheckFailed(const QString &error)
{
    m_logModel->append("WARN", "App",
        tr("Duration check failed: %1. Proceeding with original audio.").arg(error));
    proceedWithClone(m_pendingAudioPath);
}

void Application::onTrimFinished(const QString &outputPath)
{
    m_logModel->append("INFO", "App",
        tr("Audio trimmed successfully, proceeding with clone..."));
    proceedWithClone(outputPath);
}

void Application::onTrimFailed(const QString &error)
{
    m_logModel->append("WARN", "App",
        tr("Audio trimming failed: %1. Proceeding with original audio.").arg(error));
    proceedWithClone(m_pendingAudioPath);
}

void Application::proceedWithClone(const QString &audioFilePath)
{
    activeCloner()->createVoice(audioFilePath, m_pendingCloneParams.targetModel,
                                m_pendingCloneParams.preferredName, m_pendingCloneParams.language,
                                m_pendingCloneParams.text);
}

void Application::removeVoice(int index)
{
    if (index < 0 || index >= m_voices.size()) return;

    VoiceRecord *record = m_voices.takeAt(index);
    m_logModel->append("INFO", "App", tr("Removed voice: %1").arg(record->voiceId()));
    record->deleteLater();
    saveVoices();
    emit voiceCountChanged();
}

void Application::exportVoices(const QString &filePath)
{
    QJsonArray arr;
    for (VoiceRecord *record : m_voices)
        arr.append(record->toJson());

    QFile file(filePath);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(QJsonDocument(arr).toJson());
        m_logModel->append("INFO", "App", tr("Exported %1 voices to %2").arg(m_voices.size()).arg(filePath));
    }
}

void Application::importVoices(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) return;

    QJsonArray arr = QJsonDocument::fromJson(file.readAll()).array();
    int count = 0;
    for (const QJsonValue &val : arr) {
        VoiceRecord *record = VoiceRecord::fromJson(val.toObject(), this);
        if (record) {
            m_voices.append(record);
            count++;
            emit voiceCloned(record->voiceId(), record->provider(), record->model());
        }
    }
    m_logModel->append("INFO", "App", tr("Imported %1 voices from %2").arg(count).arg(filePath));
    saveVoices();
    emit voiceCountChanged();
}

void Application::onVoiceCreated(const CloneResult &result)
{
    if (result.success) {
        CloneResult r = result;
        r.displayName = m_pendingDisplayName;
        r.gender = m_pendingGender;
        VoiceRecord *record = new VoiceRecord(r, this);
        m_voices.append(record);
        saveVoices();
        emit voiceCountChanged();
        emit voiceCloned(result.voiceId, result.provider, result.model);
        m_logModel->append("OK", "API",
            tr("Voice created: %1 (model=%2, display=%3, gender=%4)").arg(result.voiceId, result.model, r.displayName, r.gender));
    } else {
        emit cloneError(result.errorMessage);
        m_logModel->append("ERROR", "API", result.errorMessage);
    }
}

void Application::onCloneError(const QString &message)
{
    emit cloneError(message);
    m_logModel->append("ERROR", "API", message);
}

void Application::loadVoices()
{
    QString path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QFile file(path + "/voices.json");
    if (!file.open(QIODevice::ReadOnly)) return;

    QJsonArray arr = QJsonDocument::fromJson(file.readAll()).array();
    for (const QJsonValue &val : arr) {
        VoiceRecord *record = VoiceRecord::fromJson(val.toObject(), this);
        if (record)
            m_voices.append(record);
    }
    m_logModel->append("INFO", "App", tr("Loaded %1 saved voices").arg(m_voices.size()));
}

void Application::saveVoices()
{
    QString path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(path);

    QJsonArray arr;
    for (VoiceRecord *record : m_voices)
        arr.append(record->toJson());

    QFile file(path + "/voices.json");
    if (file.open(QIODevice::WriteOnly)) {
        file.write(QJsonDocument(arr).toJson());
    }
}

void Application::copyToClipboard(const QString &text)
{
    QGuiApplication::clipboard()->setText(text);
}

void Application::listOnlineVoices()
{
    m_logModel->append("INFO", "App", tr("Listing online voices..."));
    activeCloner()->listVoices();
}

void Application::deleteOnlineVoice(const QString &voiceId)
{
    m_logModel->append("INFO", "App", tr("Deleting online voice: %1").arg(voiceId));
    activeCloner()->deleteVoice(voiceId);
}

void Application::previewVoice(const QString &voiceId, const QString &text, const QString &model)
{
    m_logModel->append("INFO", "App", tr("Preview request: voice=%1, model=%2").arg(voiceId, model));
    activeCloner()->previewVoice(voiceId, text, model);
}

void Application::onPreviewReady(const QString &audioUrl)
{
    m_logModel->append("OK", "App", tr("Preview ready: %1").arg(audioUrl));
    emit previewReady(audioUrl);
}

void Application::onVoiceListReceived(const QVariantList &voices)
{
    emit onlineVoiceListReceived(voices);
}

void Application::onVoiceDeleted(const QString &voiceId, bool success, const QString &errorMessage)
{
    if (success) {
        m_logModel->append("OK", "App", tr("Online voice deleted: %1").arg(voiceId));
    } else {
        m_logModel->append("ERROR", "App", QString("Failed to delete voice %1: %2").arg(voiceId, errorMessage));
    }
    emit onlineVoiceDeleted(voiceId, success, errorMessage);
}

void Application::onExtractionFinished(const QString &audioFilePath)
{
    m_logModel->append("INFO", "App",
        tr("Audio extracted successfully: %1").arg(QFileInfo(audioFilePath).fileName()));

    m_pendingAudioPath = audioFilePath;
    checkAndTrimAudio(audioFilePath);
}

void Application::onExtractionFailed(const QString &errorMessage)
{
    emit cloneError(errorMessage);
    m_logModel->append("ERROR", "App", errorMessage);
}
