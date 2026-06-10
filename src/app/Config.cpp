#include "src/app/Config.h"
#include <QStandardPaths>
#include <QDir>

Config::Config(QObject *parent)
    : QObject(parent)
{
    m_settings = new QSettings(
        QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/config.ini",
        QSettings::IniFormat,
        this
    );
    load();
}

QString Config::apiKey() const { return m_apiKey; }

void Config::setApiKey(const QString &key)
{
    if (m_apiKey != key) {
        m_apiKey = key;
        save();
        emit apiKeyChanged();
    }
}

QString Config::cozeApiKey() const { return m_cozeApiKey; }

void Config::setCozeApiKey(const QString &key)
{
    if (m_cozeApiKey != key) {
        m_cozeApiKey = key;
        save();
        emit cozeApiKeyChanged();
    }
}

Region Config::region() const { return m_region; }

void Config::setRegion(Region region)
{
    if (m_region != region) {
        m_region = region;
        save();
        emit regionChanged();
    }
}

QString Config::language() const { return m_language; }

void Config::setLanguage(const QString &lang)
{
    if (m_language != lang) {
        m_language = lang;
        save();
        emit languageChanged();
    }
}

QString Config::uiLanguage() const { return m_uiLanguage; }

void Config::setUiLanguage(const QString &lang)
{
    if (m_uiLanguage != lang) {
        m_uiLanguage = lang;
        save();
        emit uiLanguageChanged();
    }
}

QString Config::regionBaseUrl() const
{
    switch (m_region) {
    case Region::Beijing:
        return QStringLiteral("https://dashscope.aliyuncs.com/api/v1");
    case Region::Singapore:
        return QStringLiteral("https://dashscope-intl.aliyuncs.com/api/v1");
    }
    return QStringLiteral("https://dashscope.aliyuncs.com/api/v1");
}

void Config::load()
{
    m_apiKey = m_settings->value("api/key").toString();
    m_cozeApiKey = m_settings->value("coze/key").toString();
    m_region = static_cast<Region>(m_settings->value("api/region", 0).toInt());
    m_language = m_settings->value("api/language", "zh").toString();
    m_uiLanguage = m_settings->value("ui/language", "").toString();
}

void Config::save()
{
    m_settings->setValue("api/key", m_apiKey);
    m_settings->setValue("coze/key", m_cozeApiKey);
    m_settings->setValue("api/region", static_cast<int>(m_region));
    m_settings->setValue("api/language", m_language);
    m_settings->setValue("ui/language", m_uiLanguage);
    m_settings->sync();
}
