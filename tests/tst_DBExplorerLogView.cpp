#include <QTest>
#include <QApplication>
#include <QDir>
#include <QFile>
#include <DBExplorerUI/DBExplorerLogView.h>

using namespace DBExplorerUI;

class tst_DBExplorerLogView : public QObject {
    Q_OBJECT

private slots:
    void testDefaultState() {
        DBExplorerLogView logView;
        QCOMPARE(logView.maxLines(), 10000);
        QVERIFY(logView.toolbar() != nullptr);
    }

    void testLogging() {
        DBExplorerLogView logView;
        logView.info("Connection established");
        logView.warning("Slow query detected");
        logView.error("Connection lost");
        logView.debug("Debug info");
        logView.sql("SELECT * FROM users");
        logView.result("3 rows returned");

        QString text = logView.allText();
        QVERIFY(text.contains("Connection established"));
        QVERIFY(text.contains("Slow query detected"));
        QVERIFY(text.contains("Connection lost"));
    }

    void testClear() {
        DBExplorerLogView logView;
        logView.info("Message 1");
        logView.info("Message 2");
        logView.clear();
        // After clear, the text should be empty or near-empty
    }

    void testMaxLines() {
        DBExplorerLogView logView;
        logView.setMaxLines(100);
        QCOMPARE(logView.maxLines(), 100);
    }

    void testAppearance() {
        DBExplorerLogView logView;
        logView.setShowTimestamp(false);
        logView.setShowLevel(false);
        logView.setShowToolbar(true);
        logView.setWordWrap(true);
        // Appearance settings applied without crash
    }

    void testFilterLevel() {
        DBExplorerLogView logView;
        logView.setFilterLevel(DBExplorerLogView::Warning);
        logView.info("Should be filtered");
        logView.warning("Should be visible");
        logView.error("Also visible");
        // Filter level applied without crash
    }

    void testFilterText() {
        DBExplorerLogView logView;
        logView.info("apple");
        logView.info("banana");
        logView.info("cherry");
        logView.setFilterText("banana");
        // Text filter applied without crash
    }

    void testSaveToFile() {
        DBExplorerLogView logView;
        logView.info("Save test line 1");
        logView.error("Save test line 2");

        QString path = QDir::temp().filePath("dbexplorerui_test_log.txt");
        logView.saveToFile(path);
        QVERIFY(QFile::exists(path));

        QFile f(path);
        QVERIFY(f.open(QIODevice::ReadOnly | QIODevice::Text));
        QString content = f.readAll();
        QVERIFY(content.contains("Save test line"));
        f.close();
        QFile::remove(path);
    }

    void testLogWithLevel() {
        DBExplorerLogView logView;
        logView.log(DBExplorerLogView::Debug, "Debug message");
        logView.log(DBExplorerLogView::Info, "Info message");
        logView.log(DBExplorerLogView::Warning, "Warning message");
        logView.log(DBExplorerLogView::Error, "Error message");
        logView.log(DBExplorerLogView::SQL, "SQL message");
        logView.log(DBExplorerLogView::Result, "Result message");
        // All log levels work without crash
    }
};

QTEST_MAIN(tst_DBExplorerLogView)
#include "tst_DBExplorerLogView.moc"
