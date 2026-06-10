#pragma once

#include <QObject>
#include <QString>
#include <QSettings>
#include "Types.h"

class Config : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString apiKey READ apiKey WRITE setApiKey NOTIFY apiKeyChanged)
    Q_PROPERTY(QString cozeApiKey READ cozeApiKey WRITE setCozeApiKey NOTIFY cozeApiKeyChanged)
    Q_PROPERTY(Region region READ region WRITE setRegion NOTIFY regionChanged)
    Q_PROPERTY(QString language READ language WRITE setLanguage NOTIFY languageChanged)
    Q_PROPERTY(QString uiLanguage READ uiLanguage WRITE setUiLanguage NOTIFY uiLanguageChanged)

public:
    explicit Config(QObject *parent = nullptr);

    QString apiKey() const;
    void setApiKey(const QString &key);

    QString cozeApiKey() const;
    void setCozeApiKey(const QString &key);

    Region region() const;
    void setRegion(Region region);

    QString language() const;
    void setLanguage(const QString &lang);

    QString uiLanguage() const;
    void setUiLanguage(const QString &lang);

    QString regionBaseUrl() const;

signals:
    void apiKeyChanged();
    void cozeApiKeyChanged();
    void regionChanged();
    void languageChanged();
    void uiLanguageChanged();

private:
    void load();
    void save();

    QSettings *m_settings;
    QString m_apiKey;
    QString m_cozeApiKey;
    Region m_region = Region::Beijing;
    QString m_language = "zh";
    QString m_uiLanguage;
};
