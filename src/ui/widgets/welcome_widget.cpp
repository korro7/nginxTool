#include "welcome_widget.h"

#include <QApplication>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QStyle>
#include <QVBoxLayout>

namespace nxt {

namespace {

QWidget* createFeatureCard(QWidget* parent,
                           const QString& index,
                           const QString& title,
                           const QString& description)
{
    auto* card = new QWidget(parent);
    card->setObjectName(QStringLiteral("welcomeFeatureCard"));
    auto* layout = new QVBoxLayout(card);
    layout->setContentsMargins(20, 18, 20, 18);
    layout->setSpacing(8);

    auto* indexLabel = new QLabel(index, card);
    indexLabel->setObjectName(QStringLiteral("featureIndex"));
    auto* titleLabel = new QLabel(title, card);
    titleLabel->setObjectName(QStringLiteral("featureTitle"));
    auto* descriptionLabel = new QLabel(description, card);
    descriptionLabel->setObjectName(QStringLiteral("featureDescription"));
    descriptionLabel->setWordWrap(true);

    layout->addWidget(indexLabel, 0, Qt::AlignLeft);
    layout->addWidget(titleLabel);
    layout->addWidget(descriptionLabel);
    layout->addStretch();
    return card;
}

}  // namespace

WelcomeWidget::WelcomeWidget(QWidget* parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("welcomePage"));
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(52, 42, 52, 42);
    root->setSpacing(28);

    auto* topBar = new QHBoxLayout();
    auto* brand = new QLabel(tr("NGINX CONTROL / DESKTOP"), this);
    brand->setObjectName(QStringLiteral("appBadge"));
    auto* releaseTag = new QLabel(tr("DESKTOP RELEASE"), this);
    releaseTag->setObjectName(QStringLiteral("releaseTag"));
    releaseTag->setProperty("severity", QStringLiteral("success"));
    topBar->addWidget(brand, 0, Qt::AlignLeft);
    topBar->addStretch();
    topBar->addWidget(releaseTag, 0, Qt::AlignRight);
    root->addLayout(topBar);

    auto* hero = new QWidget(this);
    hero->setObjectName(QStringLiteral("welcomeHero"));
    auto* heroLayout = new QHBoxLayout(hero);
    heroLayout->setContentsMargins(36, 34, 36, 34);
    heroLayout->setSpacing(36);

    auto* copyLayout = new QVBoxLayout();
    copyLayout->setSpacing(12);
    auto* eyebrow = new QLabel(tr("CONFIGURE / VALIDATE / OBSERVE / DEPLOY"), hero);
    eyebrow->setObjectName(QStringLiteral("welcomeEyebrow"));
    auto* title = new QLabel(tr("Nginx operations,\nwithout the command-line fog."), hero);
    title->setObjectName(QStringLiteral("welcomeTitle"));
    auto* subtitle = new QLabel(
        tr("Manage local and remote Nginx environments from one focused control surface. "
           "Every important action stays visible, testable, and reversible."),
        hero);
    subtitle->setObjectName(QStringLiteral("welcomeSubtitle"));
    subtitle->setWordWrap(true);
    subtitle->setMaximumWidth(660);

    auto* actions = new QHBoxLayout();
    actions->setSpacing(12);
    auto* enterButton = new QPushButton(tr("Enter Workspace"), hero);
    enterButton->setObjectName(QStringLiteral("welcomePrimaryButton"));
    enterButton->setProperty("variant", QStringLiteral("primary"));
    enterButton->setIcon(qApp->style()->standardIcon(QStyle::SP_ArrowForward));
    auto* remoteButton = new QPushButton(tr("Add Remote"), hero);
    remoteButton->setProperty("variant", QStringLiteral("secondary"));
    remoteButton->setIcon(qApp->style()->standardIcon(QStyle::SP_ComputerIcon));
    auto* importButton = new QPushButton(tr("Import Config"), hero);
    importButton->setProperty("variant", QStringLiteral("secondary"));
    importButton->setIcon(qApp->style()->standardIcon(QStyle::SP_DialogOpenButton));
    actions->addWidget(enterButton);
    actions->addWidget(remoteButton);
    actions->addWidget(importButton);
    actions->addStretch();

    copyLayout->addWidget(eyebrow);
    copyLayout->addWidget(title);
    copyLayout->addWidget(subtitle);
    copyLayout->addSpacing(8);
    copyLayout->addLayout(actions);
    heroLayout->addLayout(copyLayout, 3);

    auto* signalPanel = new QWidget(hero);
    signalPanel->setObjectName(QStringLiteral("signalPanel"));
    auto* signalLayout = new QVBoxLayout(signalPanel);
    signalLayout->setContentsMargins(24, 24, 24, 24);
    signalLayout->setSpacing(12);
    auto* signalCaption = new QLabel(tr("SYSTEM POSTURE"), signalPanel);
    signalCaption->setObjectName(QStringLiteral("statusCardCaption"));
    auto* signalValue = new QLabel(tr("Ready for control"), signalPanel);
    signalValue->setObjectName(QStringLiteral("signalValue"));
    auto* localStatus = new QLabel(tr("Local runtime discovery"), signalPanel);
    localStatus->setObjectName(QStringLiteral("statusPill"));
    localStatus->setProperty("severity", QStringLiteral("success"));
    auto* remoteStatus = new QLabel(tr("SSH remote management"), signalPanel);
    remoteStatus->setObjectName(QStringLiteral("statusPill"));
    remoteStatus->setProperty("severity", QStringLiteral("info"));
    auto* packageStatus = new QLabel(tr("Qt runtime bundled"), signalPanel);
    packageStatus->setObjectName(QStringLiteral("statusPill"));
    packageStatus->setProperty("severity", QStringLiteral("success"));
    signalLayout->addWidget(signalCaption);
    signalLayout->addWidget(signalValue);
    signalLayout->addSpacing(8);
    signalLayout->addWidget(localStatus);
    signalLayout->addWidget(remoteStatus);
    signalLayout->addWidget(packageStatus);
    signalLayout->addStretch();
    heroLayout->addWidget(signalPanel, 1);
    root->addWidget(hero, 3);

    auto* features = new QGridLayout();
    features->setHorizontalSpacing(16);
    features->setVerticalSpacing(16);
    features->addWidget(createFeatureCard(this, QStringLiteral("01"), tr("Configuration Studio"),
                                          tr("Edit server blocks, locations, upstreams, and TLS settings.")), 0, 0);
    features->addWidget(createFeatureCard(this, QStringLiteral("02"), tr("Safe Operations"),
                                          tr("Test configuration before reload and keep recoverable backups.")), 0, 1);
    features->addWidget(createFeatureCard(this, QStringLiteral("03"), tr("Live Observability"),
                                          tr("Inspect runtime status, traffic history, and operational logs.")), 0, 2);
    features->addWidget(createFeatureCard(this, QStringLiteral("04"), tr("Remote Rollout"),
                                          tr("Connect over SSH and deploy to selected Nginx targets.")), 0, 3);
    root->addLayout(features, 2);

    connect(enterButton, &QPushButton::clicked, this, &WelcomeWidget::workspaceRequested);
    connect(remoteButton, &QPushButton::clicked, this, &WelcomeWidget::remoteConnectionRequested);
    connect(importButton, &QPushButton::clicked, this, &WelcomeWidget::importConfigRequested);
}

}  // namespace nxt
