#include "src/network/HttpClient.h"
#include <QJsonDocument>
#include <QNetworkRequest>

HttpClient::HttpClient(QObject *parent)
    : QObject(parent)
    , m_networkManager(new QNetworkAccessManager(this))
{
    QSslConfiguration sslConfig = QSslConfiguration::defaultConfiguration();
    sslConfig.setProtocol(QSsl::TlsV1_2OrLater);
    QSslConfiguration::setDefaultConfiguration(sslConfig);
}

QNetworkReply *HttpClient::post(
    const QString &url,
    const QJsonObject &payload,
    const QString &apiKey)
{
    QNetworkRequest request{QUrl(url)};
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization", QByteArray("Bearer ") + apiKey.toUtf8());

    QByteArray body = QJsonDocument(payload).toJson(QJsonDocument::Compact);
    return m_networkManager->post(request, body);
}
