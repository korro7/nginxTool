#include "log_viewer.h"

#include <QCheckBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QStyle>
#include <QTabWidget>
#include <QTimer>
#include <QVBoxLayout>

namespace nxt {

LogViewer::LogViewer(QWidget* parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("panelCard"));

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    auto* headerLayout = new QHBoxLayout();
    auto* titleLabel = new QLabel(tr("Access and error log tail"), this);
    titleLabel->setObjectName(QStringLiteral("sectionTitle"));
    m_filterEdit = new QLineEdit(this);
    m_filterEdit->setPlaceholderText(tr("Filter keyword"));
    m_followCheck = new QCheckBox(tr("Auto refresh"), this);
    m_refreshButton = new QPushButton(tr("Refresh Logs"), this);
    m_refreshButton->setProperty("variant", QStringLiteral("secondary"));
    m_refreshButton->setIcon(style()->standardIcon(QStyle::SP_BrowserReload));
    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();
    headerLayout->addWidget(m_filterEdit);
    headerLayout->addWidget(m_followCheck);
    headerLayout->addWidget(m_refreshButton);
    layout->addLayout(headerLayout);

    m_statusLabel = new QLabel(tr("Logs for the active connection will appear here."), this);
    m_statusLabel->setObjectName(QStringLiteral("panelStatusLabel"));
    m_statusLabel->setWordWrap(true);
    layout->addWidget(m_statusLabel);

    auto* tabWidget = new QTabWidget(this);
    auto* accessPage = new QWidget(this);
    auto* accessLayout = new QVBoxLayout(accessPage);
    accessLayout->setContentsMargins(0, 0, 0, 0);
    m_accessEdit = new QPlainTextEdit(accessPage);
    m_accessEdit->setReadOnly(true);
    accessLayout->addWidget(m_accessEdit);
    tabWidget->addTab(accessPage, tr("Access Log"));

    auto* errorPage = new QWidget(this);
    auto* errorLayout = new QVBoxLayout(errorPage);
    errorLayout->setContentsMargins(0, 0, 0, 0);
    m_errorEdit = new QPlainTextEdit(errorPage);
    m_errorEdit->setReadOnly(true);
    errorLayout->addWidget(m_errorEdit);
    tabWidget->addTab(errorPage, tr("Error Log"));

    layout->addWidget(tabWidget, 1);

    m_followTimer = new QTimer(this);
    m_followTimer->setInterval(2000);
    connect(m_refreshButton, &QPushButton::clicked, this, &LogViewer::refreshRequested);
    connect(m_filterEdit, &QLineEdit::textChanged, this, [this]() { applyFilters(); });
    connect(m_followCheck, &QCheckBox::toggled, this, [this](bool enabled) {
        if (enabled) {
            m_followTimer->start();
            emit refreshRequested();
        } else {
            m_followTimer->stop();
        }
    });
    connect(m_followTimer, &QTimer::timeout, this, &LogViewer::refreshRequested);
}

QString LogViewer::statusMessageForLogs(const QString& accessLog,
                                        const QString& errorLog,
                                        const QString& fallbackMessage)
{
    if (!accessLog.isEmpty() && !errorLog.isEmpty()) {
        return tr("Showing both access and error logs for the active connection.");
    }
    if (!accessLog.isEmpty() || !errorLog.isEmpty()) {
        return tr("Showing available log output for the active connection.");
    }
    return fallbackMessage.isEmpty()
        ? tr("Logs for the active connection will appear here.")
        : fallbackMessage;
}

QString LogViewer::statusMessageForFilter(const QString& filter,
                                          const QString& filteredAccess,
                                          const QString& filteredError,
                                          const QString& baseStatusMessage)
{
    if (filter.trimmed().isEmpty()) {
        return baseStatusMessage;
    }
    if (filteredAccess.isEmpty() && filteredError.isEmpty()) {
        return tr("No log lines matched the filter keyword \"%1\".").arg(filter);
    }
    return tr("Filtered log output by keyword \"%1\".").arg(filter);
}

void LogViewer::setLogs(const QString& accessLog, const QString& errorLog)
{
    m_accessLog = accessLog;
    m_errorLog = errorLog;
    m_baseStatusMessage = statusMessageForLogs(accessLog, errorLog, m_statusOverrideMessage);

    if (m_statusLabel) {
        m_statusLabel->setText(m_baseStatusMessage);
    }
    applyFilters();
}

void LogViewer::setStatusMessage(const QString& message)
{
    m_statusOverrideMessage = message;
    if (!message.isEmpty()) {
        m_baseStatusMessage = message;
    }
    if (m_statusLabel) {
        m_statusLabel->setText(message);
    }
    m_errorEdit->setPlaceholderText(message);
    m_accessEdit->setPlaceholderText(message);
}

void LogViewer::applyFilters()
{
    const QString filter = m_filterEdit ? m_filterEdit->text().trimmed() : QString();
    if (filter.isEmpty()) {
        m_accessEdit->setPlainText(m_accessLog);
        m_errorEdit->setPlainText(m_errorLog);
        if (m_statusLabel && !m_baseStatusMessage.isEmpty()) {
            m_statusLabel->setText(m_baseStatusMessage);
        }
        return;
    }

    const auto filterLines = [&filter](const QString& text) {
        QStringList filtered;
        const QStringList lines = text.split('\n');
        for (const QString& line : lines) {
            if (line.contains(filter, Qt::CaseInsensitive)) {
                filtered.append(line);
            }
        }
        return filtered.join('\n');
    };

    const QString filteredAccess = filterLines(m_accessLog);
    const QString filteredError = filterLines(m_errorLog);
    m_accessEdit->setPlainText(filteredAccess);
    m_errorEdit->setPlainText(filteredError);
    if (m_statusLabel) {
        m_statusLabel->setText(statusMessageForFilter(filter, filteredAccess, filteredError, m_baseStatusMessage));
    }
}

}  // namespace nxt
