#include "../intro-state.h"
#include <QLockFile>
#include <QTemporaryDir>
#include <QtTest>

class IntroTests : public QObject {
    Q_OBJECT
private slots:
    void firstLogin() {
        QTemporaryDir directory; QVERIFY(directory.isValid());
        QVERIFY(IntroState::eligible(true,false,IntroState::completed(directory.path())));
        QVERIFY(!IntroState::eligible(true,true,false));
        QVERIFY(IntroState::finish(directory.path(),"completed"));
        QVERIFY(!IntroState::eligible(true,false,IntroState::completed(directory.path())));
        QVERIFY(IntroState::eligible(false,false,true));
        QVERIFY(IntroState::eligible(false,true,true));
    }
    void skipAndIsolation() {
        QTemporaryDir first,second;
        QVERIFY(IntroState::finish(first.path(),"skipped"));
        QVERIFY(IntroState::completed(first.path()));
        QVERIFY(!IntroState::completed(second.path()));
        QLockFile lock(first.filePath("intro.lock")),other(first.filePath("intro.lock"));
        QVERIFY(lock.tryLock()); QVERIFY(!other.tryLock());
    }
};
QTEST_GUILESS_MAIN(IntroTests)
#include "intro-state.moc"
