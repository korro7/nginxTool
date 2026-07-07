#include "monitor_chart.h"

#include <QPainter>
#include <QPainterPath>
#include <QPaintEvent>

namespace nxt {

MonitorChart::MonitorChart(QWidget* parent)
    : QWidget(parent)
{
    setMinimumHeight(240);
}

void MonitorChart::setRecords(const QVector<MonitorRecord>& records)
{
    m_records = records;
    update();
}

void MonitorChart::setEmptyMessage(const QString& message)
{
    m_emptyMessage = message;
    update();
}

void MonitorChart::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.fillRect(rect(), QColor(QStringLiteral("#111827")));

    const QRect chartRect = rect().adjusted(20, 20, -20, -30);
    painter.setPen(QColor(QStringLiteral("#334155")));
    painter.drawRoundedRect(chartRect, 10, 10);

    if (m_records.isEmpty()) {
        painter.setPen(QColor(QStringLiteral("#93c5fd")));
        painter.drawText(chartRect, Qt::AlignCenter,
                         m_emptyMessage.isEmpty() ? tr("No monitor history yet.") : m_emptyMessage);
        return;
    }

    int maxRequests = 0;
    int maxConnections = 0;
    for (const MonitorRecord& record : m_records) {
        maxRequests = qMax(maxRequests, record.requests);
        maxConnections = qMax(maxConnections, record.activeConnections);
    }

    const int safeMaxRequests = qMax(1, maxRequests);
    const int safeMaxConnections = qMax(1, maxConnections);
    const int count = m_records.size();
    const qreal stepX = count > 1 ? static_cast<qreal>(chartRect.width()) / (count - 1) : 0.0;

    QPainterPath requestsPath;
    QPainterPath connectionsPath;
    for (int index = 0; index < count; ++index) {
        const auto& record = m_records.at(index);
        const qreal x = chartRect.left() + stepX * index;
        const qreal requestY = chartRect.bottom() - (static_cast<qreal>(record.requests) / safeMaxRequests) * chartRect.height();
        const qreal connectionY = chartRect.bottom() - (static_cast<qreal>(record.activeConnections) / safeMaxConnections) * chartRect.height();

        if (index == 0) {
            requestsPath.moveTo(x, requestY);
            connectionsPath.moveTo(x, connectionY);
        } else {
            requestsPath.lineTo(x, requestY);
            connectionsPath.lineTo(x, connectionY);
        }
    }

    painter.setPen(QPen(QColor(QStringLiteral("#38bdf8")), 2));
    painter.drawPath(requestsPath);
    painter.setPen(QPen(QColor(QStringLiteral("#22c55e")), 2));
    painter.drawPath(connectionsPath);

    painter.setPen(QColor(QStringLiteral("#94a3b8")));
    painter.drawText(QRect(chartRect.left(), rect().bottom() - 24, rect().width() / 2, 20),
                     Qt::AlignLeft | Qt::AlignVCenter,
                     tr("Requests"));
    painter.drawText(QRect(chartRect.center().x(), rect().bottom() - 24, rect().width() / 2 - 20, 20),
                     Qt::AlignLeft | Qt::AlignVCenter,
                     tr("Active Connections"));
}

}  // namespace nxt
