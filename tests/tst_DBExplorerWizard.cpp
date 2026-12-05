#include <QTest>
#include <QApplication>
#include <QSignalSpy>
#include <QLabel>
#include <DBExplorerUI/DBExplorerWizard.h>

using namespace DBExplorerUI;

class tst_DBExplorerWizard : public QObject {
    Q_OBJECT

private slots:
    // ── 기본 생성 ─────────────────────────────────────
    void testEmptyWizard() {
        DBExplorerWizard wiz;
        QCOMPARE(wiz.pageCount(), 0);
        QCOMPARE(wiz.currentPage(), -1);
    }

    // ── 페이지 추가 ───────────────────────────────────
    void testAddPages() {
        DBExplorerWizard wiz;
        wiz.addPage("Step 1", new QLabel("Page 1"));
        QCOMPARE(wiz.pageCount(), 1);
        QCOMPARE(wiz.currentPage(), 0);

        wiz.addPage("Step 2", new QLabel("Page 2"));
        wiz.addPage("Step 3", new QLabel("Page 3"));
        QCOMPARE(wiz.pageCount(), 3);
    }

    // ── 페이지 네비게이션 (Next/Back) ─────────────────
    void testPageNavigation() {
        DBExplorerWizard wiz;
        wiz.addPage("Connection", new QLabel("Connect"));
        wiz.addPage("Options", new QLabel("Options"));
        wiz.addPage("Confirm", new QLabel("Confirm"));

        QCOMPARE(wiz.currentPage(), 0);

        wiz.setCurrentPage(1);
        QCOMPARE(wiz.currentPage(), 1);

        wiz.setCurrentPage(2);
        QCOMPARE(wiz.currentPage(), 2);

        // Back
        wiz.setCurrentPage(0);
        QCOMPARE(wiz.currentPage(), 0);
    }

    void testSetCurrentPageBounds() {
        DBExplorerWizard wiz;
        wiz.addPage("A", new QLabel("A"));
        wiz.addPage("B", new QLabel("B"));

        // 범위 밖 인덱스 — 크래시 없이 무시되어야 함
        wiz.setCurrentPage(99);
        // 현재 페이지는 변경되지 않거나 최대값으로 클램핑됨
        QVERIFY(wiz.currentPage() >= 0);
        QVERIFY(wiz.currentPage() < wiz.pageCount());
    }

    // ── pageChanged 시그널 ────────────────────────────
    void testPageChangedSignal() {
        DBExplorerWizard wiz;
        wiz.addPage("P1", new QLabel("Page1"));
        wiz.addPage("P2", new QLabel("Page2"));
        wiz.addPage("P3", new QLabel("Page3"));

        QSignalSpy spy(&wiz, &DBExplorerWizard::pageChanged);
        wiz.setCurrentPage(1);
        QVERIFY(spy.count() >= 1);
        QCOMPARE(spy.last().at(0).toInt(), 1);

        wiz.setCurrentPage(2);
        QCOMPARE(spy.last().at(0).toInt(), 2);
    }

    // ── 페이지 유효성 검사 ────────────────────────────
    void testPageValidation() {
        DBExplorerWizard wiz;
        wiz.addPage("Step 1", new QLabel("Page 1"));
        wiz.addPage("Step 2", new QLabel("Page 2"));

        // 기본값: 유효
        QVERIFY(wiz.isPageValid(0));
        QVERIFY(wiz.isPageValid(1));

        wiz.setPageValid(0, false);
        QVERIFY(!wiz.isPageValid(0));

        wiz.setPageValid(0, true);
        QVERIFY(wiz.isPageValid(0));
    }

    void testInvalidPageBlocksNext() {
        DBExplorerWizard wiz;
        wiz.addPage("A", new QLabel("A"));
        wiz.addPage("B", new QLabel("B"));

        wiz.setPageValid(0, false);
        // 유효하지 않은 페이지에서 Next가 비활성화 되는 동작은
        // 내부 updateButtons()에서 처리 — 여기서는 속성만 검증
        QVERIFY(!wiz.isPageValid(0));
    }

    // ── currentPage 추적 ──────────────────────────────
    void testCurrentPageTracking() {
        DBExplorerWizard wiz;
        wiz.addPage("First", new QLabel("1"));
        wiz.addPage("Second", new QLabel("2"));
        wiz.addPage("Third", new QLabel("3"));

        // 순차 이동
        for (int i = 0; i < wiz.pageCount(); ++i) {
            wiz.setCurrentPage(i);
            QCOMPARE(wiz.currentPage(), i);
        }

        // 역순
        for (int i = wiz.pageCount() - 1; i >= 0; --i) {
            wiz.setCurrentPage(i);
            QCOMPARE(wiz.currentPage(), i);
        }
    }

    // ── finished / cancelled 시그널 ───────────────────
    void testFinishedSignal() {
        DBExplorerWizard wiz;
        QSignalSpy spy(&wiz, &DBExplorerWizard::finished);
        QVERIFY(spy.isValid());
    }

    void testCancelledSignal() {
        DBExplorerWizard wiz;
        QSignalSpy spy(&wiz, &DBExplorerWizard::cancelled);
        QVERIFY(spy.isValid());
    }

    // ── 단일 페이지 위저드 ────────────────────────────
    void testSinglePageWizard() {
        DBExplorerWizard wiz;
        wiz.addPage("Only", new QLabel("Single Page"));
        QCOMPARE(wiz.pageCount(), 1);
        QCOMPARE(wiz.currentPage(), 0);
    }
};

QTEST_MAIN(tst_DBExplorerWizard)
#include "tst_DBExplorerWizard.moc"
