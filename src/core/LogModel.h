#pragma once

#include <QAbstractListModel>
#include <QObject>
#include <QStringList>
#include <QDateTime>

struct LogEntry {
    QDateTime timestamp;
    QString level;
    QString category;
    QString message;
};

class LogModel : public QAbstractListModel {
    Q_OBJECT
    Q_PROPERTY(int count READ count NOTIFY countChanged)
    Q_PROPERTY(QString fullText READ fullText NOTIFY countChanged)

public:
    enum Roles {
        TimestampRole = Qt::UserRole + 1,
        LevelRole,
        CategoryRole,
        MessageRole
    };

    explicit LogModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    int count() const;
    QString fullText() const;

    Q_INVOKABLE void append(const QString &level, const QString &category, const QString &message);
    Q_INVOKABLE void clear();
    Q_INVOKABLE QString exportLog() const;

signals:
    void countChanged();

private:
    QList<LogEntry> m_entries;
};
