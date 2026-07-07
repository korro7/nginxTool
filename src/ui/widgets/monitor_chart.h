#pragma once

#include "../../core/monitor/monitor_history.h"

#include <QWidget>

namespace nxt {

class MonitorChart : public QWidget {
    Q_OBJECT
public:
    explicit MonitorChart(QWidget* parent = nullptr);

    void setRecords(const QVector<MonitorRecord>& records);
    void setEmptyMessage(const QString& message);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    QVector<MonitorRecord> m_records;
    QString m_emptyMessage;
};

}  // namespace nxt
