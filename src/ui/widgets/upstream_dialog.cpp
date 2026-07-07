#include "upstream_dialog.h"

#include "upstream_form.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QSignalBlocker>
#include <QVBoxLayout>

namespace nxt {

UpstreamDialog::UpstreamDialog(QWidget* parent)
    : QDialog(parent)
{
    buildUi();
    setWindowTitle(tr("Manage Upstreams"));
    resize(900, 560);
}

void UpstreamDialog::setUpstreams(const QVector<UpstreamBlock>& upstreams)
{
    m_upstreams = upstreams;
    refreshList(m_upstreams.isEmpty() ? -1 : 0);
}

QVector<UpstreamBlock> UpstreamDialog::upstreams() const
{
    return m_upstreams;
}

void UpstreamDialog::buildUi()
{
    auto* rootLayout = new QVBoxLayout(this);
    auto* contentLayout = new QHBoxLayout();

    auto* leftLayout = new QVBoxLayout();
    auto* buttonsLayout = new QHBoxLayout();
    m_addButton = new QPushButton(tr("Add"), this);
    m_removeButton = new QPushButton(tr("Remove"), this);
    buttonsLayout->addWidget(m_addButton);
    buttonsLayout->addWidget(m_removeButton);
    buttonsLayout->addStretch();

    m_listWidget = new QListWidget(this);
    leftLayout->addLayout(buttonsLayout);
    leftLayout->addWidget(m_listWidget, 1);

    auto* rightLayout = new QVBoxLayout();
    m_upstreamForm = new UpstreamForm(this);
    rightLayout->addWidget(m_upstreamForm, 1);

    contentLayout->addLayout(leftLayout, 1);
    contentLayout->addLayout(rightLayout, 2);
    rootLayout->addLayout(contentLayout, 1);

    auto* footerLayout = new QHBoxLayout();
    footerLayout->addStretch();
    m_saveButton = new QPushButton(tr("Save Upstreams"), this);
    footerLayout->addWidget(m_saveButton);
    rootLayout->addLayout(footerLayout);

    connect(m_addButton, &QPushButton::clicked, this, &UpstreamDialog::addUpstream);
    connect(m_removeButton, &QPushButton::clicked, this, &UpstreamDialog::removeUpstream);
    connect(m_listWidget, &QListWidget::currentRowChanged, this, &UpstreamDialog::selectUpstream);
    connect(m_upstreamForm, &UpstreamForm::upstreamEdited, this, &UpstreamDialog::updateCurrentUpstream);
    connect(m_saveButton, &QPushButton::clicked, this, [this]() {
        updateCurrentUpstream();
        emit saveRequested(m_upstreams);
    });
}

void UpstreamDialog::refreshList(int selectedIndex)
{
    const QSignalBlocker blocker(m_listWidget);
    m_listWidget->clear();
    for (const UpstreamBlock& upstream : m_upstreams) {
        m_listWidget->addItem(upstream.name.isEmpty() ? tr("Unnamed upstream") : upstream.name);
    }

    if (m_upstreams.isEmpty()) {
        m_currentIndex = -1;
        return;
    }

    const int index = (selectedIndex >= 0 && selectedIndex < m_upstreams.size()) ? selectedIndex : 0;
    m_listWidget->setCurrentRow(index);
    selectUpstream(index);
}

void UpstreamDialog::selectUpstream(int index)
{
    if (index < 0 || index >= m_upstreams.size()) {
        m_currentIndex = -1;
        return;
    }

    m_currentIndex = index;
    loadEditor(m_upstreams.at(index));
}

void UpstreamDialog::updateCurrentUpstream()
{
    if (m_isUpdating || m_currentIndex < 0 || m_currentIndex >= m_upstreams.size()) {
        return;
    }

    m_upstreams[m_currentIndex] = currentEditorValue();
    if (auto* item = m_listWidget->item(m_currentIndex)) {
        item->setText(m_upstreams[m_currentIndex].name.isEmpty()
            ? tr("Unnamed upstream")
            : m_upstreams[m_currentIndex].name);
    }
}

void UpstreamDialog::addUpstream()
{
    UpstreamBlock upstream;
    upstream.name = tr("upstream_%1").arg(m_upstreams.size() + 1);
    m_upstreams.append(upstream);
    refreshList(m_upstreams.size() - 1);
}

void UpstreamDialog::removeUpstream()
{
    if (m_currentIndex < 0 || m_currentIndex >= m_upstreams.size()) {
        return;
    }

    m_upstreams.removeAt(m_currentIndex);
    refreshList(qMin(m_currentIndex, m_upstreams.size() - 1));
}

UpstreamBlock UpstreamDialog::currentEditorValue() const
{
    return m_upstreamForm ? m_upstreamForm->upstream() : UpstreamBlock{};
}

void UpstreamDialog::loadEditor(const UpstreamBlock& upstream)
{
    m_isUpdating = true;
    if (m_upstreamForm) {
        m_upstreamForm->setUpstream(upstream);
    }
    m_isUpdating = false;
}

}  // namespace nxt
