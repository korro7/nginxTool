#include "upstream_form.h"

#include <QComboBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QVBoxLayout>

namespace nxt {

UpstreamForm::UpstreamForm(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    auto* formLayout = new QFormLayout();
    m_nameEdit = new QLineEdit(this);
    m_algorithmCombo = new QComboBox(this);
    m_algorithmCombo->addItems({QString(), QStringLiteral("least_conn"), QStringLiteral("ip_hash")});
    formLayout->addRow(tr("Upstream name"), m_nameEdit);
    formLayout->addRow(tr("Algorithm"), m_algorithmCombo);
    layout->addLayout(formLayout);

    layout->addWidget(new QLabel(tr("Servers (one per line: address weight max_fails fail_timeout state)"), this));
    m_serversEdit = new QPlainTextEdit(this);
    m_serversEdit->setPlaceholderText(tr("10.0.0.1:8080 1 1 10 active"));
    layout->addWidget(m_serversEdit, 1);

    connect(m_nameEdit, &QLineEdit::textChanged, this, &UpstreamForm::emitEdited);
    connect(m_algorithmCombo, &QComboBox::currentTextChanged, this, &UpstreamForm::emitEdited);
    connect(m_serversEdit, &QPlainTextEdit::textChanged, this, &UpstreamForm::emitEdited);
}

void UpstreamForm::setUpstream(const UpstreamBlock& upstream)
{
    m_isUpdating = true;
    m_nameEdit->setText(upstream.name);
    m_algorithmCombo->setCurrentText(upstream.algorithm);

    QStringList lines;
    for (const UpstreamServer& server : upstream.servers) {
        lines << QStringLiteral("%1 %2 %3 %4 %5")
                     .arg(server.address)
                     .arg(server.weight)
                     .arg(server.maxFails)
                     .arg(server.failTimeout)
                     .arg(serverStateToString(server.state));
    }
    m_serversEdit->setPlainText(lines.join('\n'));
    m_isUpdating = false;
}

UpstreamBlock UpstreamForm::upstream() const
{
    UpstreamBlock result;
    result.name = m_nameEdit->text().trimmed();
    result.algorithm = m_algorithmCombo->currentText().trimmed();

    const QStringList lines = m_serversEdit->toPlainText().split('\n', QString::SkipEmptyParts);
    for (const QString& line : lines) {
        const QStringList parts = line.simplified().split(' ', QString::SkipEmptyParts);
        if (parts.isEmpty()) {
            continue;
        }

        UpstreamServer server;
        server.address = parts.value(0);
        server.weight = parts.value(1, QStringLiteral("1")).toInt();
        server.maxFails = parts.value(2, QStringLiteral("1")).toInt();
        server.failTimeout = parts.value(3, QStringLiteral("10")).toInt();
        server.state = stringToServerState(parts.value(4, QStringLiteral("active")));
        result.servers.append(server);
    }

    return result;
}

QString UpstreamForm::serverStateToString(UpstreamServer::State state) const
{
    switch (state) {
    case UpstreamServer::State::Backup:
        return QStringLiteral("backup");
    case UpstreamServer::State::Down:
        return QStringLiteral("down");
    case UpstreamServer::State::Active:
    default:
        return QStringLiteral("active");
    }
}

UpstreamServer::State UpstreamForm::stringToServerState(const QString& text) const
{
    if (text.compare(QStringLiteral("backup"), Qt::CaseInsensitive) == 0) {
        return UpstreamServer::State::Backup;
    }
    if (text.compare(QStringLiteral("down"), Qt::CaseInsensitive) == 0) {
        return UpstreamServer::State::Down;
    }
    return UpstreamServer::State::Active;
}

void UpstreamForm::emitEdited()
{
    if (m_isUpdating) {
        return;
    }

    emit upstreamEdited();
}

}  // namespace nxt
