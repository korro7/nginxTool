#include "site_list_model.h"

#include <QFont>

namespace nxt {

namespace {

constexpr int kTopLevelGroupCount = 2;

}

SiteListModel::SiteListModel(QObject* parent)
    : QAbstractItemModel(parent)
{
}

int SiteListModel::columnCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    return 1;
}

QModelIndex SiteListModel::index(int row, int column, const QModelIndex& parent) const
{
    if (column != 0 || row < 0) {
        return {};
    }

    if (!parent.isValid()) {
        if (row >= kTopLevelGroupCount) {
            return {};
        }
        return createIndex(row, column);
    }

    if (isChildIndex(parent)) {
        return {};
    }

    const Group group = groupForIndex(parent);
    const int childCount = group == Group::Sites ? m_siteNames.size() : m_upstreamNames.size();
    if (row >= childCount) {
        return {};
    }

    return createIndex(row, column, groupId(group));
}

QModelIndex SiteListModel::parent(const QModelIndex& child) const
{
    if (!child.isValid() || !isChildIndex(child)) {
        return {};
    }

    const Group group = groupForIndex(child);
    return createIndex(group == Group::Sites ? 0 : 1, 0);
}

int SiteListModel::rowCount(const QModelIndex& parent) const
{
    if (parent.column() > 0) {
        return 0;
    }

    if (!parent.isValid()) {
        return kTopLevelGroupCount;
    }

    if (isChildIndex(parent)) {
        return 0;
    }

    return groupForIndex(parent) == Group::Sites ? m_siteNames.size() : m_upstreamNames.size();
}

QVariant SiteListModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid()) {
        return {};
    }

    if (role == Qt::DisplayRole) {
        if (!isChildIndex(index)) {
            return groupForIndex(index) == Group::Sites ? tr("Sites") : tr("Upstreams");
        }

        const QStringList& items = groupForIndex(index) == Group::Sites ? m_siteNames : m_upstreamNames;
        if (index.row() < 0 || index.row() >= items.size()) {
            return {};
        }
        return items.at(index.row());
    }

    if (role == Qt::FontRole && !isChildIndex(index)) {
        QFont font;
        font.setBold(true);
        return font;
    }

    return {};
}

Qt::ItemFlags SiteListModel::flags(const QModelIndex& index) const
{
    if (!index.isValid()) {
        return Qt::NoItemFlags;
    }

    if (!isChildIndex(index)) {
        return Qt::ItemIsEnabled;
    }

    return Qt::ItemIsEnabled | Qt::ItemIsSelectable;
}

void SiteListModel::setItems(const QStringList& siteNames, const QStringList& upstreamNames)
{
    beginResetModel();
    m_siteNames = siteNames;
    m_upstreamNames = upstreamNames;
    endResetModel();
}

void SiteListModel::updateSiteName(int index, const QString& name)
{
    if (index < 0 || index >= m_siteNames.size()) {
        return;
    }

    m_siteNames[index] = name;
    const QModelIndex modelIndex = siteModelIndex(index);
    emit dataChanged(modelIndex, modelIndex, {Qt::DisplayRole});
}

bool SiteListModel::isCategoryIndex(const QModelIndex& index) const
{
    return index.isValid() && !isChildIndex(index);
}

bool SiteListModel::isSiteIndex(const QModelIndex& index) const
{
    return index.isValid() && isChildIndex(index) && groupForIndex(index) == Group::Sites;
}

bool SiteListModel::isUpstreamIndex(const QModelIndex& index) const
{
    return index.isValid() && isChildIndex(index) && groupForIndex(index) == Group::Upstreams;
}

QModelIndex SiteListModel::siteModelIndex(int index) const
{
    if (index < 0 || index >= m_siteNames.size()) {
        return {};
    }

    return createIndex(index, 0, groupId(Group::Sites));
}

int SiteListModel::siteIndexForModelIndex(const QModelIndex& index) const
{
    return isSiteIndex(index) ? index.row() : -1;
}

quintptr SiteListModel::groupId(Group group)
{
    return static_cast<quintptr>(static_cast<int>(group) + 1);
}

bool SiteListModel::isChildIndex(const QModelIndex& index)
{
    return index.internalId() != 0;
}

SiteListModel::Group SiteListModel::groupForIndex(const QModelIndex& index)
{
    if (isChildIndex(index)) {
        return index.internalId() == groupId(Group::Sites) ? Group::Sites : Group::Upstreams;
    }

    return index.row() == 0 ? Group::Sites : Group::Upstreams;
}

}  // namespace nxt
