#include "src/core/CosyVoiceVoiceCloner.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

CosyVoiceVoiceCloner::CosyVoiceVoiceCloner(Config *config, QObject *parent)
    : VoiceCloner(parent)
    , m_config(config)
    , m_networkManager(new QNetworkAccessManager(this))
{
    connect(m_networkManager, &QNetworkAccessManager::finished,
            this, &CosyVoiceVoiceCloner::onReplyFinished);
}

bool CosyVoiceVoiceCloner::isBusy() const { return m_busy; }

QString CosyVoiceVoiceCloner::providerName() const { return "CosyVoice"; }

QStringList CosyVoiceVoiceCloner::availableModels() const
{
    return {
        "cosyvoice-v3.5-plus",
        "cosyvoice-v3.5-flash",
        "cosyvoice-v3-plus",
        "cosyvoice-v3-flash"
    };
}

QStringList CosyVoiceVoiceCloner::supportedLanguages() const
{
    return {"zh", "en", "fr", "de", "ja", "ko", "ru", "pt", "th", "id", "vi"};
}

void CosyVoiceVoiceCloner::createVoice(
    const QString &audioFilePath,
    const QString &targetModel,
    const QString &preferredName,
    const QString &language,
    const QString &text)
{
    Q_UNUSED(text);

    if (m_busy) {
        emit error(tr("Already processing a request"));
        return;
    }

    if (audioFilePath.isEmpty()) {
        emit error(tr("Audio URL is required for CosyVoice voice cloning"));
        return;
    }

    emit logMessage("INFO", "HTTP", tr("--- New CosyVoice Voice Cloning Request ---"));

    QJsonObject audio;
    audio["url"] = audioFilePath;

    QJsonObject input;
    input["action"] = "create_voice";
    input["target_model"] = targetModel;
    input["prefix"] = preferredName;
    input["audio"] = audio;

    if (!language.isEmpty()) {
        QJsonArray languageHints;
        languageHints.append(language);
        input["language_hints"] = languageHints;
    }

    QJsonObject payload;
    payload["model"] = "voice-enrollment";
    payload["input"] = input;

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
    emit logMessage("SEND", "HTTP", QString("  model: voice-enrollment"));
    emit logMessage("SEND", "HTTP", QString("  target_model: %1").arg(targetModel));
    emit logMessage("SEND", "HTTP", QString("  prefix: %1").arg(preferredName));
    emit logMessage("SEND", "HTTP", QString("  language_hints: [%1]").arg(language));
    emit logMessage("SEND", "HTTP", QString("  audio.url: %1").arg(audioFilePath));

    m_networkManager->post(request, QJsonDocument(payload).toJson(QJsonDocument::Compact));
}

void CosyVoiceVoiceCloner::listVoices()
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
    input["action"] = "list_voice";
    input["page_index"] = 0;
    input["page_size"] = 100;

    QJsonObject payload;
    payload["model"] = "voice-enrollment";
    payload["input"] = input;

    emit logMessage("SEND", "HTTP", QString("POST %1 (list voices)").arg(urlStr));

    m_networkManager->post(request, QJsonDocument(payload).toJson(QJsonDocument::Compact));
}

void CosyVoiceVoiceCloner::deleteVoice(const QString &voiceId)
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
    input["action"] = "delete_voice";
    input["voice_id"] = voiceId;

    QJsonObject payload;
    payload["model"] = "voice-enrollment";
    payload["input"] = input;

    emit logMessage("SEND", "HTTP", QString("POST %1 (delete voice: %2)").arg(urlStr, voiceId));

    m_networkManager->post(request, QJsonDocument(payload).toJson(QJsonDocument::Compact));
}

void CosyVoiceVoiceCloner::previewVoice(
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
        ? "cosyvoice-v3-flash"
        : model;

    emit logMessage("INFO", "HTTP", tr("--- CosyVoice Voice Preview ---"));
    emit logMessage("SEND", "HTTP", QString("voice: %1, model: %2, text: %3")
        .arg(voiceId, targetModel, previewText.left(50)));

    QString urlStr = baseUrl() + "/services/audio/tts/SpeechSynthesizer";
    QUrl url(urlStr);
    QNetworkRequest request{url};
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization", "Bearer " + m_config->apiKey().toUtf8());

    QJsonObject input;
    input["text"] = previewText;
    input["voice"] = voiceId;
    input["format"] = "wav";
    input["sample_rate"] = 24000;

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

void CosyVoiceVoiceCloner::onReplyFinished(QNetworkReply *reply)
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
            map["voice_id"] = v["voice_id"].toString();
            map["target_model"] = v["target_model"].toString();
            map["gmt_create"] = v["gmt_create"].toString();
            map["gmt_modified"] = v["gmt_modified"].toString();
            map["status"] = v["status"].toString();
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
            nextInput["action"] = "list_voice";
            nextInput["page_index"] = nextPage;
            nextInput["page_size"] = pageSize;

            QJsonObject nextPayload;
            nextPayload["model"] = "voice-enrollment";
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
    result.provider = "CosyVoice";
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
    result.voiceId = output["voice_id"].toString();
    result.brief = tr("Created via %1 (%2)").arg(result.model, result.region);

    emit logMessage("RECV", "HTTP", QString("Response body:\n%1")
        .arg(QString::fromUtf8(doc.toJson(QJsonDocument::Indented))));
    emit logMessage("OK", "HTTP", tr("Voice ID: %1").arg(result.voiceId));

    reply->deleteLater();
    emit voiceCreated(result);
}

QString CosyVoiceVoiceCloner::baseUrl() const
{
    return m_config->regionBaseUrl();
}
