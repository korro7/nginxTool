#include "../../common/nginx_utils.h"
#include "../../core/model/server_block.h"

#include "site_form_widget.h"

#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QStyle>
#include <QTabWidget>
#include <QStyle>
#include <QVBoxLayout>

namespace nxt {

SiteFormWidget::SiteFormWidget(QWidget* parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("contentPanel"));

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(16);

    m_titleLabel = new QLabel(tr("Site Editor"), this);
    m_titleLabel->setObjectName(QStringLiteral("pageTitle"));
    layout->addWidget(m_titleLabel);

    m_feedbackLabel = new QLabel(tr("Select a site to start editing."), this);
    m_feedbackLabel->setObjectName(QStringLiteral("runtimeFeedbackLabel"));
    m_feedbackLabel->setProperty("severity", QStringLiteral("info"));
    m_feedbackLabel->setWordWrap(true);
    layout->addWidget(m_feedbackLabel);

    m_tabWidget = new QTabWidget(this);
    m_tabWidget->addTab(createOverviewTab(), tr("Basic"));
    m_tabWidget->addTab(createLocationsTab(), tr("Locations"));
    m_tabWidget->addTab(createSslTab(), tr("SSL"));
    m_tabWidget->addTab(createLogsTab(), tr("Logs"));
    m_tabWidget->addTab(createMonitorTab(), tr("Monitor"));
    m_tabWidget->addTab(createBackupsTab(), tr("Backups"));

    layout->addWidget(m_tabWidget, 1);

    auto* footerLayout = new QHBoxLayout();
    footerLayout->addStretch();
    m_startButton = new QPushButton(tr("Start"), this);
    m_stopButton = new QPushButton(tr("Stop"), this);
    m_restartButton = new QPushButton(tr("Restart"), this);
    m_testButton = new QPushButton(tr("Test Config"), this);
    m_saveButton = new QPushButton(tr("Save"), this);
    m_reloadButton = new QPushButton(tr("Reload"), this);
    m_startButton->setProperty("variant", QStringLiteral("secondary"));
    m_stopButton->setProperty("variant", QStringLiteral("danger"));
    m_restartButton->setProperty("variant", QStringLiteral("secondary"));
    m_testButton->setProperty("variant", QStringLiteral("secondary"));
    m_saveButton->setProperty("variant", QStringLiteral("primary"));
    m_reloadButton->setProperty("variant", QStringLiteral("primary"));
    m_startButton->setIcon(style()->standardIcon(QStyle::SP_MediaPlay));
    m_stopButton->setIcon(style()->standardIcon(QStyle::SP_MediaStop));
    m_restartButton->setIcon(style()->standardIcon(QStyle::SP_BrowserReload));
    m_testButton->setIcon(style()->standardIcon(QStyle::SP_DialogApplyButton));
    m_saveButton->setIcon(style()->standardIcon(QStyle::SP_DialogSaveButton));
    m_reloadButton->setIcon(style()->standardIcon(QStyle::SP_ArrowUp));
    footerLayout->addWidget(m_startButton);
    footerLayout->addWidget(m_stopButton);
    footerLayout->addWidget(m_restartButton);
    footerLayout->addWidget(m_testButton);
    footerLayout->addWidget(m_saveButton);
    footerLayout->addWidget(m_reloadButton);
    layout->addLayout(footerLayout);

    connect(m_startButton, &QPushButton::clicked, this, &SiteFormWidget::startRequested);
    connect(m_stopButton, &QPushButton::clicked, this, &SiteFormWidget::stopRequested);
    connect(m_restartButton, &QPushButton::clicked, this, &SiteFormWidget::restartRequested);
    connect(m_testButton, &QPushButton::clicked, this, &SiteFormWidget::testRequested);
    connect(m_saveButton, &QPushButton::clicked, this, &SiteFormWidget::saveRequested);
    connect(m_reloadButton, &QPushButton::clicked, this, &SiteFormWidget::reloadRequested);
    connectEditors();
}

QWidget* SiteFormWidget::createOverviewTab()
{
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(16);

    auto* card = new QGroupBox(tr("Server Basics"), page);
    auto* formLayout = new QFormLayout(card);
    formLayout->setLabelAlignment(Qt::AlignLeft);
    m_siteNameEdit = new QLineEdit(card);
    formLayout->addRow(tr("Site name"), m_siteNameEdit);

    m_serverNamesEdit = new QLineEdit(card);
    m_serverNamesEdit->setPlaceholderText(tr("example.com, www.example.com"));
    formLayout->addRow(tr("Server names"), m_serverNamesEdit);

    m_portSpin = new QSpinBox(card);
    m_portSpin->setRange(1, 65535);
    m_portSpin->setValue(80);
    formLayout->addRow(tr("Listen port"), m_portSpin);

    m_directivesEdit = new QPlainTextEdit(card);
    m_directivesEdit->setPlaceholderText(tr("One nginx directive per line"));
    formLayout->addRow(tr("Advanced directives"), m_directivesEdit);

    layout->addWidget(card);
    layout->addStretch();
    return page;
}

