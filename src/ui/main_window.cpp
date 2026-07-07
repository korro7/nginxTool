#include "main_window.h"

#include "../common/constants.h"
#include "../common/nginx_utils.h"
#include "../core/backup/config_export.h"
#include "../core/controller/cluster_manager.h"
#include "../core/controller/inginx_controller.h"
#include "../core/controller/local_nginx_controller.h"
#include "../core/controller/remote_nginx_controller.h"
#include "../core/backup/config_backup.h"
#include "../core/model/config_repository.h"
#include "../core/model/server_block.h"
#include "../ssh/connection_store.h"
#include "../ssh/ssh_credential.h"
#include "widgets/connection_dialog.h"
#include "widgets/connection_manager_widget.h"
#include "widgets/cluster_deploy_dialog.h"
#include "widgets/site_form_widget.h"
#include "widgets/site_list_widget.h"
#include "widgets/upstream_dialog.h"
#include "widgets/welcome_widget.h"

#include <QAction>
#include <QApplication>
#include <algorithm>
#include <QCloseEvent>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QCoreApplication>
#include <QLabel>
#include <QMenuBar>
#include <QMessageBox>
#include <QRegularExpression>
#include <QSettings>
#include <QSplitter>
#include <QStackedWidget>
#include <QStatusBar>
#include <QStyle>
#include <QTemporaryDir>
#include <QVBoxLayout>
#include <QWidget>

namespace nxt {

namespace {

const char* kUiSettingsGroup = "ui";
const char* kWindowGeometryKey = "windowGeometry";
const char* kMainSplitterStateKey = "mainSplitterState";
const char* kLanguageGroup = "language";
const char* kLocaleKey = "locale";

void setSeverity(QWidget* widget, const QString& severity)
{
    if (!widget || widget->property("severity").toString() == severity) {
        return;
    }
    widget->setProperty("severity", severity);
    widget->style()->unpolish(widget);
    widget->style()->polish(widget);
}

}

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    m_clusterManager = new ClusterManager(this);
    m_localController = new LocalNginxController(QStringLiteral("nginx"), this);
    m_statusPoller = new StatusPoller(this);
    m_clusterManager->addController(m_localController);
    const auto savedConnections = ConnectionStore::load();
    for (const SshCredential& credential : savedConnections) {
        if (!credential.host.isEmpty() && !credential.username.isEmpty()) {
            m_clusterManager->addController(new RemoteNginxController(credential, this));
        }
    }

    setupUi();
    setupMenu();
    setupStatusBar();
    applyTheme();
    restoreWindowState();
    connect(m_clusterManager, &ClusterManager::activeControllerChanged, this, [this](INginxController*) {
        m_lastMonitorStatus = {};
        m_lastMonitorConnectionName.clear();
        refreshConnectionList();
        refreshRuntimeStatus();
        loadLocalConfig();
    });
    refreshRuntimeStatus();
    loadLocalConfig();
    m_statusPoller->setStatusUrl(QStringLiteral("http://127.0.0.1%1").arg(constants::kDefaultStatusPath));
    connect(m_statusPoller, &StatusPoller::statusUpdated, this, &MainWindow::refreshMonitorStatus);
    connect(m_statusPoller, &StatusPoller::statusError, this, [this](const QString& error) {
        auto* controller = activeController();
        if (!controller || !controller->isLocal()) {
            return;
        }
        m_monitorStatusLabel->setText(tr("Monitor unavailable"));
        m_siteFormWidget->setRuntimeFeedback(tr("Monitor polling unavailable: %1").arg(error), true);
    });
    m_statusPoller->start(constants::kDefaultMonitorIntervalMs);
    refreshConnectionList();
    setWindowTitle(constants::kApplicationName);
}

void MainWindow::closeEvent(QCloseEvent* event)
{
    persistWindowState();
    QMainWindow::closeEvent(event);
}

void MainWindow::setupUi()
{
    m_pageStack = new QStackedWidget(this);
    m_pageStack->setObjectName(QStringLiteral("pageStack"));
    m_welcomeWidget = new WelcomeWidget(m_pageStack);
    m_workspacePage = new QWidget(m_pageStack);
    m_workspacePage->setObjectName(QStringLiteral("appShell"));
    auto* rootLayout = new QVBoxLayout(m_workspacePage);
    rootLayout->setContentsMargins(18, 18, 18, 18);
    rootLayout->setSpacing(18);

    auto* heroCard = new QWidget(m_workspacePage);
    heroCard->setObjectName(QStringLiteral("heroCard"));
    auto* heroLayout = new QHBoxLayout(heroCard);
    heroLayout->setContentsMargins(24, 20, 24, 20);
    heroLayout->setSpacing(18);

    auto* brandLayout = new QVBoxLayout();
    brandLayout->setSpacing(6);
    auto* appBadge = new QLabel(tr("NGINX CONTROL"), heroCard);
    appBadge->setObjectName(QStringLiteral("appBadge"));
    auto* heroTitle = new QLabel(tr("Nginx Config Studio"), heroCard);
    heroTitle->setObjectName(QStringLiteral("heroTitle"));
    auto* heroSubtitle = new QLabel(
        tr("Unified local and remote Nginx editing, validation, monitoring, backup, and deployment."),
        heroCard);
    heroSubtitle->setObjectName(QStringLiteral("heroSubtitle"));
    heroSubtitle->setWordWrap(true);
    brandLayout->addWidget(appBadge, 0, Qt::AlignLeft);
    brandLayout->addWidget(heroTitle);
    brandLayout->addWidget(heroSubtitle);
    heroLayout->addLayout(brandLayout, 2);

    const auto createStatusCard = [heroCard](const QString& caption, QLabel** valueLabel) {
        auto* card = new QWidget(heroCard);
        card->setObjectName(QStringLiteral("statusCard"));
        auto* layout = new QVBoxLayout(card);
        layout->setContentsMargins(16, 14, 16, 14);
        layout->setSpacing(6);

        auto* captionLabel = new QLabel(caption, card);
        captionLabel->setObjectName(QStringLiteral("statusCardCaption"));
        auto* value = new QLabel(card);
        value->setObjectName(QStringLiteral("statusCardValue"));
        value->setWordWrap(true);

        layout->addWidget(captionLabel);
        layout->addWidget(value);
        *valueLabel = value;
        return card;
    };

    auto* metricsLayout = new QHBoxLayout();
    metricsLayout->setSpacing(14);
    metricsLayout->addWidget(createStatusCard(tr("Active Connection"), &m_headerConnectionValue), 1);
    metricsLayout->addWidget(createStatusCard(tr("Runtime Version"), &m_headerVersionValue), 1);
    metricsLayout->addWidget(createStatusCard(tr("Monitor Stream"), &m_headerMonitorValue), 1);
    metricsLayout->addWidget(createStatusCard(tr("Last Action"), &m_headerActionValue), 1);
    heroLayout->addLayout(metricsLayout, 3);

    rootLayout->addWidget(heroCard);

    m_splitter = new QSplitter(Qt::Horizontal, m_workspacePage);
    m_splitter->setObjectName(QStringLiteral("workspaceSplitter"));

    auto* leftPanel = new QWidget(m_splitter);
    leftPanel->setObjectName(QStringLiteral("sidebarPanel"));
    auto* leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setContentsMargins(18, 18, 18, 18);
    leftLayout->setSpacing(16);

    auto* sidebarHeader = new QWidget(leftPanel);
    sidebarHeader->setObjectName(QStringLiteral("sidebarHero"));
    auto* sidebarHeaderLayout = new QVBoxLayout(sidebarHeader);
    sidebarHeaderLayout->setContentsMargins(16, 16, 16, 16);
    sidebarHeaderLayout->setSpacing(6);
    auto* sidebarEyebrow = new QLabel(tr("WORKSPACE"), sidebarHeader);
    sidebarEyebrow->setObjectName(QStringLiteral("sidebarEyebrow"));
    auto* sidebarTitle = new QLabel(tr("Sites, clusters, and rollout targets"), sidebarHeader);
    sidebarTitle->setObjectName(QStringLiteral("sidebarTitle"));
    sidebarTitle->setWordWrap(true);
    auto* sidebarHint = new QLabel(
        tr("Use the left rail to switch environments, choose site configs, and manage upstream groups."),
        sidebarHeader);
    sidebarHint->setObjectName(QStringLiteral("sidebarHint"));
    sidebarHint->setWordWrap(true);
    sidebarHeaderLayout->addWidget(sidebarEyebrow);
    sidebarHeaderLayout->addWidget(sidebarTitle);
    sidebarHeaderLayout->addWidget(sidebarHint);

    m_siteListWidget = new SiteListWidget(leftPanel);
    m_connectionWidget = new ConnectionManagerWidget(leftPanel);
    leftLayout->addWidget(sidebarHeader, 0);
    leftLayout->addWidget(m_siteListWidget, 1);
    leftLayout->addWidget(m_connectionWidget, 0);

    m_siteFormWidget = new SiteFormWidget(m_splitter);

    m_splitter->addWidget(leftPanel);
    m_splitter->addWidget(m_siteFormWidget);
    m_splitter->setStretchFactor(0, 0);
    m_splitter->setStretchFactor(1, 1);
    m_splitter->setSizes({320, 1080});

    rootLayout->addWidget(m_splitter, 1);
    m_pageStack->addWidget(m_welcomeWidget);
    m_pageStack->addWidget(m_workspacePage);
    m_pageStack->setCurrentWidget(m_welcomeWidget);
    setCentralWidget(m_pageStack);

    connect(m_siteListWidget, &SiteListWidget::currentSiteChanged, this, &MainWindow::selectSite);
    connect(m_siteListWidget, &SiteListWidget::addSiteRequested, this, &MainWindow::createSite);
    connect(m_siteListWidget, &SiteListWidget::removeSiteRequested, this, &MainWindow::deleteSite);
    connect(m_siteListWidget, &SiteListWidget::manageUpstreamsRequested, this, &MainWindow::manageUpstreams);
    connect(m_siteFormWidget, &SiteFormWidget::serverBlockEdited, this, &MainWindow::syncCurrentSiteFromForm);
    connect(m_siteFormWidget, &SiteFormWidget::startRequested, this, &MainWindow::startNginx);
    connect(m_siteFormWidget, &SiteFormWidget::stopRequested, this, &MainWindow::stopNginx);
    connect(m_siteFormWidget, &SiteFormWidget::restartRequested, this, &MainWindow::restartNginx);
    connect(m_siteFormWidget, &SiteFormWidget::saveRequested, this, &MainWindow::saveCurrentSite);
    connect(m_siteFormWidget, &SiteFormWidget::testRequested, this, &MainWindow::testCurrentConfig);
    connect(m_siteFormWidget, &SiteFormWidget::reloadRequested, this, &MainWindow::reloadCurrentConfig);
    connect(m_siteFormWidget, &SiteFormWidget::logsRefreshRequested, this, &MainWindow::refreshLogs);
    connect(m_siteFormWidget, &SiteFormWidget::monitorRefreshRequested, this, &MainWindow::refreshMonitorHistory);
    connect(m_siteFormWidget, &SiteFormWidget::backupsRefreshRequested, this, &MainWindow::refreshBackups);
    connect(m_siteFormWidget, &SiteFormWidget::backupRestoreRequested, this, &MainWindow::restoreBackup);
    connect(m_connectionWidget, &ConnectionManagerWidget::addConnectionRequested, this, &MainWindow::addRemoteConnection);
    connect(m_connectionWidget, &ConnectionManagerWidget::removeConnectionRequested, this, &MainWindow::removeConnection);
    connect(m_connectionWidget, &ConnectionManagerWidget::activeConnectionChanged, this, &MainWindow::setActiveConnection);
    connect(m_welcomeWidget, &WelcomeWidget::workspaceRequested, this, &MainWindow::showWorkspacePage);
    connect(m_welcomeWidget, &WelcomeWidget::remoteConnectionRequested, this, [this]() {
        showWorkspacePage();
        addRemoteConnection();
    });
    connect(m_welcomeWidget, &WelcomeWidget::importConfigRequested, this, [this]() {
        showWorkspacePage();
        importConfigFromDirectory();
    });
}

