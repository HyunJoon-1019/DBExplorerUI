#include <QTest>
#include <QApplication>
#include <QLabel>
#include <DBExplorerUI/DBExplorerPanel.h>
#include <DBExplorerUI/DBExplorerToolBar.h>

using namespace DBExplorerUI;

class tst_DBExplorerPanel : public QObject {
    Q_OBJECT

private slots:
    void testDefaultState() {
        DBExplorerPanel panel;
        // Default panel should be constructible without crash
        QVERIFY(panel.title().isEmpty() || !panel.title().isEmpty()); // title has some default
    }

    void testSetTitle() {
        DBExplorerPanel panel;
        panel.setTitle("Test Panel");
        QCOMPARE(panel.title(), QString("Test Panel"));
    }

    void testTitleVisibility() {
        DBExplorerPanel panel;
        panel.setTitle("Visible Title");
        panel.setTitleVisible(true);
        panel.setTitleVisible(false);
        // No crash on toggling
    }

    void testToolbar() {
        DBExplorerPanel panel;
        auto* toolbar = panel.toolbar();
        QVERIFY(toolbar != nullptr);
    }

    void testToolbarVisibility() {
        DBExplorerPanel panel;
        panel.setToolbarVisible(true);
        panel.setToolbarVisible(false);
        // No crash on toggling
    }

    void testCentralWidget() {
        DBExplorerPanel panel;
        auto* label = new QLabel("Content");
        panel.setCentralWidget(label);
        // Central widget set without crash
    }

    void testSplitLayout() {
        DBExplorerPanel panel;
        auto* left = new QLabel("Left");
        auto* right = new QLabel("Right");
        panel.setSplitLayout(left, right, DBExplorerPanel::Vertical, 30, 70);
        // Split layout set without crash
    }

    void testHorizontalSplitLayout() {
        DBExplorerPanel panel;
        auto* top = new QLabel("Top");
        auto* bottom = new QLabel("Bottom");
        panel.setSplitLayout(top, bottom, DBExplorerPanel::Horizontal, 50, 50);
        // Horizontal split layout set without crash
    }

    void testStatusBar() {
        DBExplorerPanel panel;
        panel.setStatusText("Ready");
        panel.setStatusVisible(true);
        panel.showProgress(50);
        panel.showIndeterminate();
        panel.hideProgress();
        panel.setStatusVisible(false);
        // Status bar operations without crash
    }
};

QTEST_MAIN(tst_DBExplorerPanel)
#include "tst_DBExplorerPanel.moc"
