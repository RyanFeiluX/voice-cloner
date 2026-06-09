#pragma once

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonObject>
#include <QSslConfiguration>

class HttpClient : public QObject {
    Q_OBJECT

public:
    explicit HttpClient(QObject *parent = nullptr);

    QNetworkReply *post(
        const QString &url,
        const QJsonObject &payload,
        const QString &apiKey
    );

private:
    QNetworkAccessManager *m_networkManager;
};