void MainWindow::showWelcomePage()
{
    if (m_pageStack && m_welcomeWidget) {
        m_pageStack->setCurrentWidget(m_welcomeWidget);
    }
}

void MainWindow::showWorkspacePage()
{
    if (m_pageStack && m_workspacePage) {
        m_pageStack->setCurrentWidget(m_workspacePage);
    }
}

void MainWindow::setupMenu()
{
    auto* fileMenu = menuBar()->addMenu(tr("&File"));
    auto* importAction = fileMenu->addAction(tr("Import Config Directory"));
    importAction->setIcon(style()->standardIcon(QStyle::SP_DialogOpenButton));
    auto* importArchiveAction = fileMenu->addAction(tr("Import Config Archive"));
    importArchiveAction->setIcon(style()->standardIcon(QStyle::SP_DialogOpenButton));
    auto* exportAction = fileMenu->addAction(tr("Export Config Archive"));
    exportAction->setIcon(style()->standardIcon(QStyle::SP_DialogSaveButton));
    fileMenu->addSeparator();
    fileMenu->addAction(tr("Exit"), this, &QWidget::close);

    auto* viewMenu = menuBar()->addMenu(tr("&View"));
    auto* welcomeAction = viewMenu->addAction(tr("Welcome"));
    welcomeAction->setIcon(style()->standardIcon(QStyle::SP_DesktopIcon));
    auto* workspaceAction = viewMenu->addAction(tr("Workspace"));
    workspaceAction->setIcon(style()->standardIcon(QStyle::SP_DirHomeIcon));
    viewMenu->addSeparator();
    auto* refreshAction = viewMenu->addAction(tr("Refresh"));
    refreshAction->setIcon(style()->standardIcon(QStyle::SP_BrowserReload));

    auto* toolsMenu = menuBar()->addMenu(tr("&Tools"));
    auto* upstreamAction = toolsMenu->addAction(tr("Manage Upstreams"));
    upstreamAction->setIcon(style()->standardIcon(QStyle::SP_FileDialogDetailedView));
    auto* deployAction = toolsMenu->addAction(tr("Deploy Current Config"));
    deployAction->setIcon(style()->standardIcon(QStyle::SP_ArrowUp));

    auto* languageMenu = menuBar()->addMenu(tr("&Language"));
    auto* autoLanguageAction = languageMenu->addAction(tr("Follow System"));
    auto* englishAction = languageMenu->addAction(tr("English"));
    auto* chineseAction = languageMenu->addAction(tr("Chinese (Simplified)"));

    auto* helpMenu = menuBar()->addMenu(tr("&Help"));
    auto* aboutAction = helpMenu->addAction(tr("About"));

    connect(importAction, &QAction::triggered, this, &MainWindow::importConfigFromDirectory);
    connect(importArchiveAction, &QAction::triggered, this, &MainWindow::importConfigArchive);
    connect(refreshAction, &QAction::triggered, this, &MainWindow::loadLocalConfig);
    connect(welcomeAction, &QAction::triggered, this, &MainWindow::showWelcomePage);
    connect(workspaceAction, &QAction::triggered, this, &MainWindow::showWorkspacePage);
    connect(exportAction, &QAction::triggered, this, &MainWindow::exportConfigArchive);
    connect(upstreamAction, &QAction::triggered, this, &MainWindow::manageUpstreams);
    connect(deployAction, &QAction::triggered, this, &MainWindow::deployCurrentConfig);
    connect(autoLanguageAction, &QAction::triggered, this, [this]() { setPreferredLanguage(QString()); });
    connect(englishAction, &QAction::triggered, this, [this]() { setPreferredLanguage(QStringLiteral("en_US")); });
    connect(chineseAction, &QAction::triggered, this, [this]() { setPreferredLanguage(QStringLiteral("zh_CN")); });
    connect(aboutAction, &QAction::triggered, this, &MainWindow::showAboutDialog);
}

