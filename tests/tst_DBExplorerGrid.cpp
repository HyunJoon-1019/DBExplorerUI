#include <QTest>
#include <QApplication>
#include <QTableView>
#include <QHeaderView>
#include <DBExplorerUI/DBExplorerGrid.h>

using namespace DBExplorerUI;

class tst_DBExplorerGrid : public QObject {
    Q_OBJECT

private slots:
    void testEmptyGrid() {
        DBExplorerGrid grid;
        QCOMPARE(grid.rowCount(), 0);
        QCOMPARE(grid.columnCount(), 0);
        QCOMPARE(grid.selectedRow(), -1);
    }

    void testLoadData() {
        DBExplorerGrid grid;
        QStringList headers = {"Name", "Age", "City"};
        QList<QStringList> data = {
            {"Alice", "30", "Seoul"},
            {"Bob",   "25", "Tokyo"}
        };
        grid.loadData(data, headers);

        QCOMPARE(grid.rowCount(), 2);
        QCOMPARE(grid.columnCount(), 3);
        QCOMPARE(grid.headers(), headers);
        QCOMPARE(grid.cellValue(0, 0), QString("Alice"));
        QCOMPARE(grid.cellValue(1, 2), QString("Tokyo"));
    }

    void testSetCellValue() {
        DBExplorerGrid grid;
        QStringList headers = {"A", "B"};
        QList<QStringList> data = {{"1", "2"}};
        grid.loadData(data, headers);

        grid.setCellValue(0, 0, "X");
        QCOMPARE(grid.cellValue(0, 0), QString("X"));
    }

    void testClear() {
        DBExplorerGrid grid;
        QStringList headers = {"A"};
        QList<QStringList> data = {{"1"}, {"2"}};
        grid.loadData(data, headers);
        QCOMPARE(grid.rowCount(), 2);

        grid.clear();
        QCOMPARE(grid.rowCount(), 0);
    }

    void testAddRemoveRow() {
        DBExplorerGrid grid;
        QStringList headers = {"A", "B"};
        QList<QStringList> data = {{"1", "2"}};
        grid.loadData(data, headers);

        int newRow = grid.addRow();
        QCOMPARE(grid.rowCount(), 2);
        QVERIFY(newRow >= 0);

        grid.removeRow(0);
        QCOMPARE(grid.rowCount(), 1);
    }

    void testExportCSV() {
        DBExplorerGrid grid;
        QStringList headers = {"A", "B"};
        QList<QStringList> data = {{"hello", "world"}};
        grid.loadData(data, headers);

        QString path = QDir::temp().filePath("dbexplorerui_test_export.csv");
        grid.exportToCSV(path);
        QVERIFY(QFile::exists(path));

        QFile f(path);
        QVERIFY(f.open(QIODevice::ReadOnly | QIODevice::Text));
        QString content = f.readAll();
        QVERIFY(content.contains("hello"));
        QVERIFY(content.contains("world"));
        f.close();
        QFile::remove(path);
    }

    void testDeprecatedAliases() {
        // Verify deprecated aliases compile and work
        DBExplorerGrid grid;
        QStringList headers = {"Name"};
        QList<QStringList> data = {{"Test"}};
        grid.loadData(data, headers);

        // These should compile (with deprecation warnings) and return correct values
        QT_WARNING_PUSH
        QT_WARNING_DISABLE_DEPRECATED
        QCOMPARE(grid.currentRow(), -1);
        QCOMPARE(grid.cellText(0, 0), QString("Test"));
        QT_WARNING_POP
    }

    void testChangeTracking() {
        DBExplorerGrid grid;
        QStringList headers = {"A", "B"};
        QList<QStringList> data = {{"1", "2"}, {"3", "4"}};
        grid.loadData(data, headers);

        QVERIFY(!grid.hasChanges());

        grid.setCellValue(0, 0, "X");
        QVERIFY(grid.hasChanges());
        QCOMPARE(grid.originalCellValue(0, 0), QString("1"));

        grid.revertAllChanges();
        QVERIFY(!grid.hasChanges());
        QCOMPARE(grid.cellValue(0, 0), QString("1"));
    }

    // 회귀: 읽기 전용 그리드(SQL Tool 의 Edit Mode 가 아닌 상태)에서는 셀 편집이 불가해야 한다.
    // 읽기 전용 컬럼만 지정하는 호출 패턴에서 전역 읽기 전용 설정을 그대로 따르는지 확인한다.
    void testReadOnlyGridNotEditable() {
        DBExplorerGrid grid;
        grid.setReadOnly(true);
        grid.loadData({{"1", "a"}, {"2", "b"}}, {"ID", "NAME"});
        grid.setColumnReadOnly(0, true);

        auto* view = grid.findChild<QTableView*>();
        QVERIFY(view);
        auto* m = view->model();
        auto editable = [m](int r, int c) {
            return m->flags(m->index(r, c)).testFlag(Qt::ItemIsEditable);
        };

        // Edit Mode 아님: 모든 셀 편집 불가, 편집 트리거 없음
        QVERIFY(!editable(0, 0));
        QVERIFY(!editable(0, 1));
        QCOMPARE(view->editTriggers(), QAbstractItemView::NoEditTriggers);

        // Edit Mode 진입: 읽기 전용 컬럼(0)을 제외하고 편집 가능
        grid.setReadOnly(false);
        QVERIFY(!editable(0, 0));
        QVERIFY(editable(0, 1));

        // Edit Mode 종료: 다시 모두 편집 불가
        grid.setReadOnly(true);
        QVERIFY(!editable(0, 1));
        QCOMPARE(view->editTriggers(), QAbstractItemView::NoEditTriggers);
    }

