#include "src/core/CozeVoiceCloner.h"
#include "src/core/AudioEncoder.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFileInfo>
#include <QHttpMultiPart>
#include <QHttpPart>
#include <QFile>

CozeVoiceCloner::CozeVoiceCloner(Config *config, QObject *parent)
    : VoiceCloner(parent)
    , m_config(config)
    , m_networkManager(new QNetworkAccessManager(this))
{
    connect(m_networkManager, &QNetworkAccessManager::finished,
            this, &CozeVoiceCloner::onReplyFinished);
}

bool CozeVoiceCloner::isBusy() const { return m_busy; }

QString CozeVoiceCloner::providerName() const { return "Coze"; }

QStringList CozeVoiceCloner::availableModels() const
{
    return {};
}

QStringList CozeVoiceCloner::supportedLanguages() const
{
    return {"zh", "en", "ja", "es", "id", "pt"};
}

void CozeVoiceCloner::createVoice(
    const QString &audioFilePath,
    const QString &targetModel,
    const QString &preferredName,
    const QString &language,
    const QString &text)
{
    Q_UNUSED(targetModel);

    if (m_busy) {
        emit error(tr("Already processing a request"));
        return;
    }

    emit logMessage("INFO", "HTTP", tr("--- New Coze Voice Cloning Request ---"));

    AudioEncoder encoder;
    QString validationError;
    if (!encoder.validateAudioFile(audioFilePath, validationError)) {
        emit logMessage("ERROR", "HTTP", "Validation failed: " + validationError);
        emit error(validationError);
        return;
    }

    QString apiKey = m_config->cozeApiKey();
    if (apiKey.isEmpty()) {
        emit logMessage("ERROR", "HTTP", "Coze API key not configured");
        emit error(tr("Coze API key not configured. Go to Settings to add it."));
        return;
    }

    QFileInfo fileInfo(audioFilePath);
    QString audioFormat = encoder.cozeAudioFormat(audioFilePath);
    QString mimeType = encoder.detectMimeType(audioFilePath);

    emit logMessage("INFO", "HTTP", tr("Audio file: %1 (%2, format=%3)")
        .arg(fileInfo.fileName())
        .arg(mimeType)
        .arg(audioFormat));

    QFile *file = new QFile(audioFilePath, this);
    if (!file->open(QIODevice::ReadOnly)) {
        emit logMessage("ERROR", "HTTP", "Failed to open audio file");
        emit error(tr("Failed to open audio file"));
        delete file;
        return;
    }

    QHttpMultiPart *multiPart = new QHttpMultiPart(QHttpMultiPart::FormDataType, this);

    QHttpPart voiceNamePart;
    voiceNamePart.setHeader(QNetworkRequest::ContentDispositionHeader,
        QVariant("form-data; name=\"voice_name\""));
    voiceNamePart.setBody(preferredName.toUtf8());

    QHttpPart filePart;
    filePart.setHeader(QNetworkRequest::ContentDispositionHeader,
        QVariant("form-data; name=\"file\"; filename=\"" + fileInfo.fileName() + "\""));
    filePart.setHeader(QNetworkRequest::ContentTypeHeader, QVariant(mimeType));
    filePart.setBodyDevice(file);

    QHttpPart formatPart;
    formatPart.setHeader(QNetworkRequest::ContentDispositionHeader,
        QVariant("form-data; name=\"audio_format\""));
    formatPart.setBody(audioFormat.toUtf8());

    QHttpPart languagePart;
    languagePart.setHeader(QNetworkRequest::ContentDispositionHeader,
        QVariant("form-data; name=\"language\""));
    languagePart.setBody(language.toUtf8());

    multiPart->append(voiceNamePart);
    multiPart->append(filePart);
    multiPart->append(formatPart);
    multiPart->append(languagePart);

    if (!text.isEmpty()) {
        QHttpPart textPart;
        textPart.setHeader(QNetworkRequest::ContentDispositionHeader,
            QVariant("form-data; name=\"text\""));
        textPart.setBody(text.toUtf8());
        multiPart->append(textPart);
    }

    QString urlStr = QString(kBaseUrl) + "/v1/audio/voices/clone";
    QUrl url(urlStr);
    QNetworkRequest request{url};
    request.setRawHeader("Authorization", "Bearer " + apiKey.toUtf8());

    m_busy = true;
    m_pendingMultiPart = multiPart;
    m_pendingFile = file;
    m_pendingRequestType = RequestType::Create;
    emit busyChanged();

    emit logMessage("SEND", "HTTP", QString("POST %1").arg(urlStr));
    emit logMessage("SEND", "HTTP", QString("  voice_name: %1").arg(preferredName));
    emit logMessage("SEND", "HTTP", QString("  audio_format: %1").arg(audioFormat));
    emit logMessage("SEND", "HTTP", QString("  language: %1").arg(language));
    if (!text.isEmpty())
        emit logMessage("SEND", "HTTP", QString("  text: %1").arg(text.left(50) + "..."));

    m_networkManager->post(request, m_pendingMultiPart);
}

void CozeVoiceCloner::listVoices()
{
    if (m_busy) {
        emit error(tr("Already processing a request"));
        return;
    }

    emit logMessage("INFO", "HTTP", tr("Coze does not support listing voices via API"));
    emit voiceListReceived({});
}

void CozeVoiceCloner::deleteVoice(const QString &voiceId)
{
    Q_UNUSED(voiceId);

    if (m_busy) {
        emit error(tr("Already processing a request"));
        return;
    }

    emit logMessage("INFO", "HTTP", tr("Coze does not support deleting voices via API"));
    emit voiceDeleted(voiceId, false, tr("Coze API does not support voice deletion"));
}

