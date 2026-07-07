#pragma once

#include <QAbstractItemModel>
#include <QStringList>

namespace nxt {

class SiteListModel : public QAbstractItemModel {
    Q_OBJECT
public:
    explicit SiteListModel(QObject* parent = nullptr);

    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QModelIndex index(int row, int column, const QModelIndex& parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex& child) const override;
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex& index) const override;

    void setItems(const QStringList& siteNames, const QStringList& upstreamNames);
    void updateSiteName(int index, const QString& name);
    bool isCategoryIndex(const QModelIndex& index) const;
    bool isSiteIndex(const QModelIndex& index) const;
    bool isUpstreamIndex(const QModelIndex& index) const;
    QModelIndex siteModelIndex(int index) const;
    int siteIndexForModelIndex(const QModelIndex& index) const;

private:
    enum class Group {
        Sites = 0,
        Upstreams = 1
    };

    static quintptr groupId(Group group);
    static bool isChildIndex(const QModelIndex& index);
    static Group groupForIndex(const QModelIndex& index);

    QStringList m_siteNames;
    QStringList m_upstreamNames;
};

}  // namespace nxt