    // setColumnReadOnly(col, false) 는 "그리드가 읽기 전용이어도 이 컬럼은 편집 가능" (강제 허용)
    // 의미다. UnloadTool 이 이 동작에 의존하므로 계약으로 고정한다.
    void testColumnForceEditableOnReadOnlyGrid() {
        DBExplorerGrid grid;
        grid.setReadOnly(true);
        grid.loadData({{"1", "a"}}, {"ID", "NAME"});
        grid.setColumnReadOnly(1, false);

        auto* view = grid.findChild<QTableView*>();
        QVERIFY(view);
        auto* m = view->model();
        QVERIFY(!m->flags(m->index(0, 0)).testFlag(Qt::ItemIsEditable));
        QVERIFY(m->flags(m->index(0, 1)).testFlag(Qt::ItemIsEditable));
    }

    // setRowSelection: 기존 탭과 이후 생성되는 탭 모두에 SelectRows 적용
    void testRowSelection() {
        DBExplorerGrid grid;
        grid.loadData({{"1", "a"}}, {"ID", "NAME"}, "T1");
        auto* view1 = grid.findChild<QTableView*>();
        QVERIFY(view1);
        QCOMPARE(view1->selectionBehavior(), QAbstractItemView::SelectItems); // 기본값 유지

        grid.setRowSelection(true);
        QCOMPARE(view1->selectionBehavior(), QAbstractItemView::SelectRows);

        grid.loadData({{"2", "b"}}, {"ID", "NAME"}, "T2");
        const auto views = grid.findChildren<QTableView*>();
        QCOMPARE(views.size(), 2);
        for (auto* v : views)
            QCOMPARE(v->selectionBehavior(), QAbstractItemView::SelectRows);

        grid.selectRow(0);
        QCOMPARE(grid.selectedRows(), QList<int>{0});

        grid.setRowSelection(false);
        for (auto* v : grid.findChildren<QTableView*>())
            QCOMPARE(v->selectionBehavior(), QAbstractItemView::SelectItems);
    }

    // 기본값: 마지막 컬럼 늘리지 않음. setStretchLastColumn 은 기존/이후 탭 모두 적용
    void testStretchLastColumnAndAutoFit() {
        DBExplorerGrid grid;
        grid.resize(800, 300);
        grid.show(); // 내용 기반 폭 계산이 뷰포트 크기에 의존하므로 표시 상태에서 검증
        grid.loadData({{"1", "a very long value in the second column that should be capped"}},
                      {"ID", "TEXT"});
        auto* view = grid.findChild<QTableView*>();
        QVERIFY(view);
        QVERIFY(!view->horizontalHeader()->stretchLastSection());

        grid.setStretchLastColumn(true);
        QVERIFY(view->horizontalHeader()->stretchLastSection());
        grid.loadData({{"x"}}, {"C"});
        for (auto* v : grid.findChildren<QTableView*>())
            QVERIFY(v->horizontalHeader()->stretchLastSection());

        grid.setStretchLastColumn(false);
        grid.removeTab(1);
        grid.autoFitColumns(80);
        QVERIFY(view->columnWidth(1) <= 80);
        QVERIFY(view->columnWidth(0) > 0);

        grid.autoFitColumns(0); // 0 = 제한 없음
        QVERIFY(view->columnWidth(1) > 80);
    }

    // setEmptyText: 0행/0탭 상태에서 그려도 크래시 없음, 이후 탭에도 적용
    void testEmptyText() {
        DBExplorerGrid grid;
        grid.resize(400, 300);
        grid.setEmptyText("No sessions");   // 탭이 없는 상태
        QVERIFY(!grid.grab().isNull());     // grab() → paintEvent 강제 실행 (창 노출 불필요)

        grid.loadData({}, {"SID", "USER"}); // 0행
        QCOMPARE(grid.rowCount(), 0);
        auto* view = grid.findChild<QTableView*>();
        QVERIFY(view);
        QVERIFY(!view->viewport()->grab().isNull());

        grid.setEmptyText(QString());       // 해제
        QVERIFY(!view->viewport()->grab().isNull());
        grid.setEmptyText("Nothing here");
        grid.appendData({{"1", "SYS"}});
        QCOMPARE(grid.rowCount(), 1);
        QVERIFY(!view->viewport()->grab().isNull());
        grid.clear();
        QCOMPARE(grid.tabCount(), 0);
        QVERIFY(!grid.grab().isNull());
    }

    void testSortingEnabled() {
        DBExplorerGrid grid;
        QVERIFY(grid.isSortingEnabled()); // 기본적으로 정렬 활성화

        grid.loadData({{"Charlie"}, {"Alice"}, {"Bob"}}, {"Name"});
        auto* view = grid.findChild<QTableView*>();
        QVERIFY(view);
        QVERIFY(view->isSortingEnabled());

        view->sortByColumn(0, Qt::AscendingOrder);
        QCOMPARE(grid.cellValue(0, 0), QString("Alice"));
        QCOMPARE(grid.cellValue(1, 0), QString("Bob"));
        QCOMPARE(grid.cellValue(2, 0), QString("Charlie"));

        view->sortByColumn(0, Qt::DescendingOrder);
        QCOMPARE(grid.cellValue(0, 0), QString("Charlie"));
        QCOMPARE(grid.cellValue(1, 0), QString("Bob"));
        QCOMPARE(grid.cellValue(2, 0), QString("Alice"));

        grid.setSortingEnabled(false);
        QVERIFY(!grid.isSortingEnabled());
        QVERIFY(!view->isSortingEnabled());
    }
};

QTEST_MAIN(tst_DBExplorerGrid)
#include "tst_DBExplorerGrid.moc"
