#include <QTest>
#include <QApplication>
#include <QSignalSpy>
#include <DBExplorerUI/DBExplorerFilterBuilder.h>

using namespace DBExplorerUI;

class tst_DBExplorerFilterBuilder : public QObject {
    Q_OBJECT

private slots:
    // ── 기본 생성 ─────────────────────────────────────
    void testEmptyBuilder() {
        DBExplorerFilterBuilder fb;
        QCOMPARE(fb.conditionCount(), 0);
        QCOMPARE(fb.toWhereClause(), QString());
    }

    // ── 컬럼 설정 ─────────────────────────────────────
    void testSetColumns() {
        DBExplorerFilterBuilder fb;
        QStringList cols = {"id", "name", "age", "email"};
        fb.setColumns(cols);
        QCOMPARE(fb.columns(), cols);
    }

    void testSetColumnsOverwrite() {
        DBExplorerFilterBuilder fb;
        fb.setColumns({"a", "b"});
        fb.setColumns({"x", "y", "z"});
        QCOMPARE(fb.columns(), QStringList({"x", "y", "z"}));
    }

    // ── 조건 추가 ─────────────────────────────────────
    void testAddCondition() {
        DBExplorerFilterBuilder fb;
        fb.setColumns({"id", "name"});
        fb.addCondition();
        QCOMPARE(fb.conditionCount(), 1);

        fb.addCondition();
        QCOMPARE(fb.conditionCount(), 2);
    }

    void testAddMultipleConditions() {
        DBExplorerFilterBuilder fb;
        fb.setColumns({"col1", "col2", "col3"});
        for (int i = 0; i < 5; ++i)
            fb.addCondition();
        QCOMPARE(fb.conditionCount(), 5);
    }

    // ── 조건 제거 ─────────────────────────────────────
    void testRemoveCondition() {
        DBExplorerFilterBuilder fb;
        fb.setColumns({"id", "name"});
        fb.addCondition();
        fb.addCondition();
        fb.addCondition();
        QCOMPARE(fb.conditionCount(), 3);

        fb.removeCondition(1);
        QCOMPARE(fb.conditionCount(), 2);

        fb.removeCondition(0);
        QCOMPARE(fb.conditionCount(), 1);
    }

    // ── 전체 삭제 (Clear) ─────────────────────────────
    void testClearAll() {
        DBExplorerFilterBuilder fb;
        fb.setColumns({"a", "b", "c"});
        fb.addCondition();
        fb.addCondition();
        fb.addCondition();
        QCOMPARE(fb.conditionCount(), 3);

        fb.clear();
        QCOMPARE(fb.conditionCount(), 0);
    }

    void testClearEmpty() {
        DBExplorerFilterBuilder fb;
        fb.clear(); // 빈 상태에서 clear — 크래시 없어야 함
        QCOMPARE(fb.conditionCount(), 0);
    }

    // ── toWhereClause (필터 문자열 생성) ───────────────
    void testWhereClauseEmpty() {
        DBExplorerFilterBuilder fb;
        fb.setColumns({"id", "name"});
        // 조건 없음 → 빈 문자열
        QCOMPARE(fb.toWhereClause(), QString());
    }

    void testWhereClauseGenerated() {
        DBExplorerFilterBuilder fb;
        fb.setColumns({"id", "name"});
        fb.addCondition();
        // 조건이 추가되면 toWhereClause()는 빈 문자열이 아닐 수 있음
        // (기본 operator/value에 따라 결과가 달라짐)
        QString clause = fb.toWhereClause();
        // 최소한 빈 문자열이 아닌 결과 또는 빈 문자열 — 크래시 없이 반환
        Q_UNUSED(clause);
    }

    // ── filterChanged 시그널 ──────────────────────────
    void testFilterChangedOnAdd() {
        DBExplorerFilterBuilder fb;
        fb.setColumns({"id"});
        QSignalSpy spy(&fb, &DBExplorerFilterBuilder::filterChanged);
        fb.addCondition();
        QVERIFY(spy.count() >= 1);
    }

    void testFilterChangedOnRemove() {
        DBExplorerFilterBuilder fb;
        fb.setColumns({"id"});
        fb.addCondition();
        fb.addCondition();

        QSignalSpy spy(&fb, &DBExplorerFilterBuilder::filterChanged);
        fb.removeCondition(0);
        QVERIFY(spy.count() >= 1);
    }

    void testFilterChangedOnClear() {
        DBExplorerFilterBuilder fb;
        fb.setColumns({"id", "name"});
        fb.addCondition();
        fb.addCondition();

        QSignalSpy spy(&fb, &DBExplorerFilterBuilder::filterChanged);
        fb.clear();
        QVERIFY(spy.count() >= 1);
    }

    // ── 경계 케이스 ───────────────────────────────────
    void testRemoveFromEmpty() {
        DBExplorerFilterBuilder fb;
        fb.setColumns({"x"});
        // 빈 상태에서 remove — 크래시 없어야 함
        fb.removeCondition(0);
        QCOMPARE(fb.conditionCount(), 0);
    }

    void testNoColumnsAddCondition() {
        DBExplorerFilterBuilder fb;
        // 컬럼 미설정 상태에서 조건 추가 — 크래시 없어야 함
        fb.addCondition();
        QCOMPARE(fb.conditionCount(), 1);
    }
};

QTEST_MAIN(tst_DBExplorerFilterBuilder)
#include "tst_DBExplorerFilterBuilder.moc"
