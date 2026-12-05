#include <QTest>
#include <QSignalSpy>
#include <QApplication>
#include <DBExplorerUI/DBExplorerTheme.h>

using namespace DBExplorerUI;

class tst_DBExplorerTheme : public QObject {
    Q_OBJECT

private slots:
    void testSingleton() {
        auto& t1 = DBExplorerTheme::instance();
        auto& t2 = DBExplorerTheme::instance();
        QCOMPARE(&t1, &t2);
    }

    void testSetTheme() {
        auto& theme = DBExplorerTheme::instance();

        theme.setTheme(DBExplorerTheme::Dark);
        QCOMPARE(theme.currentTheme(), DBExplorerTheme::Dark);

        theme.setTheme(DBExplorerTheme::Light);
        QCOMPARE(theme.currentTheme(), DBExplorerTheme::Light);
    }

    void testColorAccessors() {
        auto& theme = DBExplorerTheme::instance();
        theme.setTheme(DBExplorerTheme::Dark);

        auto colors = theme.colors();
        // Dark theme should have dark background
        QVERIFY(colors.background.lightness() < 128);

        theme.setTheme(DBExplorerTheme::Light);
        colors = theme.colors();
        // Light theme should have light background
        QVERIFY(colors.background.lightness() > 128);
    }

    void testThemeChanged() {
        auto& theme = DBExplorerTheme::instance();
        QSignalSpy spy(&theme, &DBExplorerTheme::themeChanged);

        theme.setTheme(DBExplorerTheme::Dark);
        theme.setTheme(DBExplorerTheme::Light);

        QVERIFY(spy.count() >= 1);
    }
};

QTEST_MAIN(tst_DBExplorerTheme)
#include "tst_DBExplorerTheme.moc"