void CozeVoiceCloner::onReplyFinished(QNetworkReply *reply)
{
    m_busy = false;
    emit busyChanged();

    if (m_pendingMultiPart) {
        delete m_pendingMultiPart;
        m_pendingMultiPart = nullptr;
    }
    if (m_pendingFile) {
        delete m_pendingFile;
        m_pendingFile = nullptr;
    }

    int httpStatus = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    QByteArray responseData = reply->readAll();

    emit logMessage("RECV", "HTTP", QString("HTTP %1 (%2 bytes)")
        .arg(httpStatus).arg(responseData.size()));

    if (m_pendingRequestType == RequestType::Preview) {
        if (reply->error() != QNetworkReply::NoError) {
            QString errMsg = reply->errorString();
            QJsonDocument doc = QJsonDocument::fromJson(responseData);
            if (doc.isObject()) {
                QJsonObject obj = doc.object();
                if (obj.contains("msg"))
                    errMsg = obj["msg"].toString();
                if (obj.contains("code"))
                    errMsg += " [code=" + QString::number(obj["code"].toInt()) + "]";
            }
            emit logMessage("ERROR", "HTTP", tr("Preview failed: ") + errMsg);
            emit error(errMsg);
            reply->deleteLater();
            return;
        }

        QJsonDocument doc = QJsonDocument::fromJson(responseData);
        QJsonObject obj = doc.object();
        int code = obj["code"].toInt();

        if (code != 0) {
            QString errMsg = obj["msg"].toString();
            if (errMsg.isEmpty())
                errMsg = "Coze API error (code=" + QString::number(code) + ")";
            emit logMessage("ERROR", "HTTP", tr("Preview failed: ") + errMsg);
            emit error(errMsg);
            reply->deleteLater();
            return;
        }

        QJsonObject data = obj["data"].toObject();
        QString audioUrl = data["audio_url"].toString();
        if (audioUrl.isEmpty())
            audioUrl = data["url"].toString();

        emit logMessage("OK", "HTTP", tr("Preview audio URL: %1").arg(audioUrl));
        reply->deleteLater();
        emit previewReady(audioUrl);
        return;
    }

    // Create request
    CloneResult result;
    result.provider = "Coze";

    if (reply->error() != QNetworkReply::NoError) {
        result.success = false;
        result.errorMessage = reply->errorString();

        QJsonDocument doc = QJsonDocument::fromJson(responseData);
        if (doc.isObject()) {
            QJsonObject obj = doc.object();
            if (obj.contains("msg"))
                result.errorMessage = obj["msg"].toString();
            if (obj.contains("code"))
                result.errorMessage += " [code=" + QString::number(obj["code"].toInt()) + "]";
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
    int code = obj["code"].toInt();

    if (code != 0) {
        result.success = false;
        result.errorMessage = obj["msg"].toString();
        if (result.errorMessage.isEmpty())
            result.errorMessage = "Coze API error (code=" + QString::number(code) + ")";

        emit logMessage("ERROR", "HTTP", "Request failed: " + result.errorMessage);
        emit logMessage("RECV", "HTTP", QString("Response body:\n%1")
            .arg(QString::fromUtf8(doc.toJson(QJsonDocument::Indented))));

        reply->deleteLater();
        emit voiceCreated(result);
        return;
    }

    QJsonObject data = obj["data"].toObject();
    result.success = true;
    result.voiceId = QString::number(data["voice_id"].toVariant().toLongLong());
    result.brief = tr("Created via Coze");

    QString previewUrl = data["audio_url"].toString();
    if (previewUrl.isEmpty())
        previewUrl = data["url"].toString();
    result.previewAudioUrl = previewUrl;

    emit logMessage("RECV", "HTTP", QString("Response body:\n%1")
        .arg(QString::fromUtf8(doc.toJson(QJsonDocument::Indented))));
    emit logMessage("OK", "HTTP", tr("Voice ID: %1").arg(result.voiceId));
    if (!result.previewAudioUrl.isEmpty())
        emit logMessage("OK", "HTTP", tr("Preview audio: %1").arg(result.previewAudioUrl));

    reply->deleteLater();
    emit voiceCreated(result);
}

void CozeVoiceCloner::previewVoice(
    const QString &voiceId,
    const QString &text,
    const QString &model)
{
    Q_UNUSED(model);

    if (m_busy) {
        emit error(tr("Already processing a request"));
        return;
    }

    QString apiKey = m_config->cozeApiKey();
    if (apiKey.isEmpty()) {
        emit error(tr("Coze API key not configured"));
        return;
    }

    QString previewText = text.isEmpty()
        ? tr("Hello, this is your cloned voice preview.")
        : text;

    emit logMessage("INFO", "HTTP", tr("--- Coze Voice Preview ---"));
    emit logMessage("SEND", "HTTP", QString("voice_id: %1, text: %2").arg(voiceId, previewText.left(50)));

    QJsonObject payload;
    payload["voice_id"] = voiceId;
    payload["text"] = previewText;
    payload["response_format"] = "mp3";

    QString urlStr = QString(kBaseUrl) + "/v1/audio/speech";
    QUrl url(urlStr);
    QNetworkRequest request{url};
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization", "Bearer " + apiKey.toUtf8());

    m_busy = true;
    m_pendingRequestType = RequestType::Preview;
    emit busyChanged();

    m_networkManager->post(request, QJsonDocument(payload).toJson(QJsonDocument::Compact));
}
