#pragma once

#include "../../core/model/upstream_block.h"

#include <QDialog>

QT_BEGIN_NAMESPACE
class QListWidget;
class QPushButton;
QT_END_NAMESPACE

namespace nxt {

class UpstreamForm;

class UpstreamDialog : public QDialog {
    Q_OBJECT
public:
    explicit UpstreamDialog(QWidget* parent = nullptr);

    void setUpstreams(const QVector<UpstreamBlock>& upstreams);
    QVector<UpstreamBlock> upstreams() const;

signals:
    void saveRequested(const QVector<UpstreamBlock>& upstreams);

private:
    void buildUi();
    void refreshList(int selectedIndex = -1);
    void selectUpstream(int index);
    void updateCurrentUpstream();
    void addUpstream();
    void removeUpstream();
    UpstreamBlock currentEditorValue() const;
    void loadEditor(const UpstreamBlock& upstream);

    QListWidget* m_listWidget = nullptr;
    QPushButton* m_addButton = nullptr;
    QPushButton* m_removeButton = nullptr;
    QPushButton* m_saveButton = nullptr;
    UpstreamForm* m_upstreamForm = nullptr;
    QVector<UpstreamBlock> m_upstreams;
    int m_currentIndex = -1;
    bool m_isUpdating = false;
};

}  // namespace nxt
