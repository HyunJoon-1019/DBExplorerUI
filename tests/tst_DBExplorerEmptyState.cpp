#include <QTest>
#include <QApplication>
#include <QSignalSpy>
#include <QPushButton>
#include <DBExplorerUI/DBExplorerEmptyState.h>
#include <DBExplorerUI/DBExplorerTheme.h>

using namespace DBExplorerUI;

class tst_DBExplorerEmptyState : public QObject {
    Q_OBJECT

private slots:
    void testDefaultState() {
        DBExplorerEmptyState w;
        QVERIFY(w.title().isEmpty());
        QVERIFY(w.message().isEmpty());
        QVERIFY(w.actionText().isEmpty());
        // 액션 텍스트가 없으면 버튼 숨김
        auto* btn = w.findChild<QPushButton*>();
        QVERIFY(btn);
        QVERIFY(btn->isHidden());
    }

    void testSetters() {
        DBExplorerEmptyState w;
        w.setTitle("Not connected");
        w.setMessage("Connect to a database to start.");
        w.setIconName("ic_connect"); // 리소스가 없어도 크래시 없음
        QCOMPARE(w.title(), QString("Not connected"));
        QCOMPARE(w.message(), QString("Connect to a database to start."));
        QCOMPARE(w.iconName(), QString("ic_connect"));
        w.setIconName(QString());
        QVERIFY(!w.grab().isNull());
    }

    void testActionSignal() {
        DBExplorerEmptyState w;
        QSignalSpy spy(&w, &DBExplorerEmptyState::actionTriggered);
        w.setActionText("Connect...");
        auto* btn = w.findChild<QPushButton*>();
        QVERIFY(btn);
        QVERIFY(!btn->isHidden());
        QCOMPARE(btn->text(), QString("Connect..."));

        btn->click();
        QCOMPARE(spy.count(), 1);

        // 빈 텍스트 → 버튼 숨김
        w.setActionText(QString());
        QVERIFY(btn->isHidden());
    }

    void testThemeChangeNoCrash() {
        DBExplorerEmptyState w;
        w.setTitle("Title");
        w.setMessage("Message");
        auto& theme = DBExplorerTheme::instance();
        const auto before = theme.currentTheme();
        theme.setTheme(DBExplorerTheme::Dark);
        QVERIFY(!w.grab().isNull());
        theme.setTheme(DBExplorerTheme::Light);
        QVERIFY(!w.grab().isNull());
        theme.setTheme(before);
    }
};

QTEST_MAIN(tst_DBExplorerEmptyState)
#include "tst_DBExplorerEmptyState.moc"
