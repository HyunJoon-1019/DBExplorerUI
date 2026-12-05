#include <QTest>
#include <QApplication>
#include <QLabel>
#include <DBExplorerUI/DBExplorerTabWidget.h>

using namespace DBExplorerUI;

class tst_DBExplorerTabWidget : public QObject {
    Q_OBJECT

private slots:
    void testDefaultState() {
        DBExplorerTabWidget tabs;
        QCOMPARE(tabs.count(), 0);
        QCOMPARE(tabs.activeIndex(), -1);
        QVERIFY(tabs.activeWidget() == nullptr);
    }

    void testAddTab() {
        DBExplorerTabWidget tabs;
        auto* w1 = new QLabel("Tab 1");
        auto* w2 = new QLabel("Tab 2");

        int idx1 = tabs.addTab(w1, "First");
        int idx2 = tabs.addTab(w2, "Second");

        QCOMPARE(tabs.count(), 2);
        QVERIFY(idx1 >= 0);
        QVERIFY(idx2 >= 0);
    }

    void testInsertTab() {
        DBExplorerTabWidget tabs;
        auto* w1 = new QLabel("Tab 1");
        auto* w2 = new QLabel("Tab 2");
        auto* w3 = new QLabel("Inserted");

        tabs.addTab(w1, "First");
        tabs.addTab(w2, "Second");
        int idx = tabs.insertTab(1, w3, "Middle");

        QCOMPARE(tabs.count(), 3);
        QCOMPARE(idx, 1);
    }

    void testRemoveTab() {
        DBExplorerTabWidget tabs;
        auto* w1 = new QLabel("Tab 1");
        auto* w2 = new QLabel("Tab 2");

        tabs.addTab(w1, "First");
        tabs.addTab(w2, "Second");
        tabs.removeTab(0);

        QCOMPARE(tabs.count(), 1);
    }

    void testActiveTab() {
        DBExplorerTabWidget tabs;
        auto* w1 = new QLabel("Tab 1");
        auto* w2 = new QLabel("Tab 2");
        auto* w3 = new QLabel("Tab 3");

        tabs.addTab(w1, "First");
        tabs.addTab(w2, "Second");
        tabs.addTab(w3, "Third");

        tabs.setActiveTab(2);
        QCOMPARE(tabs.activeIndex(), 2);
        QCOMPARE(tabs.activeWidget(), w3);
    }

    void testIndexOf() {
        DBExplorerTabWidget tabs;
        auto* w1 = new QLabel("Tab 1");
        auto* w2 = new QLabel("Tab 2");

        tabs.addTab(w1, "First");
        tabs.addTab(w2, "Second");

        QCOMPARE(tabs.indexOf(w1), 0);
        QCOMPARE(tabs.indexOf(w2), 1);
    }

    void testTabProperties() {
        DBExplorerTabWidget tabs;
        auto* w1 = new QLabel("Tab 1");
        tabs.addTab(w1, "Original");

        tabs.setTabLabel(0, "Renamed");
        tabs.setTabTooltip(0, "This is tab 1");
        // Properties set without crash
    }

    void testTabBarVisibility() {
        DBExplorerTabWidget tabs;
        tabs.setTabBarVisible(true);
        tabs.setTabBarVisible(false);
        // Toggling without crash
    }

    void testTabClosable() {
        DBExplorerTabWidget tabs;
        tabs.setTabClosable(true);
        tabs.setTabDraggable(true);
        // Settings applied without crash
    }

    void testAddTabWithIcon() {
        DBExplorerTabWidget tabs;
        auto* w1 = new QLabel("Tab with Icon");
        QIcon icon = QIcon::fromTheme("document-new");
        int idx = tabs.addTab(w1, icon, "Iconic Tab");
        QVERIFY(idx >= 0);
        QCOMPARE(tabs.count(), 1);
    }
};

QTEST_MAIN(tst_DBExplorerTabWidget)
#include "tst_DBExplorerTabWidget.moc"
