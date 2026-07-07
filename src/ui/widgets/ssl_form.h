#pragma once

#include "../../core/model/server_block.h"

#include <QWidget>

QT_BEGIN_NAMESPACE
class QCheckBox;
class QLineEdit;
class QPushButton;
class QLabel;
QT_END_NAMESPACE

namespace nxt {

class SslForm : public QWidget {
    Q_OBJECT
public:
    explicit SslForm(QWidget* parent = nullptr);

    void setSslConfig(bool enabled, const SslConfig& ssl);
    void applyTo(ServerBlock& block) const;

signals:
    void sslEdited();

private:
    void emitEdited();
    void generateSelfSignedCertificate();

    QCheckBox* m_enabledCheck = nullptr;
    QLineEdit* m_certificateEdit = nullptr;
    QLineEdit* m_keyEdit = nullptr;
    QLineEdit* m_protocolsEdit = nullptr;
    QLineEdit* m_ciphersEdit = nullptr;
    QLabel* m_statusLabel = nullptr;
    QPushButton* m_generateButton = nullptr;
    bool m_isUpdating = false;
};

}  // namespace nxt
