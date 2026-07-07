#include "location_form.h"

#include <QCheckBox>
#include <QComboBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QSpinBox>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QWidget>

namespace nxt {

LocationForm::LocationForm(QWidget* parent)
    : QWidget(parent)
{
    buildUi();
    connectEditors();
    clear();
}

void LocationForm::setLocation(const LocationBlock& location)
{
    m_isUpdating = true;

    m_typeCombo->setCurrentIndex(static_cast<int>(location.type));
    m_modifierCombo->setCurrentText(location.matchModifier);
    m_pathEdit->setText(location.path);
    m_proxyPassEdit->setText(location.proxyPass);
    m_websocketCheck->setChecked(location.websocket);
    m_timeoutSpin->setValue(location.connectTimeout);
    m_rootEdit->setText(location.root);
    m_indexEdit->setText(location.index);
    m_autoindexCheck->setChecked(location.autoindex);
    m_redirectCodeSpin->setValue(location.redirectCode);
    m_redirectTargetEdit->setText(location.redirectTarget);
    m_upstreamNameEdit->setText(location.upstreamName);
    m_customEdit->setPlainText(location.customDirectives.join(QStringLiteral("\n")));

    syncTypePages();
    m_isUpdating = false;
}

LocationBlock LocationForm::location() const
{
    LocationBlock block;
    block.type = static_cast<LocationBlock::Type>(m_typeCombo->currentIndex());
    block.matchModifier = m_modifierCombo->currentText().trimmed();
    block.path = m_pathEdit->text().trimmed().isEmpty() ? QStringLiteral("/") : m_pathEdit->text().trimmed();
    block.proxyPass = m_proxyPassEdit->text().trimmed();
    block.websocket = m_websocketCheck->isChecked();
    block.connectTimeout = m_timeoutSpin->value();
    block.root = m_rootEdit->text().trimmed();
    block.index = m_indexEdit->text().trimmed().isEmpty() ? QStringLiteral("index.html") : m_indexEdit->text().trimmed();
    block.autoindex = m_autoindexCheck->isChecked();
    block.redirectCode = m_redirectCodeSpin->value();
    block.redirectTarget = m_redirectTargetEdit->text().trimmed();
    block.upstreamName = m_upstreamNameEdit->text().trimmed();
    block.customDirectives = m_customEdit->toPlainText().split('\n', QString::SkipEmptyParts);
    return block;
}

void LocationForm::clear()
{
    LocationBlock empty;
    empty.path = QStringLiteral("/");
    empty.connectTimeout = 60;
    empty.index = QStringLiteral("index.html");
    empty.redirectCode = 301;
    setLocation(empty);
}

void LocationForm::buildUi()
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    auto* baseForm = new QFormLayout();
    m_typeCombo = new QComboBox(this);
    m_typeCombo->addItems({tr("Reverse Proxy"), tr("Static File"), tr("Redirect"), tr("Upstream Reference"), tr("Custom")});
    baseForm->addRow(tr("Type"), m_typeCombo);

    m_modifierCombo = new QComboBox(this);
    m_modifierCombo->setEditable(true);
    m_modifierCombo->addItems({QString(), QStringLiteral("="), QStringLiteral("~"), QStringLiteral("~*"), QStringLiteral("^~")});
    baseForm->addRow(tr("Match modifier"), m_modifierCombo);

    m_pathEdit = new QLineEdit(this);
    m_pathEdit->setPlaceholderText(tr("/api/"));
    baseForm->addRow(tr("Path"), m_pathEdit);
    layout->addLayout(baseForm);

    m_stack = new QStackedWidget(this);

