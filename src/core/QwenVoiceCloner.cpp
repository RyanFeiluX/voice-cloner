#include "src/core/QwenVoiceCloner.h"
#include "src/core/AudioEncoder.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFileInfo>

QwenVoiceCloner::QwenVoiceCloner(Config *config, QObject *parent)
    : VoiceCloner(parent)
    , m_config(config)
    , m_networkManager(new QNetworkAccessManager(this))
{
    connect(m_networkManager, &QNetworkAccessManager::finished,
            this, &QwenVoiceCloner::onReplyFinished);
}

bool QwenVoiceCloner::isBusy() const { return m_busy; }

QString QwenVoiceCloner::providerName() const { return "Qwen"; }

QStringList QwenVoiceCloner::availableModels() const
{
    return {
        "qwen3-tts-vc-2026-01-22",
        "qwen3-tts-vc-realtime-2026-01-15",
        "qwen3-tts-vc-realtime-2025-11-27",
        "qwen3.5-omni-plus-realtime",
        "qwen3.5-omni-flash-realtime"
    };
}

QStringList QwenVoiceCloner::supportedLanguages() const
{
    return {"zh", "en", "de", "it", "pt", "es", "ja", "ko", "fr", "ru"};
}

void QwenVoiceCloner::createVoice(
    const QString &audioFilePath,
    const QString &targetModel,
    const QString &preferredName,
    const QString &language)
{
    if (m_busy) {
        emit error("Already processing a request");
        return;
    }

    emit logMessage("INFO", "HTTP", "--- New Voice Cloning Request ---");

    AudioEncoder encoder;
    QString validationError;
    if (!encoder.validateAudioFile(audioFilePath, validationError)) {
        emit logMessage("ERROR", "HTTP", "Validation failed: " + validationError);
        emit error(validationError);
        return;
    }

    QString base64Data = encoder.encodeFileToBase64(audioFilePath);
    if (base64Data.isEmpty()) {
        emit logMessage("ERROR", "HTTP", "Failed to read audio file");
        emit error("Failed to read audio file");
        return;
    }

    QString mimeType = encoder.detectMimeType(audioFilePath);
    QString dataUri = encoder.toDataUri(base64Data, mimeType);

    emit logMessage("INFO", "HTTP", QString("Audio file: %1 (%2, %3 bytes base64)")
        .arg(QFileInfo(audioFilePath).fileName())
        .arg(mimeType)
        .arg(base64Data.size()));

    QString payload = buildPayload(dataUri, targetModel, preferredName, language);

    QString urlStr = baseUrl() + "/services/audio/tts/customization";
    QUrl url(urlStr);
    QNetworkRequest request{url};
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization", "Bearer " + m_config->apiKey().toUtf8());

    m_busy = true;
    m_pendingTargetModel = targetModel;
    emit busyChanged();

    emit logMessage("SEND", "HTTP", QString("POST %1").arg(urlStr));
    emit logMessage("SEND", "HTTP", QString("  model: qwen-voice-enrollment"));
    emit logMessage("SEND", "HTTP", QString("  target_model: %1").arg(targetModel));
    emit logMessage("SEND", "HTTP", QString("  preferred_name: %1").arg(preferredName));
    emit logMessage("SEND", "HTTP", QString("  language: %1").arg(language));
    emit logMessage("SEND", "HTTP", QString("  audio.data: data:%1;base64,[%2 chars]")
        .arg(mimeType).arg(base64Data.size()));

    m_networkManager->post(request, payload.toUtf8());
}

void QwenVoiceCloner::onReplyFinished(QNetworkReply *reply)
{
    m_busy = false;
    emit busyChanged();

    CloneResult result;
    result.provider = "Qwen";
    result.model = m_pendingTargetModel;
    result.region = m_config->region() == Region::Beijing ? "Beijing" : "Singapore";

    int httpStatus = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    QByteArray responseData = reply->readAll();

    emit logMessage("RECV", "HTTP", QString("HTTP %1 (%2 bytes)")
        .arg(httpStatus).arg(responseData.size()));

    if (reply->error() != QNetworkReply::NoError) {
        result.success = false;
        result.errorMessage = reply->errorString();

        QJsonDocument doc = QJsonDocument::fromJson(responseData);
        if (doc.isObject()) {
            QJsonObject obj = doc.object();
            if (obj.contains("message"))
                result.errorMessage = obj["message"].toString();
            if (obj.contains("code"))
                result.errorMessage += " [" + obj["code"].toString() + "]";
        }

        emit logMessage("ERROR", "HTTP", "Request failed: " + result.errorMessage);
        if (!responseData.isEmpty()) {
            QJsonDocument doc = QJsonDocument::fromJson(responseData);
            emit logMessage("RECV", "HTTP", QString("Response body:\n%1")
                .arg(QString::fromUtf8(doc.toJson(QJsonDocument::Indented))));
        }

        reply->deleteLater();
        emit voiceCreated(result);
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(responseData);
    QJsonObject obj = doc.object();
    QJsonObject output = obj["output"].toObject();

    result.success = true;
    result.voiceId = output["voice"].toString();
    result.brief = QString("Created via %1 (%2)").arg(result.model, result.region);

    emit logMessage("RECV", "HTTP", QString("Response body:\n%1")
        .arg(QString::fromUtf8(doc.toJson(QJsonDocument::Indented))));
    emit logMessage("OK", "HTTP", QString("Voice ID: %1").arg(result.voiceId));

    if (output["fallback_mode"].toBool()) {
        emit logMessage("WARN", "HTTP",
            QString("Fallback mode: %1").arg(output["fallback_reason"].toString()));
    }

    reply->deleteLater();
    emit voiceCreated(result);
}

QString QwenVoiceCloner::baseUrl() const
{
    return m_config->regionBaseUrl();
}

QString QwenVoiceCloner::buildPayload(
    const QString &dataUri,
    const QString &targetModel,
    const QString &preferredName,
    const QString &language) const
{
    QJsonObject audio;
    audio["data"] = dataUri;

    QJsonObject input;
    input["action"] = "create";
    input["target_model"] = targetModel;
    input["preferred_name"] = preferredName;
    input["audio"] = audio;

    if (!language.isEmpty())
        input["language"] = language;

    QJsonObject payload;
    payload["model"] = "qwen-voice-enrollment";
    payload["input"] = input;

    return QJsonDocument(payload).toJson(QJsonDocument::Compact);
}