void MainWindow::setupStatusBar()
{
    m_connectionStatusLabel = new QLabel(tr("Local connection ready"), this);
    m_versionLabel = new QLabel(tr("nginx version: pending detect"), this);
    m_monitorStatusLabel = new QLabel(tr("Monitor pending"), this);
    m_lastActionLabel = new QLabel(tr("Last action: none"), this);
    if (m_headerConnectionValue) {
        m_headerConnectionValue->setText(tr("Local"));
    }
    if (m_headerVersionValue) {
        m_headerVersionValue->setText(tr("Pending detect"));
    }
    if (m_headerMonitorValue) {
        m_headerMonitorValue->setText(tr("Awaiting metrics"));
    }
    if (m_headerActionValue) {
        m_headerActionValue->setText(tr("No actions yet"));
    }
    m_connectionStatusLabel->setObjectName(QStringLiteral("statusBarLabel"));
    m_versionLabel->setObjectName(QStringLiteral("statusBarLabel"));
    m_monitorStatusLabel->setObjectName(QStringLiteral("statusBarLabel"));
    m_lastActionLabel->setObjectName(QStringLiteral("statusBarLabel"));
    statusBar()->addWidget(m_connectionStatusLabel);
    statusBar()->addPermanentWidget(m_lastActionLabel);
    statusBar()->addPermanentWidget(m_monitorStatusLabel);
    statusBar()->addPermanentWidget(m_versionLabel);
}

void MainWindow::applyTheme()
{
    QFile file(constants::kDefaultThemeResource);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return;
    }

    qApp->setStyleSheet(QString::fromUtf8(file.readAll()));
}

void MainWindow::restoreWindowState()
{
    QSettings settings;
    settings.beginGroup(QString::fromLatin1(kUiSettingsGroup));
    const QByteArray geometry = settings.value(QString::fromLatin1(kWindowGeometryKey)).toByteArray();
    const QByteArray splitterState = settings.value(QString::fromLatin1(kMainSplitterStateKey)).toByteArray();
    settings.endGroup();

    if (!geometry.isEmpty()) {
        restoreGeometry(geometry);
    } else {
        resize(1440, 900);
    }

    if (m_splitter && !splitterState.isEmpty()) {
        m_splitter->restoreState(splitterState);
    }
}

void MainWindow::persistWindowState() const
{
    QSettings settings;
    settings.beginGroup(QString::fromLatin1(kUiSettingsGroup));
    settings.setValue(QString::fromLatin1(kWindowGeometryKey), saveGeometry());
    if (m_splitter) {
        settings.setValue(QString::fromLatin1(kMainSplitterStateKey), m_splitter->saveState());
    }
    settings.endGroup();
}

void MainWindow::refreshRuntimeStatus()
{
    auto* controller = activeController();
    if (!controller) {
        return;
    }

    const QString connectionText = tr("%1 | %2")
                                       .arg(controller->connectionName(),
                                            controller->status());
    m_connectionStatusLabel->setText(connectionText);
    if (m_headerConnectionValue) {
        m_headerConnectionValue->setText(controller->connectionName());
        m_headerConnectionValue->setToolTip(connectionText);
        setSeverity(m_headerConnectionValue, QStringLiteral("success"));
    }

    const QString versionRaw = controller->version();
    const QString versionText = versionRaw.isEmpty()
        ? tr("nginx version: not detected")
        : tr("nginx version: %1").arg(versionRaw);
    m_versionLabel->setText(versionText);
    if (m_headerVersionValue) {
        m_headerVersionValue->setText(versionRaw.isEmpty() ? tr("Pending detect") : versionRaw);
        m_headerVersionValue->setToolTip(versionText);
        setSeverity(m_headerVersionValue,
                    versionRaw.isEmpty() ? QStringLiteral("warning") : QStringLiteral("info"));
    }
}

void MainWindow::refreshConnectionList()
{
    QStringList names;
    const auto controllers = m_clusterManager->controllers();
    int activeIndex = -1;
    for (int index = 0; index < controllers.size(); ++index) {
        names << controllers.at(index)->connectionName();
        if (controllers.at(index) == m_clusterManager->active()) {
            activeIndex = index;
        }
    }
    m_connectionWidget->setConnections(names, activeIndex);
}

void MainWindow::loadSiteList()
{
    QStringList siteNames;
    siteNames.reserve(m_sites.size());
    for (const ServerBlock& site : m_sites) {
        siteNames << (site.name.isEmpty() ? tr("Unnamed Site") : site.name);
    }
    m_siteListWidget->setItems(siteNames, m_upstreamNames, m_currentSiteIndex);
    if (!m_sites.isEmpty()) {
        const int targetIndex = (m_currentSiteIndex >= 0 && m_currentSiteIndex < m_sites.size()) ? m_currentSiteIndex : 0;
        selectSite(targetIndex);
    } else {
        m_currentSiteIndex = -1;
    }
}

void MainWindow::loadLocalConfig()
{
    auto* controller = activeController();
    if (!controller) {
        return;
    }

    const QString confDir = effectiveConfigDirectory();
    const NginxConfig config = loadConfigFromActiveController();
    applyLoadedConfig(config, controller, confDir);
}

void MainWindow::assignConfigData(const NginxConfig& config)
{
    m_sites = config.sites;
    m_persistedSiteNames.clear();
    m_persistedSiteNames.reserve(m_sites.size());
    for (const ServerBlock& site : m_sites) {
        m_persistedSiteNames << site.name;
    }
    m_upstreamNames.clear();
    m_upstreamNames.reserve(config.upstreams.size());
    for (const UpstreamBlock& upstream : config.upstreams) {
        m_upstreamNames << (upstream.name.isEmpty() ? tr("Unnamed upstream") : upstream.name);
    }
}

void MainWindow::ensureDefaultLocalDraftSite()
{
    if (!m_sites.isEmpty()) {
        return;
    }

    ServerBlock defaultSite;
    defaultSite.name = QStringLiteral("example");
    defaultSite.serverNames = QStringList{QStringLiteral("example.com")};
    LocationBlock location;
    location.path = QStringLiteral("/");
    location.proxyPass = QStringLiteral("http://127.0.0.1:8080");
    defaultSite.locations.append(location);
    m_sites.append(defaultSite);
    m_persistedSiteNames.append(QString());
}

void MainWindow::showEmptyConfigFeedback(INginxController* controller, const QString& confDir)
{
    if (!m_sites.isEmpty()) {
        return;
    }

    m_siteFormWidget->setServerBlock(ServerBlock{});
    const QString emptyMessage = controller && controller->isConnected()
        ? tr("No site configuration files were found in %1. Create a new site to get started.")
              .arg(confDir)
        : tr("Unable to load remote configuration. %1").arg(controller ? controller->status() : QString());
    m_siteFormWidget->setRuntimeFeedback(emptyMessage, !(controller && controller->isConnected()));
}

void MainWindow::finalizeConfigLoad(const QString& sourceLabel, int siteCount)
{
    statusBar()->showMessage(tr("Loaded %1 site configuration(s) from %2")
                                 .arg(siteCount)
                                 .arg(sourceLabel),
                             5000);
    refreshSiteDiagnostics();
    refreshBackups();
}

void MainWindow::applyLoadedConfig(const NginxConfig& config, INginxController* controller, const QString& confDir)
{
    assignConfigData(config);
    if (controller && controller->isLocal()) {
        ensureDefaultLocalDraftSite();
    }

    loadSiteList();
    showEmptyConfigFeedback(controller, confDir);
    finalizeConfigLoad(confDir, m_sites.size());
}

void MainWindow::importConfigFromDirectory()
{
    auto* controller = activeController();
    if (!controller) {
        return;
    }

    const QString startDir = effectiveConfigDirectory();
    const QString selectedDir = QFileDialog::getExistingDirectory(
        this,
        tr("Select Nginx Config Directory"),
        startDir);

    if (selectedDir.isEmpty()) {
        return;
    }

    if (controller->isLocal()) {
        importConfigDirectoryToLocal(controller, selectedDir);
        return;
    }

    importConfigDirectoryToRemote(controller, selectedDir);
}

