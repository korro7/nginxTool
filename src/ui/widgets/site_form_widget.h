#pragma once

#include "../../core/model/server_block.h"

#include "backup_panel.h"
#include "location_form.h"
#include "log_viewer.h"
#include "monitor_chart.h"
#include "ssl_form.h"

#include <QWidget>

QT_BEGIN_NAMESPACE
class QLabel;
class QListWidget;
class QLineEdit;
class QPlainTextEdit;
class QPushButton;
class QSpinBox;
class QTabWidget;
QT_END_NAMESPACE

namespace nxt {

class SiteFormWidget : public QWidget {
    Q_OBJECT
public:
    explicit SiteFormWidget(QWidget* parent = nullptr);
    void setServerBlock(const ServerBlock& block);
    ServerBlock serverBlock() const;
    void setRuntimeFeedback(const QString& message, bool isError = false);
    void setLogs(const QString& accessLog, const QString& errorLog, const QString& statusMessage = QString());
    void setMonitorRecords(const QVector<MonitorRecord>& records, const QString& statusMessage = QString());
    void setBackupEntries(const QStringList& backups, const QString& statusMessage = QString());

signals:
    void saveRequested();
    void testRequested();
    void reloadRequested();
    void startRequested();
    void stopRequested();
    void restartRequested();
    void logsRefreshRequested();
    void monitorRefreshRequested();
    void backupsRefreshRequested();
    void backupRestoreRequested(const QString& backupPath);
    void serverBlockEdited();

private:
    QWidget* createOverviewTab();
    QWidget* createLocationsTab();
    QWidget* createSslTab();
    QWidget* createLogsTab();
    QWidget* createMonitorTab();
    QWidget* createBackupsTab();
    QWidget* createPlaceholderTab(const QString& title, const QString& description);
    void connectEditors();
    void notifyEdited();
    void refreshLocationList(int selectedIndex = -1);
    void updateLocationAtCurrentIndex();
    void selectLocation(int index);
    void addLocation();
    void removeLocation();
    QString locationDisplayName(const LocationBlock& location) const;

    QTabWidget* m_tabWidget = nullptr;
    QLabel* m_titleLabel = nullptr;
    QLabel* m_feedbackLabel = nullptr;
    QLineEdit* m_siteNameEdit = nullptr;
    QLineEdit* m_serverNamesEdit = nullptr;
    QSpinBox* m_portSpin = nullptr;
    QPlainTextEdit* m_directivesEdit = nullptr;
    QPushButton* m_startButton = nullptr;
    QPushButton* m_stopButton = nullptr;
    QPushButton* m_restartButton = nullptr;
    QPushButton* m_testButton = nullptr;
    QPushButton* m_saveButton = nullptr;
    QPushButton* m_reloadButton = nullptr;
    QListWidget* m_locationList = nullptr;
    LocationForm* m_locationForm = nullptr;
    QPushButton* m_addLocationButton = nullptr;
    QPushButton* m_removeLocationButton = nullptr;
    LogViewer* m_logViewer = nullptr;
    MonitorChart* m_monitorChart = nullptr;
    BackupPanel* m_backupPanel = nullptr;
    SslForm* m_sslForm = nullptr;
    QVector<LocationBlock> m_locations;
    int m_currentLocationIndex = -1;
    bool m_isUpdating = false;
};

}  // namespace nxt
