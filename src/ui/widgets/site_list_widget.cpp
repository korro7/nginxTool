#include "site_list_widget.h"

#include "../models/site_list_model.h"

#include <QAction>
#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QPushButton>
#include <QStyle>
#include <QTreeView>
#include <QItemSelectionModel>
#include <QVBoxLayout>

namespace nxt {

SiteListWidget::SiteListWidget(QWidget* parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("sideCard"));

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    auto* headerLayout = new QHBoxLayout();
    auto* titleLabel = new QLabel(tr("Sites & Upstreams"), this);
    titleLabel->setObjectName(QStringLiteral("sectionTitle"));
    m_addButton = new QPushButton(tr("New"), this);
    m_removeButton = new QPushButton(tr("Delete"), this);
    m_addButton->setProperty("variant", QStringLiteral("primary"));
    m_removeButton->setProperty("variant", QStringLiteral("danger"));
    m_addButton->setIcon(style()->standardIcon(QStyle::SP_FileIcon));
    m_removeButton->setIcon(style()->standardIcon(QStyle::SP_TrashIcon));
    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();
    headerLayout->addWidget(m_removeButton);
    headerLayout->addWidget(m_addButton);

    m_model = new SiteListModel(this);
    m_listView = new QTreeView(this);
    m_listView->setModel(m_model);
    m_listView->setHeaderHidden(true);
    m_listView->setRootIsDecorated(false);
    m_listView->setItemsExpandable(true);
    m_listView->setExpandsOnDoubleClick(false);
    m_listView->setContextMenuPolicy(Qt::CustomContextMenu);

    layout->addLayout(headerLayout);
    layout->addWidget(m_listView, 1);

    connect(m_addButton, &QPushButton::clicked, this, &SiteListWidget::addSiteRequested);
    m_removeButton->setEnabled(false);
    connect(m_removeButton, &QPushButton::clicked, this, [this]() {
        emit removeSiteRequested(m_model && m_listView ? m_model->siteIndexForModelIndex(m_listView->currentIndex()) : -1);
    });
    connect(m_listView->selectionModel(), &QItemSelectionModel::currentChanged,
            this, &SiteListWidget::handleCurrentIndexChanged);
    connect(m_listView, &QTreeView::customContextMenuRequested,
            this, &SiteListWidget::showContextMenu);
    connect(m_listView, &QTreeView::doubleClicked, this, [this](const QModelIndex& index) {
        if (m_model && m_model->isUpstreamIndex(index)) {
            emit manageUpstreamsRequested();
        }
    });
}

void SiteListWidget::setItems(const QStringList& siteNames, const QStringList& upstreamNames, int selectedSiteIndex)
{
    m_model->setItems(siteNames, upstreamNames);
    m_listView->expandAll();

    if (selectedSiteIndex >= 0 && selectedSiteIndex < siteNames.size()) {
        m_listView->setCurrentIndex(m_model->siteModelIndex(selectedSiteIndex));
    } else if (!siteNames.isEmpty()) {
        m_listView->setCurrentIndex(m_model->siteModelIndex(0));
    }
}

void SiteListWidget::setCurrentSiteIndex(int index)
{
    const QModelIndex modelIndex = m_model->siteModelIndex(index);
    if (modelIndex.isValid()) {
        m_listView->setCurrentIndex(modelIndex);
    }
}

void SiteListWidget::updateSiteName(int index, const QString& name)
{
    m_model->updateSiteName(index, name);
}

void SiteListWidget::handleCurrentIndexChanged(const QModelIndex& current, const QModelIndex& previous)
{
    Q_UNUSED(previous);
    if (!current.isValid()) {
        m_removeButton->setEnabled(false);
        emit currentSiteChanged(-1);
        return;
    }

    const bool isSiteItem = m_model->isSiteIndex(current);
    m_removeButton->setEnabled(isSiteItem);
    if (isSiteItem) {
        emit currentSiteChanged(current.row());
    }
}

void SiteListWidget::showContextMenu(const QPoint& position)
{
    if (!m_listView) {
        return;
    }

    QMenu menu(this);
    QAction* addAction = menu.addAction(tr("New Site"));
    QAction* manageUpstreamsAction = menu.addAction(tr("Manage Upstreams"));
    QAction* removeAction = menu.addAction(tr("Delete Site"));
    const QModelIndex currentIndex = m_listView->currentIndex();
    removeAction->setEnabled(m_model && m_model->isSiteIndex(currentIndex));

    QAction* chosenAction = menu.exec(m_listView->viewport()->mapToGlobal(position));
    if (chosenAction == addAction) {
        emit addSiteRequested();
    } else if (chosenAction == manageUpstreamsAction) {
        emit manageUpstreamsRequested();
    } else if (chosenAction == removeAction) {
        emit removeSiteRequested(m_model->siteIndexForModelIndex(currentIndex));
    }
}

}  // namespace nxt