bool MainWindow::importConfigDirectoryToRemote(INginxController* controller, const QString& selectedDir)
{
    if (!controller) {
        return false;
    }

    const QDir localDir(selectedDir);
    const QStringList configFiles = localDir.entryList({QStringLiteral("*.conf")},
                                                       QDir::Files | QDir::NoDotAndDotDot,
                                                       QDir::Name);
    if (configFiles.isEmpty()) {
        m_siteFormWidget->setRuntimeFeedback(tr("No site config files were found in the selected directory."), true);
        return false;
    }

    QStringList failedFiles;
    const QString confDir = effectiveConfigDirectory();
    for (const QString& fileName : configFiles) {
        QFile file(localDir.filePath(fileName));
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            failedFiles << fileName;
            continue;
        }

        if (!controller->writeFile(confDir + QLatin1Char('/') + fileName, QString::fromUtf8(file.readAll()))) {
            failedFiles << fileName;
        }
    }

    if (!failedFiles.isEmpty()) {
        QMessageBox::warning(this, tr("Import Config Directory"),
                             tr("Failed to upload: %1").arg(failedFiles.join(QStringLiteral(", "))));
    }

    loadLocalConfig();
    statusBar()->showMessage(tr("Imported %1 config file(s) into %2")
                                 .arg(configFiles.size() - failedFiles.size())
                                 .arg(confDir),
                             5000);
    m_siteFormWidget->setRuntimeFeedback(tr("Imported configs from %1 into %2").arg(selectedDir, controller->connectionName()),
                                         !failedFiles.isEmpty());
    setLastAction(tr("Imported config directory into %1").arg(controller->connectionName()));
    return failedFiles.isEmpty();
}

bool MainWindow::importConfigDirectoryToLocal(INginxController* controller, const QString& selectedDir)
{
    Q_UNUSED(controller);

    const NginxConfig config = ConfigRepository::loadFromDirectory(selectedDir);
    assignConfigData(config);
    if (m_sites.isEmpty()) {
        m_siteFormWidget->setRuntimeFeedback(tr("No site config files were found in the selected directory."), true);
        loadSiteList();
        return false;
    }

    loadSiteList();
    statusBar()->showMessage(tr("Imported %1 site configuration(s) from %2")
                                 .arg(m_sites.size())
                                 .arg(selectedDir),
                             5000);
    m_siteFormWidget->setRuntimeFeedback(tr("Imported configs from %1").arg(selectedDir));
    if (auto* active = activeController()) {
        setLastAction(tr("Imported config directory into %1").arg(active->connectionName()));
    }
    refreshSiteDiagnostics();
    refreshBackups();
    return true;
}

void MainWindow::selectSite(int index)
{
    if (index < 0 || index >= m_sites.size()) {
        m_currentSiteIndex = -1;
        return;
    }

    m_currentSiteIndex = index;
    m_siteFormWidget->setServerBlock(m_sites.at(index));
    refreshSiteArtifacts();
}

void MainWindow::importConfigArchive()
{
    auto* controller = activeController();
    if (!controller) {
        return;
    }

    const QString archivePath = QFileDialog::getOpenFileName(
        this,
        tr("Select Config Archive"),
        QDir::currentPath(),
        tr("Zip Archives (*.zip)"));

    if (archivePath.isEmpty()) {
        return;
    }

    QString error;
    if (!runArchiveOperation(controller, archivePath, true, &error)) {
        QMessageBox::warning(this, tr("Import Archive"),
                             tr("Failed to import archive:\n%1").arg(error));
        return;
    }

    loadLocalConfig();
    statusBar()->showMessage(tr("Imported archive into %1").arg(effectiveConfigDirectory()), 5000);
    setLastAction(tr("Imported config archive into %1").arg(controller->connectionName()));
}

void MainWindow::exportConfigArchive()
{
    auto* controller = activeController();
    if (!controller) {
        return;
    }

    const QString archivePath = QFileDialog::getSaveFileName(
        this,
        tr("Export Config Archive"),
        QDir::current().filePath(QStringLiteral("nginx-config-export.zip")),
        tr("Zip Archives (*.zip)"));

    if (archivePath.isEmpty()) {
        return;
    }

    QString error;
    if (!runArchiveOperation(controller, archivePath, false, &error)) {
        QMessageBox::warning(this, tr("Export Archive"),
                             tr("Failed to export archive:\n%1").arg(error));
        return;
    }

    statusBar()->showMessage(tr("Exported config archive to %1").arg(archivePath), 5000);
    m_siteFormWidget->setRuntimeFeedback(tr("Exported archive to %1").arg(archivePath));
    setLastAction(tr("Exported config archive from %1").arg(controller->connectionName()));
}

void MainWindow::manageUpstreams()
{
    const NginxConfig config = loadConfigFromActiveController();
    auto* controller = activeController();
    if (!controller) {
        return;
    }

    UpstreamDialog dialog(this);
    dialog.setUpstreams(config.upstreams);
    connect(&dialog, &UpstreamDialog::saveRequested, this, [this, controller, &dialog, config](const QVector<UpstreamBlock>& upstreams) {
        QStringList failedUpstreams;
        QStringList currentUpstreamNames;
        for (const UpstreamBlock& upstream : upstreams) {
            if (!upstream.name.isEmpty()) {
                currentUpstreamNames << upstream.name;
            }
        }

        for (const UpstreamBlock& upstream : upstreams) {
            if (!saveUpstreamToController(controller, upstream)) {
                failedUpstreams << upstream.name;
            }
        }

        if (failedUpstreams.isEmpty()) {
            failedUpstreams = deleteRemovedUpstreams(controller, config.upstreams, currentUpstreamNames);
        }

        if (!failedUpstreams.isEmpty()) {
            QMessageBox::warning(this, tr("Upstreams"),
                                 tr("Failed to save upstreams: %1").arg(failedUpstreams.join(QStringLiteral(", "))));
            return;
        }

        statusBar()->showMessage(tr("Saved %1 upstream configuration(s)").arg(upstreams.size()), 4000);
        loadLocalConfig();
        dialog.accept();
    });
    dialog.exec();
}

bool MainWindow::saveUpstreamToController(INginxController* controller, const UpstreamBlock& upstream) const
{
    if (!controller || !NginxUtils::isSafeConfigName(upstream.name)) {
        return false;
    }

    if (controller->isLocal()) {
        return ConfigRepository::writeUpstream(effectiveConfigDirectory(), upstream);
    }

    return controller->writeFile(upstreamConfigPath(upstream.name), upstream.toNginxConfig() + QStringLiteral("\n"));
}

QString MainWindow::upstreamConfigPath(const QString& upstreamName) const
{
    return effectiveConfigDirectory() + QLatin1Char('/') + upstreamName + QStringLiteral(".upstream.conf");
}

QStringList MainWindow::deleteRemovedUpstreams(INginxController* controller,
                                               const QVector<UpstreamBlock>& previousUpstreams,
                                               const QStringList& currentUpstreamNames) const
{
    QStringList failedUpstreams;
    if (!controller) {
        return failedUpstreams;
    }

    for (const UpstreamBlock& existingUpstream : previousUpstreams) {
        if (existingUpstream.name.isEmpty() || currentUpstreamNames.contains(existingUpstream.name)) {
            continue;
        }

        if (!NginxUtils::isSafeConfigName(existingUpstream.name)) {
            failedUpstreams << existingUpstream.name;
            continue;
        }

        if (!controller->removeFile(upstreamConfigPath(existingUpstream.name))) {
            failedUpstreams << existingUpstream.name;
        }
    }

    return failedUpstreams;
}

NginxConfig MainWindow::buildDeploymentConfig() const
{
    NginxConfig config = loadConfigFromActiveController();
    if (m_currentSiteIndex < 0 || m_currentSiteIndex >= m_sites.size()) {
        return config;
    }

    bool replaced = false;
    for (ServerBlock& site : config.sites) {
        if (site.name == m_sites.at(m_currentSiteIndex).name) {
            site = m_sites.at(m_currentSiteIndex);
            replaced = true;
            break;
        }
    }
    if (!replaced) {
        config.sites.append(m_sites.at(m_currentSiteIndex));
    }

    return config;
}

QVector<INginxController*> MainWindow::collectDeploymentTargets(INginxController* sourceController, QStringList* targetNames) const
{
    QVector<INginxController*> targetControllers;
    const auto controllers = m_clusterManager ? m_clusterManager->controllers() : QVector<INginxController*>{};
    for (INginxController* item : controllers) {
        if (!item || item == sourceController) {
            continue;
        }
        if (targetNames) {
            targetNames->append(item->connectionName());
        }
        targetControllers << item;
    }
    return targetControllers;
}

