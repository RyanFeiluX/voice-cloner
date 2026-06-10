#include "src/core/VoiceRecord.h"

VoiceRecord::VoiceRecord(QObject *parent) : QObject(parent) {}

VoiceRecord::VoiceRecord(const CloneResult &result, QObject *parent)
    : QObject(parent)
    , m_voiceId(result.voiceId)
    , m_provider(result.provider)
    , m_model(result.model)
    , m_region(result.region)
    , m_brief(result.brief)
    , m_displayName(result.displayName)
    , m_gender(result.gender)
    , m_createdAt(QDateTime::currentDateTime().toString(Qt::ISODate))
    , m_previewAudioUrl(result.previewAudioUrl)
{}

QString VoiceRecord::voiceId() const { return m_voiceId; }
QString VoiceRecord::provider() const { return m_provider; }
QString VoiceRecord::model() const { return m_model; }
QString VoiceRecord::region() const { return m_region; }
QString VoiceRecord::brief() const { return m_brief; }
QString VoiceRecord::displayName() const { return m_displayName; }
QString VoiceRecord::gender() const { return m_gender; }
QString VoiceRecord::createdAt() const { return m_createdAt; }
QString VoiceRecord::previewAudioUrl() const { return m_previewAudioUrl; }

QJsonObject VoiceRecord::toJson() const
{
    return {
        {"voiceId", m_voiceId},
        {"provider", m_provider},
        {"model", m_model},
        {"region", m_region},
        {"brief", m_brief},
        {"displayName", m_displayName},
        {"gender", m_gender},
        {"createdAt", m_createdAt},
        {"previewAudioUrl", m_previewAudioUrl}
    };
}

VoiceRecord *VoiceRecord::fromJson(const QJsonObject &obj, QObject *parent)
{
    VoiceRecord *record = new VoiceRecord(parent);
    record->m_voiceId = obj["voiceId"].toString();
    record->m_provider = obj["provider"].toString();
    record->m_model = obj["model"].toString();
    record->m_region = obj["region"].toString();
    record->m_brief = obj["brief"].toString();
    record->m_displayName = obj["displayName"].toString();
    record->m_gender = obj["gender"].toString();
    record->m_createdAt = obj["createdAt"].toString();
    record->m_previewAudioUrl = obj["previewAudioUrl"].toString();
    return record;
}
