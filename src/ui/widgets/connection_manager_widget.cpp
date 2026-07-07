#include "connection_manager_widget.h"

#include "../models/connection_list_model.h"

#include <QAction>
#include <QHBoxLayout>
#include <QLabel>
#include <QListView>
#include <QMenu>
#include <QPushButton>
#include <QStyle>
#include <QItemSelectionModel>
#include <QVBoxLayout>

namespace nxt {

ConnectionManagerWidget::ConnectionManagerWidget(QWidget* parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("sideCard"));

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    auto* headerLayout = new QHBoxLayout();
    auto* titleLabel = new QLabel(tr("Connections"), this);
    titleLabel->setObjectName(QStringLiteral("sectionTitle"));
    m_addButton = new QPushButton(tr("Add"), this);
    m_removeButton = new QPushButton(tr("Remove"), this);
    m_addButton->setProperty("variant", QStringLiteral("primary"));
    m_removeButton->setProperty("variant", QStringLiteral("danger"));
    m_addButton->setIcon(style()->standardIcon(QStyle::SP_ComputerIcon));
    m_removeButton->setIcon(style()->standardIcon(QStyle::SP_TrashIcon));
    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();
    headerLayout->addWidget(m_removeButton);
    headerLayout->addWidget(m_addButton);

    m_model = new ConnectionListModel(this);
    m_listView = new QListView(this);
    m_listView->setModel(m_model);
    m_listView->setContextMenuPolicy(Qt::CustomContextMenu);

    layout->addLayout(headerLayout);
    layout->addWidget(m_listView, 1);

    connect(m_addButton, &QPushButton::clicked, this, &ConnectionManagerWidget::addConnectionRequested);
    connect(m_removeButton, &QPushButton::clicked, this, [this]() {
        emit removeConnectionRequested(m_listView && m_listView->currentIndex().isValid() ? m_listView->currentIndex().row() : -1);
    });
    connect(m_listView->selectionModel(), &QItemSelectionModel::currentChanged,
            this, &ConnectionManagerWidget::handleSelectionChanged);
    connect(m_listView, &QListView::customContextMenuRequested,
            this, &ConnectionManagerWidget::showContextMenu);
}

void ConnectionManagerWidget::setConnections(const QStringList& names, int activeIndex)
{
    m_model->setConnectionNames(names);

    if (activeIndex >= 0 && activeIndex < names.size()) {
        m_listView->setCurrentIndex(m_model->index(activeIndex, 0));
    } else if (!names.isEmpty()) {
        m_listView->setCurrentIndex(m_model->index(0, 0));
    }
}

void ConnectionManagerWidget::handleSelectionChanged(const QModelIndex& current, const QModelIndex& previous)
{
    Q_UNUSED(previous);
    if (!current.isValid()) {
        emit activeConnectionChanged(-1);
        return;
    }

    emit activeConnectionChanged(current.row());
}

void ConnectionManagerWidget::showContextMenu(const QPoint& position)
{
    if (!m_listView) {
        return;
    }

    QMenu menu(this);
    QAction* addAction = menu.addAction(tr("Add Connection"));
    QAction* removeAction = menu.addAction(tr("Remove Connection"));
    removeAction->setEnabled(m_listView->currentIndex().row() > 0);

    QAction* chosenAction = menu.exec(m_listView->viewport()->mapToGlobal(position));
    if (chosenAction == addAction) {
        emit addConnectionRequested();
    } else if (chosenAction == removeAction) {
        emit removeConnectionRequested(m_listView->currentIndex().row());
    }
}

}  // namespace nxt