QString MainWindow::deploymentPreview(const NginxConfig& config) const
{
    QStringList previewSections;
    for (const UpstreamBlock& upstream : config.upstreams) {
        previewSections << upstream.toNginxConfig();
    }
    for (const ServerBlock& site : config.sites) {
        previewSections << site.toNginxConfig();
    }
    return previewSections.join(QStringLiteral("\n\n"));
}

void MainWindow::deployCurrentConfig()
{
    auto* controller = activeController();
    if (!controller) {
        return;
    }

    if (m_currentSiteIndex >= 0 && m_currentSiteIndex < m_sites.size()) {
        syncCurrentSiteFromForm();
    }

    QStringList targetNames;
    const NginxConfig config = buildDeploymentConfig();
    const QVector<INginxController*> targetControllers = collectDeploymentTargets(controller, &targetNames);

    if (targetControllers.isEmpty()) {
        QMessageBox::information(this, tr("Deploy Current Config"),
                                 tr("Add at least one additional connection before deploying."));
        return;
    }

    ClusterDeployDialog dialog(this);
    dialog.setTargets(targetNames);
    dialog.setConfigPreview(deploymentPreview(config));
    dialog.resetExecutionState();
    connect(&dialog, &ClusterDeployDialog::deployRequested, this, [this, &dialog, config, targetControllers]() {
        const QList<int> selectedIndexes = dialog.selectedIndexes();
        if (selectedIndexes.isEmpty()) {
            dialog.setStatusMessage(tr("Select at least one target connection before deploying."), true);
            return;
        }

        QVector<INginxController*> selectedTargets;
        for (int index : selectedIndexes) {
            if (index >= 0 && index < targetControllers.size()) {
                selectedTargets.append(targetControllers.at(index));
            }
        }
        if (selectedTargets.isEmpty()) {
            dialog.setStatusMessage(tr("The selected target list is empty."), true);
            return;
        }

        dialog.resetExecutionState();
        dialog.setDeployEnabled(false);
        dialog.setStatusMessage(tr("Deploying config to %1 target(s)...").arg(selectedTargets.size()));
        QCoreApplication::processEvents();

        QStringList successTargets;
        QStringList failedTargets;
        const auto results = m_clusterManager->deployConfig(
            config,
            selectedTargets,
            [&dialog, &successTargets, &failedTargets](const ClusterManager::DeployResult& result, int completed, int total) {
                dialog.setProgress(completed, total);
                const QString targetName = result.target ? result.target->connectionName() : QStringLiteral("unknown");
                if (result.success) {
                    successTargets << targetName;
                    dialog.appendResultLine(QStringLiteral("%1: deployment succeeded").arg(targetName), false);
                } else {
                    const QString errorText = result.error.isEmpty() ? QStringLiteral("unknown error") : result.error.simplified();
                    failedTargets << QStringLiteral("%1 (%2)").arg(targetName, errorText);
                    dialog.appendResultLine(QStringLiteral("%1: %2").arg(targetName, errorText), true);
                }
                QCoreApplication::processEvents();
            });
        Q_UNUSED(results);

        dialog.finishExecution(!failedTargets.isEmpty());

        QString summary = tr("Deployment finished.");
        if (!successTargets.isEmpty()) {
            summary += tr("\nSucceeded: %1").arg(successTargets.join(QStringLiteral(", ")));
        }
        if (!failedTargets.isEmpty()) {
            summary += tr("\nFailed: %1").arg(failedTargets.join(QStringLiteral("; ")));
        }

        setLastAction(tr("Deployment finished for %1 target(s)").arg(selectedTargets.size()));
        statusBar()->showMessage(summary, 6000);
    });
    dialog.exec();
}

void MainWindow::addRemoteConnection()
{
    ConnectionDialog dialog(this);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    const SshCredential credential = dialog.credential();
    if (credential.host.isEmpty() || credential.username.isEmpty()) {
        QMessageBox::warning(this, tr("Remote Connection"),
                             tr("Host and username are required."));
        return;
    }

    auto* controller = new RemoteNginxController(credential, this);
    if (!controller->isConnected()) {
        const QString errorText = controller->status();
        QMessageBox::warning(
            this,
            tr("Remote Connection"),
            tr("Failed to add remote connection %1.\n\n%2")
                .arg(controller->connectionName(), errorText));
        controller->deleteLater();
        return;
    }

    m_clusterManager->addController(controller);
    m_clusterManager->setActive(controller);
    if (!ConnectionStore::save(collectRemoteCredentials())) {
        QMessageBox::warning(this, tr("Remote Connection"),
                             tr("The connection was added, but saving it to local settings failed."));
    }
    statusBar()->showMessage(tr("Added remote connection %1").arg(controller->connectionName()), 4000);
    setLastAction(tr("Added remote connection %1").arg(controller->connectionName()));
}

void MainWindow::removeConnection(int index)
{
    const auto controllers = m_clusterManager->controllers();
    if (index <= 0 || index >= controllers.size()) {
        QMessageBox::information(this, tr("Remove Connection"),
                                 tr("The local machine connection cannot be removed."));
        return;
    }

    auto* controller = controllers.at(index);
    if (!controller) {
        return;
    }

    const QString connectionName = controller->connectionName();
    const auto answer = QMessageBox::question(
        this,
        tr("Remove Connection"),
        tr("Remove connection %1 from the list?").arg(connectionName));
    if (answer != QMessageBox::Yes) {
        return;
    }

    m_clusterManager->removeController(controller);
    persistRemoteConnections();
    controller->deleteLater();
    refreshConnectionList();
    refreshRuntimeStatus();
    loadLocalConfig();
    setLastAction(tr("Removed connection %1").arg(connectionName));
}

void MainWindow::setActiveConnection(int index)
{
    const auto controllers = m_clusterManager->controllers();
    if (index < 0 || index >= controllers.size()) {
        return;
    }

    m_clusterManager->setActive(controllers.at(index));
}

void MainWindow::createSite()
{
    ServerBlock site;
    site.name = tr("new-site-%1").arg(m_sites.size() + 1);
    site.serverNames = QStringList{site.name + QStringLiteral(".local")};
    LocationBlock location;
    location.path = QStringLiteral("/");
    location.proxyPass = QStringLiteral("http://127.0.0.1:8080");
    site.locations.append(location);

    m_sites.append(site);
    m_persistedSiteNames.append(QString());
    loadSiteList();
    m_siteListWidget->setCurrentSiteIndex(m_sites.size() - 1);
    m_siteFormWidget->setRuntimeFeedback(tr("Created a new draft site. Update fields and save when ready."));
    setLastAction(tr("Created draft site %1").arg(site.name));
}

void MainWindow::deleteSite(int index)
{
    if (index < 0 || index >= m_sites.size()) {
        return;
    }

    auto* controller = activeController();
    if (!controller) {
        return;
    }

    const ServerBlock site = m_sites.at(index);
    const QString siteName = site.name.isEmpty() ? tr("Unnamed Site") : site.name;
    const QString persistedName = m_persistedSiteNames.value(index);
    if (!persistedName.isEmpty() && !NginxUtils::isSafeConfigName(persistedName)) {
        QMessageBox::warning(
            this,
            tr("Delete Site"),
            tr("The site name is not a safe configuration file name. Rename it before deleting."));
        return;
    }
    const auto answer = QMessageBox::question(
        this,
        tr("Delete Site"),
        tr("Delete site %1 and remove its config file?").arg(siteName));
    if (answer != QMessageBox::Yes) {
        return;
    }

    const QString configPath = persistedName.isEmpty()
        ? QString()
        : QDir(effectiveConfigDirectory()).filePath(persistedName + QStringLiteral(".conf"));
    if (!configPath.isEmpty() && !controller->removeFile(configPath)) {
        QMessageBox::warning(this, tr("Delete Site"),
                             tr("Failed to remove config file:\n%1").arg(configPath));
        return;
    }

    m_sites.removeAt(index);
    if (index < m_persistedSiteNames.size()) {
        m_persistedSiteNames.removeAt(index);
    }
    if (m_sites.isEmpty()) {
        m_currentSiteIndex = -1;
        createSite();
    } else {
        m_currentSiteIndex = qMin(index, m_sites.size() - 1);
        loadSiteList();
        m_siteListWidget->setCurrentSiteIndex(m_currentSiteIndex);
    }

    refreshBackups();
    setLastAction(tr("Deleted site %1").arg(siteName));
}

