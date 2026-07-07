#pragma once

#include <QWidget>

QT_BEGIN_NAMESPACE
class QLabel;
class QListWidget;
class QPushButton;
QT_END_NAMESPACE

namespace nxt {

class BackupPanel : public QWidget {
    Q_OBJECT
public:
    explicit BackupPanel(QWidget* parent = nullptr);

    void setBackups(const QStringList& backups);
    void setStatusMessage(const QString& message);

signals:
    void refreshRequested();
    void restoreRequested(const QString& backupPath);

private:
    QLabel* m_statusLabel = nullptr;
    QListWidget* m_listWidget = nullptr;
    QPushButton* m_refreshButton = nullptr;
    QPushButton* m_restoreButton = nullptr;
};

}  // namespace nxt
