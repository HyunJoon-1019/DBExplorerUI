#include <QTest>
#include <QApplication>
#include <DBExplorerUI/DBExplorerBadge.h>

using namespace DBExplorerUI;

class tst_DBExplorerBadge : public QObject {
    Q_OBJECT

private slots:
    // ── 기본 생성 ─────────────────────────────────────
    void testDefaultBadge() {
        DBExplorerBadge badge;
        QCOMPARE(badge.text(), QString());
        QCOMPARE(badge.type(), DBExplorerBadge::Info);
    }

    // ── setText / text ────────────────────────────────
    void testSetText() {
        DBExplorerBadge badge;
        badge.setText("Active");
        QCOMPARE(badge.text(), QString("Active"));
    }

    void testSetTextEmpty() {
        DBExplorerBadge badge;
        badge.setText("Something");
        badge.setText("");
        QCOMPARE(badge.text(), QString());
    }

    void testSetTextKorean() {
        DBExplorerBadge badge;
        badge.setText("성공");
        QCOMPARE(badge.text(), QString("성공"));
    }

    // ── setType ───────────────────────────────────────
    void testSetTypeInfo() {
        DBExplorerBadge badge;
        badge.setType(DBExplorerBadge::Info);
        QCOMPARE(badge.type(), DBExplorerBadge::Info);
    }

    void testSetTypeWarning() {
        DBExplorerBadge badge;
        badge.setType(DBExplorerBadge::Warning);
        QCOMPARE(badge.type(), DBExplorerBadge::Warning);
    }

    void testSetTypeError() {
        DBExplorerBadge badge;
        badge.setType(DBExplorerBadge::Error);
        QCOMPARE(badge.type(), DBExplorerBadge::Error);
    }

    void testSetTypeSuccess() {
        DBExplorerBadge badge;
        badge.setType(DBExplorerBadge::Success);
        QCOMPARE(badge.type(), DBExplorerBadge::Success);
    }

    void testSetTypePrimary() {
        DBExplorerBadge badge;
        badge.setType(DBExplorerBadge::Primary);
        QCOMPARE(badge.type(), DBExplorerBadge::Primary);
    }

    void testSetTypeCustom() {
        DBExplorerBadge badge;
        badge.setCustomColor(QColor(Qt::magenta), QColor(Qt::white));
        QCOMPARE(badge.type(), DBExplorerBadge::Custom);
    }

    // ── Visibility ────────────────────────────────────
    void testVisibility() {
        DBExplorerBadge badge;
        badge.setText("Test");
        badge.show();
        QVERIFY(badge.isVisible());

        badge.hide();
        QVERIFY(!badge.isVisible());
    }

    void testShowHideToggle() {
        DBExplorerBadge badge;
        badge.setText("Toggle");
        badge.setVisible(true);
        QVERIFY(badge.isVisible());
        badge.setVisible(false);
        QVERIFY(!badge.isVisible());
        badge.setVisible(true);
        QVERIFY(badge.isVisible());
    }

    // ── Size ──────────────────────────────────────────
    void testDefaultSize() {
        DBExplorerBadge badge;
        QCOMPARE(badge.size(), DBExplorerBadge::Medium);
    }

    void testSetSizeMedium() {
        DBExplorerBadge badge;
        badge.setSize(DBExplorerBadge::Medium);
        QCOMPARE(badge.size(), DBExplorerBadge::Medium);
    }

    void testSetSizeSmall() {
        DBExplorerBadge badge;
        badge.setSize(DBExplorerBadge::Medium);
        badge.setSize(DBExplorerBadge::Small);
        QCOMPARE(badge.size(), DBExplorerBadge::Small);
    }

    // ── sizeHint ──────────────────────────────────────
    void testSizeHint() {
        DBExplorerBadge badge;
        badge.setText("Active");
        QSize hint = badge.sizeHint();
        QVERIFY(hint.width() > 0);
        QVERIFY(hint.height() > 0);
    }

    void testMinimumSizeHint() {
        DBExplorerBadge badge;
        badge.setText("Test");
        QSize minHint = badge.minimumSizeHint();
        QVERIFY(minHint.width() > 0);
        QVERIFY(minHint.height() > 0);
    }

    // ── paintEvent 크래시 방지 ────────────────────────
    void testPaintNoCrash() {
        DBExplorerBadge badge;
        badge.setText("Paint Test");
        badge.setType(DBExplorerBadge::Success);
        badge.resize(100, 30);
        // grab()로 paintEvent 강제 실행 — 창 노출 불필요
        QVERIFY(!badge.grab().isNull());
    }

    void testPaintAllTypes() {
        DBExplorerBadge badge;
        badge.setText("X");
        badge.resize(80, 24);

        // 모든 타입에서 paintEvent 크래시 없음
        for (auto t : {DBExplorerBadge::Success, DBExplorerBadge::Warning,
                       DBExplorerBadge::Error, DBExplorerBadge::Info,
                       DBExplorerBadge::Primary}) {
            badge.setType(t);
            QVERIFY(!badge.grab().isNull());
        }

        badge.setCustomColor(QColor("#FF5500"), QColor("#FFFFFF"));
        QVERIFY(!badge.grab().isNull());
    }

    // ── 타입 변경 후 텍스트 유지 ──────────────────────
    void testTypeChangePreservesText() {
        DBExplorerBadge badge;
        badge.setText("Keep Me");
        badge.setType(DBExplorerBadge::Success);
        QCOMPARE(badge.text(), QString("Keep Me"));
        badge.setType(DBExplorerBadge::Error);
        QCOMPARE(badge.text(), QString("Keep Me"));
    }
};

QTEST_MAIN(tst_DBExplorerBadge)
#include "tst_DBExplorerBadge.moc"