void MainWindow::syncCurrentSiteFromForm()
{
    if (m_currentSiteIndex < 0 || m_currentSiteIndex >= m_sites.size()) {
        return;
    }

    m_sites[m_currentSiteIndex] = m_siteFormWidget->serverBlock();
    const QString displayName = m_sites[m_currentSiteIndex].name.isEmpty()
        ? tr("Unnamed Site")
        : m_sites[m_currentSiteIndex].name;
    m_siteListWidget->updateSiteName(m_currentSiteIndex, displayName);
    m_siteFormWidget->setRuntimeFeedback(tr("There are unsaved changes for this site."));
}

void MainWindow::saveCurrentSite()
{
    if (m_currentSiteIndex < 0 || m_currentSiteIndex >= m_sites.size()) {
        return;
    }

    syncCurrentSiteFromForm();
    const ServerBlock site = m_sites.at(m_currentSiteIndex);
    if (site.name.trimmed().isEmpty()) {
        m_siteFormWidget->setRuntimeFeedback(tr("Site name is required before saving."), true);
        return;
    }
    if (!NginxUtils::isSafeConfigName(site.name)) {
        m_siteFormWidget->setRuntimeFeedback(
            tr("Site name must start with a letter or number and may only contain letters, numbers, dots, underscores, and hyphens."),
            true);
        return;
    }

    auto* controller = activeController();
    if (!controller) {
        return;
    }

    const QString confDir = effectiveConfigDirectory();
    QString backupPath;
    if (!saveSiteToActiveController(site, controller, confDir, &backupPath)) {
        m_siteFormWidget->setRuntimeFeedback(tr("Failed to save the site config to %1").arg(confDir), true);
        return;
    }

    const QString previousName = m_persistedSiteNames.value(m_currentSiteIndex);
    if (!previousName.isEmpty() && previousName != site.name &&
        NginxUtils::isSafeConfigName(previousName)) {
        const QString previousPath = QDir(confDir).filePath(previousName + QStringLiteral(".conf"));
        if (!controller->removeFile(previousPath)) {
            QMessageBox::warning(
                this,
                tr("Rename Site"),
                tr("The site was saved with its new name, but the previous config file could not be removed:\n%1")
                    .arg(previousPath));
        }
    }
    while (m_currentSiteIndex >= m_persistedSiteNames.size()) {
        m_persistedSiteNames.append(QString());
    }
    m_persistedSiteNames[m_currentSiteIndex] = site.name;

    finalizeSavedSite(site, confDir, backupPath);
}

bool MainWindow::saveSiteToActiveController(const ServerBlock& site, INginxController* controller, const QString& confDir, QString* backupPath)
{
    if (!controller) {
        return false;
    }

    const QString targetPath = QDir(confDir).filePath(site.fileName());
    const QString createdBackupPath = controller->isLocal()
        ? ConfigBackup::createBackup(targetPath)
        : createRemoteBackup(controller, targetPath);

    const bool saved = controller->isLocal()
        ? ConfigRepository::writeSite(confDir, site)
        : controller->writeFile(targetPath, site.toNginxConfig() + QStringLiteral("\n"));
    if (!saved) {
        return false;
    }

    if (controller->isLocal()) {
        ConfigBackup::cleanup(targetPath, constants::kDefaultBackupCount);
    } else {
        cleanupRemoteBackups(controller, targetPath, constants::kDefaultBackupCount);
    }

    if (backupPath) {
        *backupPath = createdBackupPath;
    }
    return true;
}

void MainWindow::finalizeSavedSite(const ServerBlock& site, const QString& confDir, const QString& backupPath)
{
    const QString feedback = backupPath.isEmpty()
        ? tr("Saved site config to %1").arg(confDir)
        : tr("Saved site config to %1 and created backup %2").arg(confDir, QFileInfo(backupPath).fileName());
    m_siteFormWidget->setRuntimeFeedback(feedback);
    statusBar()->showMessage(tr("Saved %1").arg(site.fileName()), 4000);
    setLastAction(tr("Saved site %1").arg(site.fileName()));
    refreshBackups();
}

void MainWindow::startNginx()
{
    auto* controller = activeController();
    if (!controller) {
        return;
    }

    if (!controller->start()) {
        QMessageBox::warning(this, tr("Start"), tr("Failed to start nginx on the active connection."));
        m_siteFormWidget->setRuntimeFeedback(tr("Start command failed."), true);
        return;
    }

    refreshRuntimeStatus();
    refreshLogs();
    setLastAction(tr("Started nginx on %1").arg(controller->connectionName()));
    m_siteFormWidget->setRuntimeFeedback(tr("Start command dispatched successfully."));
}

void MainWindow::stopNginx()
{
    auto* controller = activeController();
    if (!controller) {
        return;
    }

    if (!controller->stop()) {
        QMessageBox::warning(this, tr("Stop"), tr("Failed to stop nginx on the active connection."));
        m_siteFormWidget->setRuntimeFeedback(tr("Stop command failed."), true);
        return;
    }

    refreshRuntimeStatus();
    refreshLogs();
    setLastAction(tr("Stopped nginx on %1").arg(controller->connectionName()));
    m_siteFormWidget->setRuntimeFeedback(tr("Stop command dispatched successfully."));
}

void MainWindow::restartNginx()
{
    auto* controller = activeController();
    if (!controller) {
        return;
    }

    if (!controller->restart()) {
        QMessageBox::warning(this, tr("Restart"), tr("Failed to restart nginx on the active connection."));
        m_siteFormWidget->setRuntimeFeedback(tr("Restart command failed."), true);
        return;
    }

    refreshRuntimeStatus();
    refreshSiteDiagnostics();
    setLastAction(tr("Restarted nginx on %1").arg(controller->connectionName()));
    m_siteFormWidget->setRuntimeFeedback(tr("Restart command dispatched successfully."));
}

void MainWindow::testCurrentConfig()
{
    auto* controller = activeController();
    if (!controller) {
        return;
    }
    const QString result = controller->testConfig();
    const bool success = result.contains(QStringLiteral("successful"), Qt::CaseInsensitive) ||
                         result.contains(QStringLiteral("syntax is ok"), Qt::CaseInsensitive);
    m_siteFormWidget->setRuntimeFeedback(success ? result : tr("Config test result: %1").arg(result), !success);
    QMessageBox::information(this, tr("nginx -t"), result.isEmpty() ? tr("No output returned.") : result);
    setLastAction(success ? tr("Validated nginx configuration") : tr("nginx -t reported an error"));
    refreshLogs();
}

void MainWindow::reloadCurrentConfig()
{
    auto* controller = activeController();
    if (!controller) {
        return;
    }

    const bool success = controller->reload();
    if (!success) {
        m_siteFormWidget->setRuntimeFeedback(tr("Reload command reported a failure."), true);
        QMessageBox::warning(this, tr("Reload"), tr("nginx reload failed. Check nginx path and permissions."));
        return;
    }

    m_siteFormWidget->setRuntimeFeedback(tr("Reload command dispatched successfully."));
    statusBar()->showMessage(tr("Reloaded nginx"), 4000);
    setLastAction(tr("Reloaded nginx on %1").arg(controller->connectionName()));
    refreshSiteDiagnostics();
}

void MainWindow::refreshSiteDiagnostics()
{
    refreshLogs();
    refreshMonitorHistory();
}

void MainWindow::refreshSiteArtifacts()
{
    refreshLogs();
    refreshBackups();
}

void MainWindow::refreshLogs()
{
    auto* controller = activeController();
    if (!controller) {
        return;
    }

    if (!controller->isConnected()) {
        m_siteFormWidget->setLogs(QString(), QString(), controller->status());
        return;
    }

    const QString access = controller->accessLog();
    const QString error = controller->errorLog();
    m_siteFormWidget->setLogs(access, error, logStatusMessage(controller, access, error));
}