    auto* proxyPage = new QWidget(this);
    auto* proxyForm = new QFormLayout(proxyPage);
    m_proxyPassEdit = new QLineEdit(proxyPage);
    m_proxyPassEdit->setPlaceholderText(tr("http://127.0.0.1:8080"));
    proxyForm->addRow(tr("proxy_pass"), m_proxyPassEdit);
    m_websocketCheck = new QCheckBox(tr("Enable websocket headers"), proxyPage);
    proxyForm->addRow(QString(), m_websocketCheck);
    m_timeoutSpin = new QSpinBox(proxyPage);
    m_timeoutSpin->setRange(1, 600);
    proxyForm->addRow(tr("Connect timeout (s)"), m_timeoutSpin);
    m_stack->addWidget(proxyPage);

    auto* staticPage = new QWidget(this);
    auto* staticForm = new QFormLayout(staticPage);
    m_rootEdit = new QLineEdit(staticPage);
    m_indexEdit = new QLineEdit(staticPage);
    m_autoindexCheck = new QCheckBox(tr("Enable autoindex"), staticPage);
    staticForm->addRow(tr("root"), m_rootEdit);
    staticForm->addRow(tr("index"), m_indexEdit);
    staticForm->addRow(QString(), m_autoindexCheck);
    m_stack->addWidget(staticPage);

    auto* redirectPage = new QWidget(this);
    auto* redirectForm = new QFormLayout(redirectPage);
    m_redirectCodeSpin = new QSpinBox(redirectPage);
    m_redirectCodeSpin->setRange(300, 399);
    m_redirectTargetEdit = new QLineEdit(redirectPage);
    redirectForm->addRow(tr("Return code"), m_redirectCodeSpin);
    redirectForm->addRow(tr("Target"), m_redirectTargetEdit);
    m_stack->addWidget(redirectPage);

    auto* upstreamPage = new QWidget(this);
    auto* upstreamForm = new QFormLayout(upstreamPage);
    m_upstreamNameEdit = new QLineEdit(upstreamPage);
    upstreamForm->addRow(tr("Upstream name"), m_upstreamNameEdit);
    m_stack->addWidget(upstreamPage);

    auto* customPage = new QWidget(this);
    auto* customLayout = new QVBoxLayout(customPage);
    customLayout->setContentsMargins(0, 0, 0, 0);
    customLayout->addWidget(new QLabel(tr("Custom directives"), customPage));
    m_customEdit = new QPlainTextEdit(customPage);
    customLayout->addWidget(m_customEdit);
    m_stack->addWidget(customPage);

    layout->addWidget(m_stack);
}

void LocationForm::connectEditors()
{
    auto emitChanged = [this]() {
        if (!m_isUpdating) {
            emit locationChanged();
        }
    };

    connect(m_typeCombo, qOverload<int>(&QComboBox::currentIndexChanged), this, [this]() {
        syncTypePages();
        if (!m_isUpdating) {
            emit locationChanged();
        }
    });
    connect(m_modifierCombo->lineEdit(), &QLineEdit::textChanged, this, emitChanged);
    connect(m_pathEdit, &QLineEdit::textChanged, this, emitChanged);
    connect(m_proxyPassEdit, &QLineEdit::textChanged, this, emitChanged);
    connect(m_websocketCheck, &QCheckBox::toggled, this, emitChanged);
    connect(m_timeoutSpin, qOverload<int>(&QSpinBox::valueChanged), this, emitChanged);
    connect(m_rootEdit, &QLineEdit::textChanged, this, emitChanged);
    connect(m_indexEdit, &QLineEdit::textChanged, this, emitChanged);
    connect(m_autoindexCheck, &QCheckBox::toggled, this, emitChanged);
    connect(m_redirectCodeSpin, qOverload<int>(&QSpinBox::valueChanged), this, emitChanged);
    connect(m_redirectTargetEdit, &QLineEdit::textChanged, this, emitChanged);
    connect(m_upstreamNameEdit, &QLineEdit::textChanged, this, emitChanged);
    connect(m_customEdit, &QPlainTextEdit::textChanged, this, emitChanged);
}

void LocationForm::syncTypePages()
{
    m_stack->setCurrentIndex(m_typeCombo->currentIndex());
}

}  // namespace nxt
