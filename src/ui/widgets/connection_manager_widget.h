#pragma once

#include <QWidget>

QT_BEGIN_NAMESPACE
class QListView;
class QPushButton;
QT_END_NAMESPACE

namespace nxt {

class ConnectionListModel;

class ConnectionManagerWidget : public QWidget {
    Q_OBJECT
public:
    explicit ConnectionManagerWidget(QWidget* parent = nullptr);
    void setConnections(const QStringList& names, int activeIndex = -1);

signals:
    void addConnectionRequested();
    void activeConnectionChanged(int index);
    void removeConnectionRequested(int index);

private:
    void handleSelectionChanged(const QModelIndex& current, const QModelIndex& previous);
    void showContextMenu(const QPoint& position);

    QListView* m_listView = nullptr;
    ConnectionListModel* m_model = nullptr;
    QPushButton* m_addButton = nullptr;
    QPushButton* m_removeButton = nullptr;
};

}  // namespace nxt
