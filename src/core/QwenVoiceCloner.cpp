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
    const QString &language,
    const QString &text)
{
    if (m_busy) {
        emit error(tr("Already processing a request"));
        return;
    }

    emit logMessage("INFO", "HTTP", tr("--- New Voice Cloning Request ---"));

    AudioEncoder encoder;
    QString validationError;
    if (!encoder.validateAudioFile(audioFilePath, validationError)) {
        emit logMessage("ERROR", "HTTP", tr("Validation failed: ") + validationError);
        emit error(validationError);
        return;
    }

    QString base64Data = encoder.encodeFileToBase64(audioFilePath);
    if (base64Data.isEmpty()) {
        emit logMessage("ERROR", "HTTP", tr("Failed to read audio file"));
        emit error(tr("Failed to read audio file"));
        return;
    }

    QString mimeType = encoder.detectMimeType(audioFilePath);
    QString dataUri = encoder.toDataUri(base64Data, mimeType);

    emit logMessage("INFO", "HTTP", tr("Audio file: %1 (%2, %3 bytes base64)")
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
    m_pendingRequestType = RequestType::Create;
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

void QwenVoiceCloner::listVoices()
{
    if (m_busy) {
        emit error(tr("Already processing a request"));
        return;
    }

    m_busy = true;
    m_pendingRequestType = RequestType::List;
    m_pendingListPageIndex = 0;
    m_pendingListAllVoices.clear();
    emit busyChanged();

    QString urlStr = baseUrl() + "/services/audio/tts/customization";
    QUrl url(urlStr);
    QNetworkRequest request{url};
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization", "Bearer " + m_config->apiKey().toUtf8());

    QJsonObject input;
    input["action"] = "list";
    input["page_index"] = 0;
    input["page_size"] = 100;

    QJsonObject payload;
    payload["model"] = "qwen-voice-enrollment";
    payload["input"] = input;

    emit logMessage("SEND", "HTTP", QString("POST %1 (list voices)").arg(urlStr));

    m_networkManager->post(request, QJsonDocument(payload).toJson(QJsonDocument::Compact));
}

void QwenVoiceCloner::deleteVoice(const QString &voiceId)
{
    if (m_busy) {
        emit error(tr("Already processing a request"));
        return;
    }

    m_busy = true;
    m_pendingRequestType = RequestType::Delete;
    m_pendingDeleteVoiceId = voiceId;
    emit busyChanged();

    QString urlStr = baseUrl() + "/services/audio/tts/customization";
    QUrl url(urlStr);
    QNetworkRequest request{url};
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization", "Bearer " + m_config->apiKey().toUtf8());

    QJsonObject input;
    input["action"] = "delete";
    input["voice"] = voiceId;

    QJsonObject payload;
    payload["model"] = "qwen-voice-enrollment";
    payload["input"] = input;

    emit logMessage("SEND", "HTTP", QString("POST %1 (delete voice: %2)").arg(urlStr, voiceId));

    m_networkManager->post(request, QJsonDocument(payload).toJson(QJsonDocument::Compact));
}

void QwenVoiceCloner::previewVoice(
    const QString &voiceId,
    const QString &text,
    const QString &model)
{
    if (m_busy) {
        emit error(tr("Already processing a request"));
        return;
    }

    QString previewText = text.isEmpty()
        ? tr("Hello, this is your cloned voice preview.")
        : text;

    QString targetModel = model.isEmpty()
        ? "qwen3-tts-flash"
        : model;

    emit logMessage("INFO", "HTTP", tr("--- DashScope Voice Preview ---"));
    emit logMessage("SEND", "HTTP", QString("voice: %1, model: %2, text: %3")
        .arg(voiceId, targetModel, previewText.left(50)));

    QString urlStr = baseUrl() + "/services/aigc/multimodal-generation/generation";
    QUrl url(urlStr);
    QNetworkRequest request{url};
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization", "Bearer " + m_config->apiKey().toUtf8());

    QJsonObject audio;
    audio["voice"] = voiceId;

    QJsonObject input;
    input["text"] = previewText;

    QJsonObject payload;
    payload["model"] = targetModel;
    payload["input"] = input;

    m_busy = true;
    m_pendingRequestType = RequestType::Preview;
    m_pendingPreviewVoiceId = voiceId;
    m_pendingPreviewModel = targetModel;
    emit busyChanged();

    emit logMessage("SEND", "HTTP", QString("POST %1 (TTS preview)").arg(urlStr));
    m_networkManager->post(request, QJsonDocument(payload).toJson(QJsonDocument::Compact));
}

void QwenVoiceCloner::onReplyFinished(QNetworkReply *reply)
{
    m_busy = false;
    emit busyChanged();

    int httpStatus = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    QByteArray responseData = reply->readAll();

    emit logMessage("RECV", "HTTP", QString("HTTP %1 (%2 bytes)")
        .arg(httpStatus).arg(responseData.size()));

    if (m_pendingRequestType == RequestType::List) {
        if (reply->error() != QNetworkReply::NoError) {
            QString errMsg = reply->errorString();
            QJsonDocument doc = QJsonDocument::fromJson(responseData);
            if (doc.isObject()) {
                QJsonObject obj = doc.object();
                if (obj.contains("message"))
                    errMsg = obj["message"].toString();
                if (obj.contains("code"))
                    errMsg += " [" + obj["code"].toString() + "]";
            }
            emit logMessage("ERROR", "HTTP", tr("List failed: ") + errMsg);
            emit voiceListReceived({});
            reply->deleteLater();
            return;
        }

        QJsonDocument doc = QJsonDocument::fromJson(responseData);
        QJsonObject obj = doc.object();
        QJsonObject output = obj["output"].toObject();
        QJsonArray voiceList = output["voice_list"].toArray();

        QVariantList voices;
        for (const QJsonValue &val : voiceList) {
            QJsonObject v = val.toObject();
            emit logMessage("RECV", "HTTP", QString("Voice entry: %1").arg(
                QString::fromUtf8(QJsonDocument(v).toJson(QJsonDocument::Compact))));
            QVariantMap map;
            map["voice_id"] = v["voice"].toString();
            map["target_model"] = v["target_model"].toString();
            map["gmt_create"] = v["gmt_create"].toString();
            map["gmt_modified"] = v["gmt_modified"].toString();
            map["status"] = v["status"].toString();
            // capture any extra fields
            for (auto it = v.begin(); it != v.end(); ++it) {
                if (!map.contains(it.key()))
                    map[it.key()] = it.value().toString();
            }
            voices.append(map);
        }

        int total = output["total_count"].toInt(voices.size());
        int pageSize = output["page_size"].toInt(100);
        int nextPage = m_pendingListPageIndex + 1;

        m_pendingListAllVoices.append(voices);

        if (voices.size() >= pageSize && nextPage * pageSize < total) {
            m_pendingListPageIndex = nextPage;
            m_busy = false;

            QJsonObject nextInput;
            nextInput["action"] = "list";
            nextInput["page_index"] = nextPage;
            nextInput["page_size"] = pageSize;

            QJsonObject nextPayload;
            nextPayload["model"] = "qwen-voice-enrollment";
            nextPayload["input"] = nextInput;

            QUrl url(baseUrl() + "/services/audio/tts/customization");
            QNetworkRequest nextRequest{url};
            nextRequest.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
            nextRequest.setRawHeader("Authorization", "Bearer " + m_config->apiKey().toUtf8());

            emit logMessage("SEND", "HTTP", QString("POST (list voices page %1)").arg(nextPage));
            m_networkManager->post(nextRequest, QJsonDocument(nextPayload).toJson(QJsonDocument::Compact));
            reply->deleteLater();
            return;
        }

        emit logMessage("OK", "HTTP", tr("Listed %1 online voices").arg(m_pendingListAllVoices.size()));
        emit voiceListReceived(m_pendingListAllVoices);
        reply->deleteLater();
        return;
    }

    if (m_pendingRequestType == RequestType::Delete) {
        QString deletedId = m_pendingDeleteVoiceId;
        if (reply->error() != QNetworkReply::NoError) {
            QString errMsg = reply->errorString();
            QJsonDocument doc = QJsonDocument::fromJson(responseData);
            if (doc.isObject()) {
                QJsonObject obj = doc.object();
                if (obj.contains("message"))
                    errMsg = obj["message"].toString();
                if (obj.contains("code"))
                    errMsg += " [" + obj["code"].toString() + "]";
            }
            emit logMessage("ERROR", "HTTP", tr("Delete failed: ") + errMsg);
            emit voiceDeleted(deletedId, false, errMsg);
            reply->deleteLater();
            return;
        }

        emit logMessage("OK", "HTTP", tr("Deleted voice: %1").arg(deletedId));
        emit voiceDeleted(deletedId, true, "");
        reply->deleteLater();
        return;
    }

    if (m_pendingRequestType == RequestType::Preview) {
        if (reply->error() != QNetworkReply::NoError) {
            QString errMsg = reply->errorString();
            QJsonDocument doc = QJsonDocument::fromJson(responseData);
            if (doc.isObject()) {
                QJsonObject obj = doc.object();
                if (obj.contains("message"))
                    errMsg = obj["message"].toString();
                if (obj.contains("code"))
                    errMsg += " [" + obj["code"].toString() + "]";
            }
            emit logMessage("ERROR", "HTTP", tr("Preview failed: ") + errMsg);
            emit error(errMsg);
            reply->deleteLater();
            return;
        }

        QJsonDocument doc = QJsonDocument::fromJson(responseData);
        QJsonObject obj = doc.object();
        QJsonObject output = obj["output"].toObject();

        QString audioUrl;
        if (output.contains("audio")) {
            QJsonObject audio = output["audio"].toObject();
            audioUrl = audio["url"].toString();
        }

        if (audioUrl.isEmpty()) {
            emit logMessage("ERROR", "HTTP", tr("No audio URL in preview response"));
            emit error(tr("No audio URL in preview response"));
            reply->deleteLater();
            return;
        }

        emit logMessage("OK", "HTTP", tr("Preview audio URL: %1").arg(audioUrl));
        reply->deleteLater();
        emit previewReady(audioUrl);
        return;
    }

    // Create request
    CloneResult result;
    result.provider = "Qwen";
    result.model = m_pendingTargetModel;
    result.region = m_config->region() == Region::Beijing ? "Beijing" : "Singapore";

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

        emit logMessage("ERROR", "HTTP", tr("Request failed: ") + result.errorMessage);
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
    result.brief = tr("Created via %1 (%2)").arg(result.model, result.region);

    emit logMessage("RECV", "HTTP", QString("Response body:\n%1")
        .arg(QString::fromUtf8(doc.toJson(QJsonDocument::Indented))));
    emit logMessage("OK", "HTTP", tr("Voice ID: %1").arg(result.voiceId));

    if (output["fallback_mode"].toBool()) {
        emit logMessage("WARN", "HTTP",
            tr("Fallback mode: %1").arg(output["fallback_reason"].toString()));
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
