#include "../appsearch.h"
#include <QTest>
class SearchTest : public QObject {
    Q_OBJECT
private slots:
    void ranksNamesFirst() {
        QCOMPARE(AppSearch::rank("surf", "Surf", "", "surf.desktop", {}), 0);
        QVERIFY(AppSearch::rank("surf", "Surf browser", "", "", {}) < AppSearch::rank("surf", "Synterra Surf", "", "", {}));
        QVERIFY(AppSearch::rank("surf", "Synterra Surf", "", "", {}) < AppSearch::rank("surf", "Browser", "", "", {"surf"}));
        QVERIFY(AppSearch::rank("surf", "Browser", "", "", {"surf"}) < AppSearch::rank("surf", "Browser", "Surf the web", "", {}));
    }
    void multiwordAcrossFields() {
        QVERIFY(AppSearch::rank("browser web", "Surf", "Web browser", "", {}) >= 0);
        QVERIFY(AppSearch::rank("surf web", "Synterra Surf", "Web browser", "", {}) >= 0);
        QCOMPARE(AppSearch::rank("surf nonexistent", "Synterra Surf", "Web browser", "", {}), -1);
        QVERIFY(AppSearch::rank("terminal", "Konsole", "", "org.kde.konsole.desktop", {"terminal"}) >= 0);
    }
    void unicodeAndWhitespace() {
        QCOMPARE(AppSearch::rank(QString::fromUtf8("ＣＡＦＥ"), QString::fromUtf8("Café"), "", "", {}), 0);
        QCOMPARE(AppSearch::rank("  WEB   browser ", "Web Browser", "", "", {}), 0);
        QCOMPARE(AppSearch::rank("", "Anything", "", "", {}), 100);
        QCOMPARE(AppSearch::rank("__missing__", "Surf", "", "", {}), -1);
    }
};
QTEST_GUILESS_MAIN(SearchTest)
#include "search.moc"
