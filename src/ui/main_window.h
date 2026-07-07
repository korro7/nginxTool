#pragma once

#include "../core/monitor/monitor_history.h"
#include "../core/monitor/status_poller.h"
#include "../core/model/nginx_config.h"
#include "../core/model/server_block.h"
#include "../ssh/ssh_credential.h"

#include <QMainWindow>
#include <QDateTime>

QT_BEGIN_NAMESPACE
class QCloseEvent;
class QLabel;
class QSplitter;
class QStackedWidget;
QT_END_NAMESPACE

namespace nxt {

class ClusterManager;
class INginxController;
class LocalNginxController;
class StatusPoller;
class ConnectionManagerWidget;
class SiteFormWidget;
class SiteListWidget;
class WelcomeWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

protected:
    void closeEvent(QCloseEvent* event) override;

private:
    void setupUi();
    void setupMenu();
    void setupStatusBar();
    void showWelcomePage();
    void showWorkspacePage();
    void applyTheme();
    void restoreWindowState();
    void persistWindowState() const;
    void refreshRuntimeStatus();
    void refreshConnectionList();
    void loadSiteList();
    void loadLocalConfig();
    void assignConfigData(const NginxConfig& config);
    void ensureDefaultLocalDraftSite();
    void showEmptyConfigFeedback(INginxController* controller, const QString& confDir);
    void finalizeConfigLoad(const QString& sourceLabel, int siteCount);
    void applyLoadedConfig(const NginxConfig& config, INginxController* controller, const QString& confDir);
    NginxConfig loadConfigFromActiveController() const;
    void appendRemoteConfigFile(NginxConfig* config, const QString& fileName, const QString& content) const;
    void importConfigFromDirectory();
    bool importConfigDirectoryToRemote(INginxController* controller, const QString& selectedDir);
    bool importConfigDirectoryToLocal(INginxController* controller, const QString& selectedDir);
    void importConfigArchive();
    void exportConfigArchive();
    void manageUpstreams();
    bool saveUpstreamToController(INginxController* controller, const UpstreamBlock& upstream) const;
    QString upstreamConfigPath(const QString& upstreamName) const;
    QStringList deleteRemovedUpstreams(INginxController* controller,
                                       const QVector<UpstreamBlock>& previousUpstreams,
                                       const QStringList& currentUpstreamNames) const;
    NginxConfig buildDeploymentConfig() const;
    QVector<INginxController*> collectDeploymentTargets(INginxController* sourceController, QStringList* targetNames) const;
    QString deploymentPreview(const NginxConfig& config) const;
    void deployCurrentConfig();
    void addRemoteConnection();
    void removeConnection(int index);
    void setActiveConnection(int index);
    void selectSite(int index);
    void createSite();
    void deleteSite(int index);
    void syncCurrentSiteFromForm();
    void saveCurrentSite();
    bool saveSiteToActiveController(const ServerBlock& site, INginxController* controller, const QString& confDir, QString* backupPath);
    void finalizeSavedSite(const ServerBlock& site, const QString& confDir, const QString& backupPath);
    void startNginx();
    void stopNginx();
    void restartNginx();
    void testCurrentConfig();
    void reloadCurrentConfig();
    void refreshSiteDiagnostics();
    void refreshSiteArtifacts();
    void refreshLogs();
    void refreshMonitorHistory();
    bool captureRemoteMonitorRecord(INginxController* controller, MonitorHistory* history);
    void refreshBackups();
    QString logStatusMessage(const INginxController* controller,
                             const QString& accessLog,
                             const QString& errorLog) const;
    QString backupStatusMessage(const INginxController* controller,
                                const QString& configPath,
                                int backupCount) const;
    void restoreBackup(const QString& backupPath);
    void refreshMonitorStatus(const nxt::NginxStatus& status);
    QString currentSiteConfigPath() const;
    QString effectiveConfigDirectory() const;
    INginxController* activeController() const;
    QString monitorHistoryPathForController(const INginxController* controller) const;
    bool exportRemoteConfigArchive(INginxController* controller, const QString& archivePath, QString* error) const;
    bool importRemoteConfigArchive(INginxController* controller, const QString& archivePath, QString* error) const;
    bool runArchiveOperation(INginxController* controller, const QString& archivePath, bool importMode, QString* error) const;
    QString createRemoteBackup(INginxController* controller, const QString& targetPath) const;
    QStringList remoteBackups(INginxController* controller, const QString& targetPath) const;
    bool restoreRemoteBackup(INginxController* controller, const QString& backupPath, const QString& targetPath) const;
    void cleanupRemoteBackups(INginxController* controller, const QString& targetPath, int maxCount) const;
    QVector<SshCredential> collectRemoteCredentials() const;
    void persistRemoteConnections() const;
    void updateMonitorStatusLabel(const NginxStatus& status, const QString& connectionName);
    void showAboutDialog();
    void setPreferredLanguage(const QString& localeName);
    void setLastAction(const QString& actionText);

    QSplitter* m_splitter = nullptr;
    QStackedWidget* m_pageStack = nullptr;
    WelcomeWidget* m_welcomeWidget = nullptr;
    QWidget* m_workspacePage = nullptr;
    SiteListWidget* m_siteListWidget = nullptr;
    SiteFormWidget* m_siteFormWidget = nullptr;
    ConnectionManagerWidget* m_connectionWidget = nullptr;
    QLabel* m_connectionStatusLabel = nullptr;
    QLabel* m_versionLabel = nullptr;
    QLabel* m_monitorStatusLabel = nullptr;
    QLabel* m_lastActionLabel = nullptr;
    QLabel* m_headerConnectionValue = nullptr;
    QLabel* m_headerVersionValue = nullptr;
    QLabel* m_headerMonitorValue = nullptr;
    QLabel* m_headerActionValue = nullptr;
    ClusterManager* m_clusterManager = nullptr;
    LocalNginxController* m_localController = nullptr;
    StatusPoller* m_statusPoller = nullptr;
    QVector<ServerBlock> m_sites;
    QStringList m_persistedSiteNames;
    QStringList m_upstreamNames;
    int m_currentSiteIndex = -1;
    NginxStatus m_lastMonitorStatus;
    QString m_lastMonitorConnectionName;
};

}  // namespace nxt