QWidget* SiteFormWidget::createLocationsTab()
{
    auto* page = new QWidget(this);
    auto* layout = new QHBoxLayout(page);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(16);

    auto* leftColumn = new QVBoxLayout();
    auto* buttonRow = new QHBoxLayout();
    m_addLocationButton = new QPushButton(tr("Add Location"), page);
    m_removeLocationButton = new QPushButton(tr("Remove"), page);
    m_addLocationButton->setProperty("variant", QStringLiteral("secondary"));
    m_removeLocationButton->setProperty("variant", QStringLiteral("danger"));
    m_addLocationButton->setIcon(style()->standardIcon(QStyle::SP_FileDialogNewFolder));
    m_removeLocationButton->setIcon(style()->standardIcon(QStyle::SP_TrashIcon));
    buttonRow->addWidget(m_addLocationButton);
    buttonRow->addWidget(m_removeLocationButton);
    buttonRow->addStretch();

    m_locationList = new QListWidget(page);
    leftColumn->addLayout(buttonRow);
    leftColumn->addWidget(m_locationList, 1);

    layout->addLayout(leftColumn, 1);

    m_locationForm = new LocationForm(page);
    layout->addWidget(m_locationForm, 2);

    connect(m_addLocationButton, &QPushButton::clicked, this, &SiteFormWidget::addLocation);
    connect(m_removeLocationButton, &QPushButton::clicked, this, &SiteFormWidget::removeLocation);
    connect(m_locationList, &QListWidget::currentRowChanged, this, &SiteFormWidget::selectLocation);
    connect(m_locationForm, &LocationForm::locationChanged, this, [this]() {
        updateLocationAtCurrentIndex();
        notifyEdited();
    });

    return page;
}

QWidget* SiteFormWidget::createLogsTab()
{
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    m_logViewer = new LogViewer(page);
    layout->addWidget(m_logViewer);

    connect(m_logViewer, &LogViewer::refreshRequested, this, &SiteFormWidget::logsRefreshRequested);
    return page;
}

QWidget* SiteFormWidget::createSslTab()
{
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    m_sslForm = new SslForm(page);
    layout->addWidget(m_sslForm);
    connect(m_sslForm, &SslForm::sslEdited, this, &SiteFormWidget::notifyEdited);
    return page;
}

QWidget* SiteFormWidget::createMonitorTab()
{
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    auto* headerLayout = new QHBoxLayout();
    auto* titleLabel = new QLabel(tr("Recent stub_status history"), page);
    titleLabel->setObjectName(QStringLiteral("sectionTitle"));
    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();
    auto* refreshButton = new QPushButton(tr("Refresh Monitor"), page);
    refreshButton->setProperty("variant", QStringLiteral("secondary"));
    refreshButton->setIcon(style()->standardIcon(QStyle::SP_BrowserReload));
    headerLayout->addWidget(refreshButton);
    layout->addLayout(headerLayout);

    m_monitorChart = new MonitorChart(page);
    layout->addWidget(m_monitorChart, 1);

    connect(refreshButton, &QPushButton::clicked, this, &SiteFormWidget::monitorRefreshRequested);
    return page;
}

QWidget* SiteFormWidget::createBackupsTab()
{
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    m_backupPanel = new BackupPanel(page);
    layout->addWidget(m_backupPanel, 1);

    connect(m_backupPanel, &BackupPanel::refreshRequested, this, &SiteFormWidget::backupsRefreshRequested);
    connect(m_backupPanel, &BackupPanel::restoreRequested, this, &SiteFormWidget::backupRestoreRequested);
    return page;
}

QWidget* SiteFormWidget::createPlaceholderTab(const QString& title, const QString& description)
{
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    auto* heading = new QLabel(title, page);
    heading->setObjectName(QStringLiteral("sectionTitle"));
    auto* body = new QLabel(description, page);
    body->setWordWrap(true);

    layout->addWidget(heading);
    layout->addWidget(body);
    layout->addStretch();
    return page;
}

void SiteFormWidget::setServerBlock(const ServerBlock& block)
{
    m_isUpdating = true;

    m_titleLabel->setText(block.name.isEmpty() ? tr("New Site") : block.name);
    m_siteNameEdit->setText(block.name);
    m_serverNamesEdit->setText(block.serverNames.join(QStringLiteral(", ")));
    m_portSpin->setValue(block.listenPort);
    m_directivesEdit->setPlainText(block.customDirectives.join(QStringLiteral("\n")));
    if (m_sslForm) {
        m_sslForm->setSslConfig(block.sslEnabled, block.ssl);
    }
    m_locations = block.locations;
    m_currentLocationIndex = -1;
    refreshLocationList(m_locations.isEmpty() ? -1 : 0);
    setRuntimeFeedback(tr("Editing site configuration."), false);

    m_isUpdating = false;
}

ServerBlock SiteFormWidget::serverBlock() const
{
    ServerBlock block;
    block.name = m_siteNameEdit->text().trimmed();
    block.serverNames = NginxUtils::splitServerNames(m_serverNamesEdit->text());
    block.listenPort = m_portSpin->value();
    if (m_sslForm) {
        m_sslForm->applyTo(block);
    }
    block.customDirectives = m_directivesEdit->toPlainText().split('\n', QString::SkipEmptyParts);
    block.locations = m_locations;

    return block;
}