void MainWindow::refreshMonitorHistory()
{
    auto* controller = activeController();
    if (!controller) {
        return;
    }

    const QString historyPath = controller->isLocal()
        ? m_statusPoller->historyDatabasePath()
        : monitorHistoryPathForController(controller);
    MonitorHistory history(historyPath);
    if (!history.initialize()) {
        m_siteFormWidget->setMonitorRecords({}, tr("Monitor database is not available."));
        return;
    }

    if (!controller->isLocal() && !captureRemoteMonitorRecord(controller, &history)) {
        return;
    }

    const auto now = QDateTime::currentDateTimeUtc();
    const QVector<MonitorRecord> records = history.queryRange(now.addSecs(-3600), now);
    m_siteFormWidget->setMonitorRecords(records, tr("No monitor history recorded in the last hour."));
}

bool MainWindow::captureRemoteMonitorRecord(INginxController* controller, MonitorHistory* history)
{
    if (!controller || !history) {
        return false;
    }

    const QString payload = controller->fetchStubStatus();
    const auto snapshot = NginxUtils::parseStubStatus(payload);
    if (!snapshot.valid) {
        m_monitorStatusLabel->setText(tr("Remote monitor unavailable"));
        const QString detail = NginxUtils::describeStubStatusFailure(payload, constants::kDefaultStatusPath);
        m_siteFormWidget->setMonitorRecords({}, tr("Remote stub_status is unavailable.\n%1").arg(detail));
        return false;
    }

    MonitorRecord record;
    record.timestamp = QDateTime::currentDateTimeUtc();
    record.activeConnections = snapshot.activeConnections;
    record.accepts = snapshot.accepts;
    record.handled = snapshot.handled;
    record.requests = snapshot.requests;
    history->insert(record);

    NginxStatus status;
    status.timestamp = record.timestamp;
    status.activeConnections = record.activeConnections;
    status.accepts = record.accepts;
    status.handled = record.handled;
    status.requests = record.requests;
    status.state = NginxStatus::ProcessState::Running;
    updateMonitorStatusLabel(status, controller->connectionName());
    return true;
}

void MainWindow::refreshBackups()
{
    auto* controller = activeController();
    if (!controller) {
        return;
    }

    if (!controller->isConnected()) {
        m_siteFormWidget->setBackupEntries({}, controller->status());
        return;
    }

    const QString configPath = currentSiteConfigPath();
    if (configPath.isEmpty()) {
        m_siteFormWidget->setBackupEntries({}, tr("Select a saved site to inspect backups."));
        return;
    }

    const QStringList backups = controller->isLocal()
        ? ConfigBackup::listBackups(configPath)
        : remoteBackups(controller, configPath);
    m_siteFormWidget->setBackupEntries(backups, backupStatusMessage(controller, configPath, backups.size()));
}

QString MainWindow::logStatusMessage(const INginxController* controller,
                                     const QString& accessLog,
                                     const QString& errorLog) const
{
    if (!controller) {
        return QString();
    }

    if (!controller->isConnected()) {
        return controller->status();
    }

    if (accessLog.isEmpty() && errorLog.isEmpty()) {
        return tr("No logs available yet. Check nginx paths, permissions, or runtime status.");
    }

    if (!accessLog.isEmpty() && !errorLog.isEmpty()) {
        return tr("Access and error logs loaded from %1.").arg(controller->connectionName());
    }

    return tr("Partial log output loaded from %1.").arg(controller->connectionName());
}

QString MainWindow::backupStatusMessage(const INginxController* controller,
                                        const QString& configPath,
                                        int backupCount) const
{
    if (!controller) {
        return QString();
    }

    if (!controller->isConnected()) {
        return controller->status();
    }

    if (configPath.isEmpty()) {
        return tr("Select a saved site to inspect backups.");
    }

    if (backupCount <= 0) {
        return tr("No backups have been created for this site yet.");
    }

    return tr("%1 backup version(s) available for the selected site.").arg(backupCount);
}

void MainWindow::restoreBackup(const QString& backupPath)
{
    auto* controller = activeController();
    if (!controller) {
        return;
    }

    const QString targetPath = currentSiteConfigPath();
    if (backupPath.isEmpty() || targetPath.isEmpty()) {
        return;
    }

    const bool restored = controller->isLocal()
        ? ConfigBackup::restore(backupPath, targetPath)
        : restoreRemoteBackup(controller, backupPath, targetPath);
    if (!restored) {
        QMessageBox::warning(this, tr("Restore Backup"),
                             tr("Failed to restore backup:\n%1").arg(backupPath));
        return;
    }

    loadLocalConfig();
    statusBar()->showMessage(tr("Restored backup %1").arg(QFileInfo(backupPath).fileName()), 5000);
    m_siteFormWidget->setRuntimeFeedback(tr("Restored backup %1").arg(QFileInfo(backupPath).fileName()));
    setLastAction(tr("Restored backup %1").arg(QFileInfo(backupPath).fileName()));
}

void MainWindow::refreshMonitorStatus(const nxt::NginxStatus& status)
{
    auto* controller = activeController();
    if (!controller || !controller->isLocal()) {
        return;
    }

    updateMonitorStatusLabel(status, controller->connectionName());
}

QString MainWindow::currentSiteConfigPath() const
{
    if (m_currentSiteIndex < 0 || m_currentSiteIndex >= m_sites.size()) {
        return QString();
    }

    return QDir(effectiveConfigDirectory()).filePath(m_sites.at(m_currentSiteIndex).fileName());
}

NginxConfig MainWindow::loadConfigFromActiveController() const
{
    auto* controller = activeController();
    if (!controller) {
        return {};
    }

    if (controller->isLocal()) {
        return ConfigRepository::loadFromDirectory(effectiveConfigDirectory());
    }

    NginxConfig config;
    const QString confDir = effectiveConfigDirectory();
    const QStringList files = controller->listDir(confDir);
    for (const QString& file : files) {
        if (!file.endsWith(QStringLiteral(".conf"))) {
            continue;
        }

        const QString fullPath = confDir + QLatin1Char('/') + file;
        const QString content = controller->readFile(fullPath);
        appendRemoteConfigFile(&config, file, content);
    }

    return config;
}

void MainWindow::appendRemoteConfigFile(NginxConfig* config, const QString& fileName, const QString& content) const
{
    if (!config) {
        return;
    }

    if (content.contains(QStringLiteral("upstream "))) {
        QTemporaryDir tempDir;
        if (!tempDir.isValid()) {
            return;
        }

        QFile tempFile(tempDir.path() + QLatin1Char('/') + fileName);
        if (!tempFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
            return;
        }

        tempFile.write(content.toUtf8());
        tempFile.close();
        const NginxConfig parsed = ConfigRepository::loadFromDirectory(tempDir.path());
        config->upstreams += parsed.upstreams;
        return;
    }

    ServerBlock site = ServerBlock::fromConfig(content);
    site.name = QFileInfo(fileName).baseName();
    config->sites.append(site);
}

QString MainWindow::effectiveConfigDirectory() const
{
    auto* controller = activeController();
    if (!controller) {
        return ConfigRepository::resolveWritableConfigDir(QString());
    }

    if (controller->isLocal()) {
        return ConfigRepository::resolveWritableConfigDir(controller->paths().confDir);
    }

    return controller->paths().confDir.isEmpty()
        ? QStringLiteral("/etc/nginx/conf.d")
        : controller->paths().confDir;
}

INginxController* MainWindow::activeController() const
{
    return m_clusterManager ? m_clusterManager->active() : nullptr;
}

QString MainWindow::monitorHistoryPathForController(const INginxController* controller) const
{
    if (!controller) {
        return QDir::current().filePath(QStringLiteral("runtime-data/monitor-history.sqlite"));
    }

    QString safeName = controller->connectionName().toLower();
    safeName.replace(QRegularExpression(QStringLiteral(R"([^a-z0-9]+)")), QStringLiteral("-"));
    safeName = safeName.trimmed();
    if (safeName.isEmpty()) {
        safeName = QStringLiteral("default");
    }
    safeName.remove(QRegularExpression(QStringLiteral(R"(^-+|-+$)")));
    if (safeName.isEmpty()) {
        safeName = QStringLiteral("default");
    }

    return QDir::current().filePath(QStringLiteral("runtime-data/monitor-%1.sqlite").arg(safeName));
}

