#include <QTest>
#include <QApplication>
#include <QDir>
#include <QFile>
#include <DBExplorerUI/DBExplorerExcel.h>

using namespace DBExplorerUI;

class tst_DBExplorerExcel : public QObject {
    Q_OBJECT

private:
    QString tempPath(const QString& name) {
        return QDir::temp().filePath(name);
    }

private slots:
    // ── 워크북 생성 ───────────────────────────────────
    void testCreateWorkbook() {
        auto excel = DBExplorerExcel::create();
        QVERIFY(excel.isValid());
    }

    void testDefaultState() {
        DBExplorerExcel excel;
        // 기본 생성자는 유효하지 않을 수 있음
        // isValid 호출이 크래시 없이 동작
        excel.isValid();
    }

    // ── 셀 쓰기/읽기 ─────────────────────────────────
    void testWriteCell() {
        auto excel = DBExplorerExcel::create();
        excel.writeCell(1, 1, "Hello");
        excel.writeCell(1, 2, 42);
        excel.writeCell(2, 1, "World");

        QCOMPARE(excel.readCell(1, 1).toString(), QString("Hello"));
        QCOMPARE(excel.readCell(1, 2).toInt(), 42);
        QCOMPARE(excel.readCell(2, 1).toString(), QString("World"));
    }

    // ── 헤더 쓰기 ─────────────────────────────────────
    void testWriteHeaders() {
        auto excel = DBExplorerExcel::create();
        excel.writeHeaders({"Name", "Age", "City"});

        QCOMPARE(excel.readCell(1, 1).toString(), QString("Name"));
        QCOMPARE(excel.readCell(1, 2).toString(), QString("Age"));
        QCOMPARE(excel.readCell(1, 3).toString(), QString("City"));
    }

    // ── 행 쓰기 ───────────────────────────────────────
    void testWriteRow() {
        auto excel = DBExplorerExcel::create();
        excel.writeHeaders({"A", "B", "C"});
        excel.writeRow({"1", "2", "3"});
        excel.writeRow({"4", "5", "6"});

        // 헤더 이후 첫 행은 row 2
        QCOMPARE(excel.readCell(2, 1).toString(), QString("1"));
        QCOMPARE(excel.readCell(2, 2).toString(), QString("2"));
        QCOMPARE(excel.readCell(3, 1).toString(), QString("4"));
    }

    void testWriteRowAtSpecificRow() {
        auto excel = DBExplorerExcel::create();
        excel.writeRow(5, {"X", "Y", "Z"});

        QCOMPARE(excel.readCell(5, 1).toString(), QString("X"));
        QCOMPARE(excel.readCell(5, 2).toString(), QString("Y"));
        QCOMPARE(excel.readCell(5, 3).toString(), QString("Z"));
    }

    // ── readRow ───────────────────────────────────────
    void testReadRow() {
        auto excel = DBExplorerExcel::create();
        excel.writeHeaders({"Col1", "Col2"});
        excel.writeRow({"val1", "val2"});

        QStringList row = excel.readRow(2);
        QVERIFY(row.contains("val1"));
        QVERIFY(row.contains("val2"));
    }

    // ── rowCount / columnCount ────────────────────────
    void testDimensions() {
        auto excel = DBExplorerExcel::create();
        excel.writeHeaders({"A", "B", "C"});
        excel.writeRow({"1", "2", "3"});
        excel.writeRow({"4", "5", "6"});

        QVERIFY(excel.rowCount() >= 3);    // 헤더 + 2 데이터 행
        QVERIFY(excel.columnCount() >= 3);
    }

    // ── 파일 저장/읽기 ────────────────────────────────
    void testSaveAndReopen() {
        QString path = tempPath("dbexplorerui_test_excel.xlsx");

        // 생성 및 저장
        {
            auto excel = DBExplorerExcel::create();
            excel.writeHeaders({"Name", "Score"});
            excel.writeRow({"Alice", "95"});
            excel.writeRow({"Bob", "87"});
            QVERIFY(excel.saveAs(path));
        }

        QVERIFY(QFile::exists(path));

        // 다시 열어서 검증
        {
            auto excel = DBExplorerExcel::open(path);
            QVERIFY(excel.isValid());
            QCOMPARE(excel.readCell(1, 1).toString(), QString("Name"));
            QCOMPARE(excel.readCell(1, 2).toString(), QString("Score"));
            QCOMPARE(excel.readCell(2, 1).toString(), QString("Alice"));
            QCOMPARE(excel.readCell(2, 2).toString(), QString("95"));
            QCOMPARE(excel.readCell(3, 1).toString(), QString("Bob"));
        }

        QFile::remove(path);
    }

    void testSaveEmptyWorkbook() {
        QString path = tempPath("dbexplorerui_test_empty.xlsx");
        auto excel = DBExplorerExcel::create();
        QVERIFY(excel.saveAs(path));
        QVERIFY(QFile::exists(path));
        QFile::remove(path);
    }

    // ── 시트 관리 ─────────────────────────────────────
    void testSheetManagement() {
        auto excel = DBExplorerExcel::create();
        excel.addSheet("Sales");
        excel.addSheet("Reports");

        QStringList sheets = excel.sheetNames();
        QVERIFY(sheets.contains("Sales"));
        QVERIFY(sheets.contains("Reports"));
    }

    void testSelectSheet() {
        auto excel = DBExplorerExcel::create();
        excel.addSheet("Data");
        excel.selectSheet("Data");
        excel.writeCell(1, 1, "InDataSheet");
        QCOMPARE(excel.readCell(1, 1).toString(), QString("InDataSheet"));
    }

    // ── Move semantics ───────────────────────────────
    void testMoveSemantics() {
        auto excel = DBExplorerExcel::create();
        excel.writeCell(1, 1, "test");

        DBExplorerExcel moved = std::move(excel);
        QVERIFY(moved.isValid());
        QCOMPARE(moved.readCell(1, 1).toString(), QString("test"));
    }
};

QTEST_MAIN(tst_DBExplorerExcel)
#include "tst_DBExplorerExcel.moc"
