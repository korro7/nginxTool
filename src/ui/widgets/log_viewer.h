#pragma once

#include <QWidget>

QT_BEGIN_NAMESPACE
class QCheckBox;
class QLabel;
class QLineEdit;
class QPlainTextEdit;
class QPushButton;
class QTimer;
QT_END_NAMESPACE

namespace nxt {

class LogViewer : public QWidget {
    Q_OBJECT
public:
    explicit LogViewer(QWidget* parent = nullptr);
    static QString statusMessageForLogs(const QString& accessLog,
                                        const QString& errorLog,
                                        const QString& fallbackMessage = QString());
    static QString statusMessageForFilter(const QString& filter,
                                          const QString& filteredAccess,
                                          const QString& filteredError,
                                          const QString& baseStatusMessage);

    void setLogs(const QString& accessLog, const QString& errorLog);
    void setStatusMessage(const QString& message);

signals:
    void refreshRequested();

private:
    void applyFilters();

    QString m_accessLog;
    QString m_errorLog;
    QString m_baseStatusMessage;
    QString m_statusOverrideMessage;
    QLabel* m_statusLabel = nullptr;
    QPlainTextEdit* m_accessEdit = nullptr;
    QPlainTextEdit* m_errorEdit = nullptr;
    QPushButton* m_refreshButton = nullptr;
    QLineEdit* m_filterEdit = nullptr;
    QCheckBox* m_followCheck = nullptr;
    QTimer* m_followTimer = nullptr;
};

}  // namespace nxt