void SiteFormWidget::setRuntimeFeedback(const QString& message, bool isError)
{
    m_feedbackLabel->setText(message);
    m_feedbackLabel->setProperty("severity", isError ? QStringLiteral("error") : QStringLiteral("info"));
    m_feedbackLabel->style()->unpolish(m_feedbackLabel);
    m_feedbackLabel->style()->polish(m_feedbackLabel);
    m_feedbackLabel->update();
}

void SiteFormWidget::setLogs(const QString& accessLog, const QString& errorLog, const QString& statusMessage)
{
    if (m_logViewer) {
        m_logViewer->setStatusMessage(statusMessage);
        m_logViewer->setLogs(accessLog, errorLog);
    }
}

void SiteFormWidget::setMonitorRecords(const QVector<MonitorRecord>& records, const QString& statusMessage)
{
    if (m_monitorChart) {
        m_monitorChart->setRecords(records);
        if (!statusMessage.isEmpty()) {
            m_monitorChart->setEmptyMessage(statusMessage);
        }
    }
}

void SiteFormWidget::setBackupEntries(const QStringList& backups, const QString& statusMessage)
{
    if (m_backupPanel) {
        m_backupPanel->setBackups(backups);
        if (!statusMessage.isEmpty()) {
            m_backupPanel->setStatusMessage(statusMessage);
        }
    }
}

void SiteFormWidget::connectEditors()
{
    connect(m_siteNameEdit, &QLineEdit::textChanged, this, &SiteFormWidget::notifyEdited);
    connect(m_serverNamesEdit, &QLineEdit::textChanged, this, &SiteFormWidget::notifyEdited);
    connect(m_portSpin, qOverload<int>(&QSpinBox::valueChanged), this, &SiteFormWidget::notifyEdited);
    connect(m_directivesEdit, &QPlainTextEdit::textChanged, this, &SiteFormWidget::notifyEdited);
}

void SiteFormWidget::notifyEdited()
{
    if (m_isUpdating) {
        return;
    }

    emit serverBlockEdited();
}

void SiteFormWidget::refreshLocationList(int selectedIndex)
{
    if (!m_locationList || !m_locationForm) {
        return;
    }

    const QSignalBlocker blocker(m_locationList);
    m_locationList->clear();
    for (const LocationBlock& location : m_locations) {
        m_locationList->addItem(locationDisplayName(location));
    }

    if (m_locations.isEmpty()) {
        m_currentLocationIndex = -1;
        m_locationForm->clear();
        return;
    }

    const int index = (selectedIndex >= 0 && selectedIndex < m_locations.size()) ? selectedIndex : 0;
    m_locationList->setCurrentRow(index);
    m_currentLocationIndex = index;
    m_locationForm->setLocation(m_locations.at(index));
}

void SiteFormWidget::updateLocationAtCurrentIndex()
{
    if (m_currentLocationIndex < 0 || m_currentLocationIndex >= m_locations.size()) {
        return;
    }

    m_locations[m_currentLocationIndex] = m_locationForm->location();
    if (auto* item = m_locationList->item(m_currentLocationIndex)) {
        item->setText(locationDisplayName(m_locations[m_currentLocationIndex]));
    }
}

void SiteFormWidget::selectLocation(int index)
{
    if (index < 0 || index >= m_locations.size()) {
        m_currentLocationIndex = -1;
        m_locationForm->clear();
        return;
    }

    m_currentLocationIndex = index;
    m_locationForm->setLocation(m_locations.at(index));
}

void SiteFormWidget::addLocation()
{
    LocationBlock location;
    location.path = m_locations.isEmpty() ? QStringLiteral("/") : QStringLiteral("/new/");
    location.type = LocationBlock::Type::ReverseProxy;
    location.proxyPass = QStringLiteral("http://127.0.0.1:8080");
    m_locations.append(location);
    refreshLocationList(m_locations.size() - 1);
    notifyEdited();
}

void SiteFormWidget::removeLocation()
{
    if (m_currentLocationIndex < 0 || m_currentLocationIndex >= m_locations.size()) {
        return;
    }

    m_locations.removeAt(m_currentLocationIndex);
    refreshLocationList(qMin(m_currentLocationIndex, m_locations.size() - 1));
    notifyEdited();
}

QString SiteFormWidget::locationDisplayName(const LocationBlock& location) const
{
    QString typeName;
    switch (location.type) {
    case LocationBlock::Type::ReverseProxy:
        typeName = tr("Proxy");
        break;
    case LocationBlock::Type::StaticFile:
        typeName = tr("Static");
        break;
    case LocationBlock::Type::Redirect:
        typeName = tr("Redirect");
        break;
    case LocationBlock::Type::UpstreamRef:
        typeName = tr("Upstream");
        break;
    case LocationBlock::Type::Custom:
        typeName = tr("Custom");
        break;
    }

    return QStringLiteral("%1  %2").arg(location.path.isEmpty() ? QStringLiteral("/") : location.path, typeName);
}

}  // namespace nxt
