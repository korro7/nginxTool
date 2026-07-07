#pragma once

#include <QWidget>

QT_BEGIN_NAMESPACE
class QLabel;
class QTreeView;
class QPushButton;
QT_END_NAMESPACE

namespace nxt {

class SiteListModel;

class SiteListWidget : public QWidget {
    Q_OBJECT
public:
    explicit SiteListWidget(QWidget* parent = nullptr);
    void setItems(const QStringList& siteNames, const QStringList& upstreamNames, int selectedSiteIndex = -1);
    void setCurrentSiteIndex(int index);
    void updateSiteName(int index, const QString& name);

signals:
    void currentSiteChanged(int index);
    void addSiteRequested();
    void removeSiteRequested(int index);
    void manageUpstreamsRequested();

private:
    void handleCurrentIndexChanged(const QModelIndex& current, const QModelIndex& previous);
    void showContextMenu(const QPoint& position);

    QTreeView* m_listView = nullptr;
    SiteListModel* m_model = nullptr;
    QPushButton* m_addButton = nullptr;
    QPushButton* m_removeButton = nullptr;
};

}  // namespace nxt
