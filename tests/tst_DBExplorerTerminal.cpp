#include <QTest>
#include <QApplication>
#include <DBExplorerUI/DBExplorerTerminal.h>

using namespace DBExplorerUI;

class tst_DBExplorerTerminal : public QObject {
    Q_OBJECT

private slots:
    void testHistoryGetSet() {
        DBExplorerTerminal term;
        QVERIFY(term.history().isEmpty());

        QStringList initialHistory = {"SELECT 1;", "SELECT 2;", "HELP;"};
        term.setHistory(initialHistory);

        QCOMPARE(term.history(), initialHistory);
    }

    void testAppendAndText() {
        DBExplorerTerminal term;
        term.appendLine("Line 1");
        term.appendLine("Line 2");

        QString all = term.allText();
        QVERIFY(all.contains("Line 1"));
        QVERIFY(all.contains("Line 2"));

        term.clear();
        QVERIFY(term.allText().trimmed().isEmpty());
    }

    void testInputPrompt() {
        DBExplorerTerminal term;
        term.setInputText("SHOW TABLES;");
        QCOMPARE(term.inputText(), QString("SHOW TABLES;"));
    }
};

QTEST_MAIN(tst_DBExplorerTerminal)
#include "tst_DBExplorerTerminal.moc"
