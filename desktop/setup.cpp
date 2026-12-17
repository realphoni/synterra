#include "appearance.h"
#include <QApplication>
#include <QCheckBox>
#include <QFile>
#include <QFileInfo>
#include <QLabel>
#include <QMessageBox>
#include <QProcess>
#include <QPushButton>
#include <QRadioButton>
#include <QStandardPaths>
#include <QTimer>
#include <QVBoxLayout>
#include <QWizard>
#include <QWizardPage>
#include <QtTest>

namespace Setup {
// Account providers are separate from privileged disk setup. A future PT
// provider links an existing local user after external-browser authentication.
struct AccountProvider {
    QString id, label, description;
    bool available;
};
const AccountProvider local{"local", "Local administrator",
    "Create your username and password in the installation terminal. This account signs in to your desktop and approves administrator actions.", true};
const AccountProvider pt{"pt-accounts", "PT Account", {}, false};
struct Checks {
    bool live, terminal, backend, payload, recovery;
    bool ready() const { return live && terminal && backend && payload; }
};
Checks inspect() {
    return {QFileInfo::exists("/run/archiso"), QFileInfo::exists("/usr/bin/konsole"),
        QFileInfo("/usr/local/libexec/synterra-tools").isExecutable(),
        QFileInfo::exists("/usr/share/synterra/install-overlay/etc/skel"),
        QFileInfo("/usr/local/libexec/synterra-recover").isExecutable()};
}
QStringList launchArguments(bool repair) {
    return {"--separate", "--hold", "-e", "/usr/bin/sudo",
        repair ? "/usr/local/libexec/synterra-recover" : "/usr/local/libexec/synterra-tools",
        repair ? QString() : "install"};
}
class Requirements : public QWizardPage {
    QLabel *summary;
    bool preview;
    bool ready = false;
public:
    explicit Requirements(bool preview) : preview(preview) {
        setTitle("Check your system"); setSubTitle("Setup checks its environment before opening the disk installer.");
        auto layout = new QVBoxLayout(this); summary=new QLabel; summary->setWordWrap(true); summary->setTextFormat(Qt::PlainText); layout->addWidget(summary); layout->addStretch();
    }
    void initializePage() override {
        auto checks=preview ? Checks{true,true,true,true,true} : inspect();
        ready=checks.ready();
        summary->setText(QString("%1  Synterra live environment\n%2  Installation terminal\n%3  Synterra installation backend\n%4  Desktop payload\n\nConnect to the internet and plug in your computer. Disk space, partitions and the selected drive are reviewed in the installation terminal. Back up files you want to keep.")
            .arg(checks.live?"Ready":"Missing",checks.terminal?"Ready":"Missing",checks.backend?"Ready":"Missing",checks.payload?"Ready":"Missing"));
        emit completeChanged();
    }
    bool isComplete() const override { return ready; }
};
class Review : public QWizardPage {
    QCheckBox *consent;
public:
    explicit Review() {
        setTitle("Ready to open the installer");
        setSubTitle("No disks or accounts have been changed by this window.");
        auto layout=new QVBoxLayout(this);
        auto text=new QLabel("Choose your disk, partitions, timezone and administrator in the terminal. Review its final disk summary before confirming any formatting.\n\nKeep KDE Plasma and the Synterra packages selected. At Archinstall’s completion screen choose Exit, then wait for ‘Synterra installation finished’ before shutting down and removing the ISO.");
        text->setWordWrap(true); layout->addWidget(text);
        consent=new QCheckBox("I have backed up my files and will review the selected disk before formatting."); consent->setObjectName("diskAcknowledgement"); layout->addWidget(consent); layout->addStretch();
        connect(consent,&QCheckBox::toggled,this,&QWizardPage::completeChanged);
    }
    bool isComplete() const override { return consent->isChecked(); }
};
class Wizard : public QWizard {
    bool preview;
    QRadioButton *repair;
public:
    explicit Wizard(bool preview) : preview(preview) {
        setWindowTitle("Synterra Setup"); setWindowIcon(QIcon::fromTheme("synterra")); resize(800,580);
        setWizardStyle(QWizard::ModernStyle);
        setOption(QWizard::NoBackButtonOnStartPage);
        setButtonText(QWizard::FinishButton,"Open installation terminal");
        auto welcome=new QWizardPage; welcome->setTitle("Welcome to Synterra 4.0 Build 3015"); welcome->setSubTitle("Amethyst · A place to make your own.");
        auto first=new QVBoxLayout(welcome);
        auto introduction=new QLabel("Synterra Setup guides you into installing the Synaqua desktop, Synterra Surf and Glass appearance. The disk and account steps use Archinstall, followed by Synterra’s desktop setup."); introduction->setWordWrap(true); first->addWidget(introduction);
        auto normal=new QRadioButton("Install Synterra on a disk"); normal->setChecked(true); first->addWidget(normal);
        repair=new QRadioButton("Finish or repair an installation that is still mounted"); repair->setObjectName("repairMode"); first->addWidget(repair);
        auto caution=new QLabel("Repair does not run the partitioner. Keep the existing installation mounted at /mnt/synterra-install. You will review and confirm the repair in its terminal."); caution->setWordWrap(true); first->addWidget(caution); first->addStretch(); addPage(welcome);
        addPage(new Requirements(preview));
        auto account=new QWizardPage; account->setTitle("Your desktop account"); account->setSubTitle(local.label);
        auto accountLayout=new QVBoxLayout(account); auto localText=new QLabel(local.description); localText->setWordWrap(true); accountLayout->addWidget(localText);
        auto privacy=new QLabel("Your Linux password stays on this computer. Setup does not ask for a website password. A local administrator remains available independently of any connected online account."); privacy->setWordWrap(true); accountLayout->addWidget(privacy); accountLayout->addStretch(); addPage(account);
        addPage(new Review);
    }
    void accept() override {
        if (preview) { QMessageBox::information(this,"Setup preview","Preview mode cannot start installation or repair."); return; }
        const auto checks=inspect();
        if (!checks.ready() || (repair->isChecked() && !checks.recovery)) { QMessageBox::warning(this,"Setup unavailable","Boot the Synterra live ISO with its installer payload and terminal available, then reopen Setup."); return; }
        auto arguments=launchArguments(repair->isChecked()); arguments.removeAll(QString());
        if (!QProcess::startDetached("/usr/bin/konsole",arguments)) { QMessageBox::warning(this,"Could not open installer","The installation terminal did not start. No installation was launched. Try opening Setup again."); return; }
        QMessageBox::information(this,"Continue in the installation terminal","The terminal handles administrator authentication and installation. This window does not confirm success. Wait for ‘Synterra installation finished’ there before shutting down. If an error appears, keep the live session open and use the repair option.");
        QWizard::accept();
    }
};
int selfTest(QApplication &app) {
    Q_UNUSED(app);
    if (!Checks{true,true,true,true,true}.ready() || Checks{false,true,true,true,true}.ready() || Checks{true,true,true,false,true}.ready() || pt.available) return 1;
    Wizard wizard(true); wizard.show(); QTest::qWait(100);
    wizard.next(); if (!wizard.currentPage()->isComplete()) return 2;
    wizard.next(); wizard.next();
    if (wizard.currentPage()->isComplete() || wizard.button(QWizard::FinishButton)->isEnabled()) return 3;
    auto consent=wizard.findChild<QCheckBox*>("diskAcknowledgement"); consent->setChecked(true); QTest::qWait(10);
    if (!wizard.currentPage()->isComplete() || !wizard.button(QWizard::FinishButton)->isEnabled()) return 4;
    const auto normal=launchArguments(false), repair=launchArguments(true);
    if (!normal.contains("install") || !repair.contains("/usr/local/libexec/synterra-recover") || repair.contains("install")) return 5;
    qInfo("PASS: native Setup navigation, prerequisite guards, disk acknowledgement, local-only account provider and fixed install/repair commands; no installer executed.");
    return 0;
}
}
int main(int argc,char **argv) {
    QApplication app(argc,argv); app.setOrganizationName("Synterra"); app.setApplicationName("SynterraSetup");
    GlassAppearance::syncPalette();
    if (app.arguments().contains("--self-test")) return Setup::selfTest(app);
    const bool preview=app.arguments().contains("--preview"); Setup::Wizard wizard(preview); wizard.show();
    const int shot=app.arguments().indexOf("--screenshot");
    if (preview && shot>0 && shot+1<argc) QTimer::singleShot(400,&app,[&]{app.exit(wizard.grab().save(app.arguments().at(shot+1))?0:1);});
    return app.exec();
}
