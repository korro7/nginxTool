#pragma once

#include <QAbstractListModel>
#include <QStringList>

namespace nxt {

class ConnectionListModel : public QAbstractListModel {
    Q_OBJECT
public:
    explicit ConnectionListModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;

    void setConnectionNames(const QStringList& names);

private:
    QStringList m_names;
};

}  // namespace nxt
