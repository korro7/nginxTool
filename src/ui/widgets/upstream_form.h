#pragma once

#include "../../core/model/upstream_block.h"

#include <QWidget>

QT_BEGIN_NAMESPACE
class QComboBox;
class QLineEdit;
class QPlainTextEdit;
QT_END_NAMESPACE

namespace nxt {

class UpstreamForm : public QWidget {
    Q_OBJECT
public:
    explicit UpstreamForm(QWidget* parent = nullptr);

    void setUpstream(const UpstreamBlock& upstream);
    UpstreamBlock upstream() const;

signals:
    void upstreamEdited();

private:
    QString serverStateToString(UpstreamServer::State state) const;
    UpstreamServer::State stringToServerState(const QString& text) const;
    void emitEdited();

    QLineEdit* m_nameEdit = nullptr;
    QComboBox* m_algorithmCombo = nullptr;
    QPlainTextEdit* m_serversEdit = nullptr;
    bool m_isUpdating = false;
};

}  // namespace nxt
