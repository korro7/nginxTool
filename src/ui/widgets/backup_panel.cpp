#include "backup_panel.h"

#include <QFileInfo>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QListWidgetItem>
#include <QPushButton>
#include <QStyle>
#include <QVBoxLayout>

namespace nxt {

BackupPanel::BackupPanel(QWidget* parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("panelCard"));

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    auto* headerLayout = new QHBoxLayout();
    auto* titleLabel = new QLabel(tr("Saved backup versions"), this);
    titleLabel->setObjectName(QStringLiteral("sectionTitle"));
    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();
    m_refreshButton = new QPushButton(tr("Refresh"), this);
    m_restoreButton = new QPushButton(tr("Restore Selected"), this);
    m_refreshButton->setProperty("variant", QStringLiteral("secondary"));
    m_restoreButton->setProperty("variant", QStringLiteral("primary"));
    m_refreshButton->setIcon(style()->standardIcon(QStyle::SP_BrowserReload));
    m_restoreButton->setIcon(style()->standardIcon(QStyle::SP_DialogResetButton));
    headerLayout->addWidget(m_refreshButton);
    headerLayout->addWidget(m_restoreButton);
    layout->addLayout(headerLayout);

    m_statusLabel = new QLabel(tr("Backups created for the selected site will appear here."), this);
    m_statusLabel->setObjectName(QStringLiteral("panelStatusLabel"));
    m_statusLabel->setWordWrap(true);
    layout->addWidget(m_statusLabel);

    m_listWidget = new QListWidget(this);
    layout->addWidget(m_listWidget, 1);

    m_restoreButton->setEnabled(false);
    connect(m_refreshButton, &QPushButton::clicked, this, &BackupPanel::refreshRequested);
    connect(m_restoreButton, &QPushButton::clicked, this, [this]() {
        if (auto* item = m_listWidget->currentItem()) {
            emit restoreRequested(item->data(Qt::UserRole).toString());
        }
    });
    connect(m_listWidget, &QListWidget::currentRowChanged, this, [this](int row) {
        m_restoreButton->setEnabled(row >= 0);
    });
}

void BackupPanel::setBackups(const QStringList& backups)
{
    m_listWidget->clear();
    for (const QString& backup : backups) {
        auto* item = new QListWidgetItem(QFileInfo(backup).fileName(), m_listWidget);
        item->setData(Qt::UserRole, backup);
    }
    if (!backups.isEmpty()) {
        m_statusLabel->setText(tr("%1 backup version(s) available for restore.").arg(backups.size()));
        m_listWidget->setCurrentRow(0);
    } else {
        m_restoreButton->setEnabled(false);
    }
}

void BackupPanel::setStatusMessage(const QString& message)
{
    m_statusLabel->setText(message);
    m_listWidget->setToolTip(message);
}

}  // namespace nxt
