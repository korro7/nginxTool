#pragma once

#include "../../core/model/location_block.h"

#include <QWidget>

QT_BEGIN_NAMESPACE
class QCheckBox;
class QComboBox;
class QLineEdit;
class QPlainTextEdit;
class QSpinBox;
class QStackedWidget;
QT_END_NAMESPACE

namespace nxt {

class LocationForm : public QWidget {
    Q_OBJECT
public:
    explicit LocationForm(QWidget* parent = nullptr);

    void setLocation(const LocationBlock& location);
    LocationBlock location() const;
    void clear();

signals:
    void locationChanged();

private:
    void buildUi();
    void connectEditors();
    void syncTypePages();

    QComboBox* m_typeCombo = nullptr;
    QComboBox* m_modifierCombo = nullptr;
    QLineEdit* m_pathEdit = nullptr;
    QStackedWidget* m_stack = nullptr;

    QLineEdit* m_proxyPassEdit = nullptr;
    QCheckBox* m_websocketCheck = nullptr;
    QSpinBox* m_timeoutSpin = nullptr;

    QLineEdit* m_rootEdit = nullptr;
    QLineEdit* m_indexEdit = nullptr;
    QCheckBox* m_autoindexCheck = nullptr;

    QSpinBox* m_redirectCodeSpin = nullptr;
    QLineEdit* m_redirectTargetEdit = nullptr;

    QLineEdit* m_upstreamNameEdit = nullptr;

    QPlainTextEdit* m_customEdit = nullptr;
    bool m_isUpdating = false;
};

}  // namespace nxt
