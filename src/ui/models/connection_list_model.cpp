#include "connection_list_model.h"

namespace nxt {

ConnectionListModel::ConnectionListModel(QObject* parent)
    : QAbstractListModel(parent)
{
}

int ConnectionListModel::rowCount(const QModelIndex& parent) const
{
    if (parent.isValid()) {
        return 0;
    }

    return m_names.size();
}

QVariant ConnectionListModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_names.size()) {
        return {};
    }

    if (role == Qt::DisplayRole) {
        return m_names.at(index.row());
    }

    return {};
}

void ConnectionListModel::setConnectionNames(const QStringList& names)
{
    beginResetModel();
    m_names = names;
    endResetModel();
}

}  // namespace nxt