bool MainWindow::exportRemoteConfigArchive(INginxController* controller, const QString& archivePath, QString* error) const
{
    if (!controller) {
        if (error) {
            *error = QStringLiteral("Active controller is not available");
        }
        return false;
    }

    QTemporaryDir tempDir;
    if (!tempDir.isValid()) {
        if (error) {
            *error = QStringLiteral("Failed to create temporary export directory");
        }
        return false;
    }

    const QString confDir = effectiveConfigDirectory();
    const QStringList files = controller->listDir(confDir);
    for (const QString& file : files) {
        if (!file.endsWith(QStringLiteral(".conf"))) {
            continue;
        }

        const QString content = controller->readFile(confDir + QLatin1Char('/') + file);
        QFile localFile(tempDir.path() + QLatin1Char('/') + file);
        if (!localFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
            if (error) {
                *error = tr("Failed to stage remote file %1 for export.").arg(file);
            }
            return false;
        }
        localFile.write(content.toUtf8());
    }

    return ConfigExport::exportToArchive(tempDir.path(), archivePath, error);
}

bool MainWindow::importRemoteConfigArchive(INginxController* controller, const QString& archivePath, QString* error) const
{
    if (!controller) {
        if (error) {
            *error = QStringLiteral("Active controller is not available");
        }
        return false;
    }

    QTemporaryDir tempDir;
    if (!tempDir.isValid()) {
        if (error) {
            *error = QStringLiteral("Failed to create temporary import directory");
        }
        return false;
    }

    if (!ConfigExport::importFromArchive(archivePath, tempDir.path(), error)) {
        return false;
    }

    const QDir dir(tempDir.path());
    const QStringList files = dir.entryList({QStringLiteral("*.conf")}, QDir::Files | QDir::NoDotAndDotDot, QDir::Name);
    const QString confDir = effectiveConfigDirectory();
    for (const QString& file : files) {
        QFile localFile(dir.filePath(file));
        if (!localFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            if (error) {
                *error = tr("Failed to read staged config file %1.").arg(file);
            }
            return false;
        }

        if (!controller->writeFile(confDir + QLatin1Char('/') + file, QString::fromUtf8(localFile.readAll()))) {
            if (error) {
                *error = tr("Failed to upload config file %1 to the remote server.").arg(file);
            }
            return false;
        }
    }

    return true;
}

bool MainWindow::runArchiveOperation(INginxController* controller, const QString& archivePath, bool importMode, QString* error) const
{
    if (!controller) {
        if (error) {
            *error = QStringLiteral("Active controller is not available");
        }
        return false;
    }

    if (importMode) {
        return controller->isLocal()
            ? ConfigExport::importFromArchive(archivePath, effectiveConfigDirectory(), error)
            : importRemoteConfigArchive(controller, archivePath, error);
    }

    return controller->isLocal()
        ? ConfigExport::exportToArchive(effectiveConfigDirectory(), archivePath, error)
        : exportRemoteConfigArchive(controller, archivePath, error);
}

QString MainWindow::createRemoteBackup(INginxController* controller, const QString& targetPath) const
{
    if (!controller || !controller->fileExists(targetPath)) {
        return QString();
    }

    const QString content = controller->readFile(targetPath);
    const QString timestamp = QDateTime::currentDateTimeUtc().toString(QStringLiteral("yyyyMMddHHmmss"));
    const QString backupPath = targetPath + QStringLiteral(".bak.") + timestamp;
    return controller->writeFile(backupPath, content) ? backupPath : QString();
}

QStringList MainWindow::remoteBackups(INginxController* controller, const QString& targetPath) const
{
    if (!controller || targetPath.isEmpty()) {
        return {};
    }

    const int slashIndex = targetPath.lastIndexOf(QLatin1Char('/'));
    const QString directory = slashIndex >= 0 ? targetPath.left(slashIndex) : QStringLiteral(".");
    const QString fileName = slashIndex >= 0 ? targetPath.mid(slashIndex + 1) : targetPath;
    const QString prefix = fileName + QStringLiteral(".bak.");

    QStringList backups;
    const QStringList entries = controller->listDir(directory);
    for (const QString& entry : entries) {
        if (entry.startsWith(prefix)) {
            backups.append(directory + QLatin1Char('/') + entry);
        }
    }

    std::sort(backups.begin(), backups.end(), std::greater<QString>());
    return backups;
}

bool MainWindow::restoreRemoteBackup(INginxController* controller, const QString& backupPath, const QString& targetPath) const
{
    if (!controller || backupPath.isEmpty() || targetPath.isEmpty()) {
        return false;
    }

    const QString content = controller->readFile(backupPath);
    if (content.isEmpty() && !controller->fileExists(backupPath)) {
        return false;
    }

    return controller->writeFile(targetPath, content);
}

void MainWindow::cleanupRemoteBackups(INginxController* controller, const QString& targetPath, int maxCount) const
{
    if (!controller || maxCount < 0) {
        return;
    }

    const QStringList backups = remoteBackups(controller, targetPath);
    for (int index = maxCount; index < backups.size(); ++index) {
        controller->removeFile(backups.at(index));
    }
}

void MainWindow::persistRemoteConnections() const
{
    ConnectionStore::save(collectRemoteCredentials());
}

QVector<SshCredential> MainWindow::collectRemoteCredentials() const
{
    QVector<SshCredential> credentials;
    const auto controllers = m_clusterManager ? m_clusterManager->controllers() : QVector<INginxController*>{};
    for (INginxController* item : controllers) {
        if (auto* remote = qobject_cast<RemoteNginxController*>(item)) {
            credentials.append(remote->credential());
        }
    }
    return credentials;
}

void MainWindow::updateMonitorStatusLabel(const NginxStatus& status, const QString& connectionName)
{
    NginxStatus previousStatus = m_lastMonitorStatus;
    if (m_lastMonitorConnectionName != connectionName) {
        previousStatus = {};
    }

    const double qps = previousStatus.timestamp.isValid() ? status.qps(previousStatus) : 0.0;
    m_lastMonitorStatus = status;
    m_lastMonitorConnectionName = connectionName;
    const QString monitorText = tr("Active: %1 | Requests: %2 | QPS: %3")
                                    .arg(status.activeConnections)
                                    .arg(status.requests)
                                    .arg(QString::number(qps, 'f', 2));
    m_monitorStatusLabel->setText(monitorText);
    if (m_headerMonitorValue) {
        m_headerMonitorValue->setText(tr("%1 active / %2 qps")
                                          .arg(status.activeConnections)
                                          .arg(QString::number(qps, 'f', 2)));
        m_headerMonitorValue->setToolTip(monitorText);
        setSeverity(m_headerMonitorValue, QStringLiteral("success"));
    }
}

void MainWindow::showAboutDialog()
{
    QMessageBox::about(
        this,
        tr("About %1").arg(constants::kApplicationName),
        tr("%1\n\nA Qt-based desktop tool for editing, testing, monitoring, backing up, and deploying Nginx configuration.\n\nCurrent build highlights:\n- Local and remote connection management\n- Site, location, SSL, log, monitor, and backup panels\n- Config archive import/export and batch deployment")
            .arg(constants::kApplicationName));
}

void MainWindow::setPreferredLanguage(const QString& localeName)
{
    QSettings settings;
    settings.beginGroup(QString::fromLatin1(kLanguageGroup));
    if (localeName.isEmpty()) {
        settings.remove(QString::fromLatin1(kLocaleKey));
    } else {
        settings.setValue(QString::fromLatin1(kLocaleKey), localeName);
    }
    settings.endGroup();
    settings.sync();

    QMessageBox::information(
        this,
        tr("Language Preference"),
        tr("The language preference has been saved. Restart the application to apply it if the matching translation files are available."));
}

void MainWindow::setLastAction(const QString& actionText)
{
    if (!m_lastActionLabel) {
        return;
    }

    const QString timestamp = QDateTime::currentDateTime().toString(QStringLiteral("HH:mm:ss"));
    const QString actionMessage = tr("Last action: %1 (%2)").arg(actionText, timestamp);
    m_lastActionLabel->setText(actionMessage);
    if (m_headerActionValue) {
        m_headerActionValue->setText(actionText);
        m_headerActionValue->setToolTip(actionMessage);
        setSeverity(m_headerActionValue, QStringLiteral("info"));
    }
}

}  // namespace nxt

