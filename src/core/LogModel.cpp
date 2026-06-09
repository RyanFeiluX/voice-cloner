#include "src/core/LogModel.h"

LogModel::LogModel(QObject *parent)
    : QAbstractListModel(parent)
{}

int LogModel::rowCount(const QModelIndex &) const {
    return m_entries.size();
}

QVariant LogModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || index.row() >= m_entries.size())
        return {};

    const auto &entry = m_entries.at(index.row());
    switch (role) {
    case TimestampRole: return entry.timestamp.toString("HH:mm:ss.zzz");
    case LevelRole:     return entry.level;
    case CategoryRole:  return entry.category;
    case MessageRole:   return entry.message;
    }
    return {};
}

QHash<int, QByteArray> LogModel::roleNames() const {
    return {
        {TimestampRole, "timestamp"},
        {LevelRole,     "level"},
        {CategoryRole,  "category"},
        {MessageRole,   "message"}
    };
}

int LogModel::count() const { return m_entries.size(); }

void LogModel::append(const QString &level, const QString &category, const QString &message) {
    beginInsertRows(QModelIndex(), m_entries.size(), m_entries.size());
    m_entries.append({QDateTime::currentDateTime(), level, category, message});
    endInsertRows();
    emit countChanged();
}

void LogModel::clear() {
    beginResetModel();
    m_entries.clear();
    endResetModel();
    emit countChanged();
}

QString LogModel::exportLog() const {
    QString result;
    for (const auto &e : m_entries) {
        result += QString("[%1][%2][%3] %4\n")
            .arg(e.timestamp.toString("HH:mm:ss.zzz"))
            .arg(e.level)
            .arg(e.category)
            .arg(e.message);
    }
    return result;
}
