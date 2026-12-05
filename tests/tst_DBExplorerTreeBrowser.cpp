#include <QTest>
#include <QApplication>
#include <QSignalSpy>
#include <QTreeView>
#include <DBExplorerUI/DBExplorerTreeBrowser.h>

using namespace DBExplorerUI;

class tst_DBExplorerTreeBrowser : public QObject {
    Q_OBJECT

private slots:
    // ── 기본 생성 ─────────────────────────────────────
    void testEmptyBrowser() {
        DBExplorerTreeBrowser browser;
        QCOMPARE(browser.topLevelCount(), 0);
        QVERIFY(browser.selectedNode() == nullptr);
    }

    // ── 노드 추가/제거 ───────────────────────────────
    void testAddRootNode() {
        DBExplorerTreeBrowser browser;
        auto node = browser.addRootNode("Tables");
        QVERIFY(node != nullptr);
        QCOMPARE(browser.topLevelCount(), 1);
        QCOMPARE(browser.nodeText(node), QString("Tables"));
    }

    void testAddChildNode() {
        DBExplorerTreeBrowser browser;
        auto root = browser.addRootNode("Schema");
        auto child = browser.addChildNode(root, "EMPLOYEES");
        QVERIFY(child != nullptr);
        QCOMPARE(browser.nodeText(child), QString("EMPLOYEES"));
    }

    void testRemoveNode() {
        DBExplorerTreeBrowser browser;
        auto root = browser.addRootNode("Root");
        browser.addChildNode(root, "Child1");
        browser.addChildNode(root, "Child2");
        QCOMPARE(browser.topLevelCount(), 1);

        browser.removeNode(root);
        QCOMPARE(browser.topLevelCount(), 0);
    }

    void testClear() {
        DBExplorerTreeBrowser browser;
        browser.addRootNode("A");
        browser.addRootNode("B");
        browser.addRootNode("C");
        QCOMPARE(browser.topLevelCount(), 3);

        browser.clear();
        QCOMPARE(browser.topLevelCount(), 0);
    }

    // ── 노드 텍스트/데이터 ────────────────────────────
    void testSetNodeText() {
        DBExplorerTreeBrowser browser;
        auto node = browser.addRootNode("Original");
        browser.setNodeText(node, "Updated");
        QCOMPARE(browser.nodeText(node), QString("Updated"));
    }

    void testSetNodeData() {
        DBExplorerTreeBrowser browser;
        auto node = browser.addRootNode("Test");
        browser.setNodeData(node, Qt::UserRole, QVariant(42));
        QCOMPARE(browser.nodeData(node, Qt::UserRole).toInt(), 42);
    }

    // ── Expand / Collapse ─────────────────────────────
    void testExpandCollapse() {
        DBExplorerTreeBrowser browser;
        auto root = browser.addRootNode("Root");
        browser.addChildNode(root, "Child");

        QSignalSpy expandSpy(&browser, &DBExplorerTreeBrowser::nodeExpanded);
        QSignalSpy collapseSpy(&browser, &DBExplorerTreeBrowser::nodeCollapsed);

        browser.expandNode(root);
        // expandNode은 내부적으로 QTreeView expand를 호출
        auto* tree = browser.internalTree();
        QVERIFY(tree != nullptr);

        browser.collapseNode(root);
    }

    void testExpandAll() {
        DBExplorerTreeBrowser browser;
        auto r1 = browser.addRootNode("R1");
        browser.addChildNode(r1, "C1");
        auto r2 = browser.addRootNode("R2");
        browser.addChildNode(r2, "C2");

        browser.expandAll();
        auto* tree = browser.internalTree();
        QVERIFY(tree != nullptr);
        // expandAll 후 collapseAll이 크래시 없이 동작
        browser.collapseAll();
    }

    // ── Selection Signals ─────────────────────────────
    void testNodeClickedSignal() {
        DBExplorerTreeBrowser browser;
        QSignalSpy spy(&browser, &DBExplorerTreeBrowser::nodeClicked);
        // 시그널이 연결 가능한지 확인
        QVERIFY(spy.isValid());
    }

    void testNodeDoubleClickedSignal() {
        DBExplorerTreeBrowser browser;
        QSignalSpy spy(&browser, &DBExplorerTreeBrowser::nodeDoubleClicked);
        QVERIFY(spy.isValid());
    }

    // ── Filter / Search ───────────────────────────────
    void testFilterEnabled() {
        DBExplorerTreeBrowser browser;
        browser.setFilterEnabled(true);
        browser.setFilterPlaceholder("Search...");
        // 필터 활성화 후 크래시 없이 동작 확인
    }

    void testSetFilterText() {
        DBExplorerTreeBrowser browser;
        browser.setFilterEnabled(true);
        browser.addRootNode("EMPLOYEES");
        browser.addRootNode("DEPARTMENTS");
        browser.addRootNode("SALARIES");

        browser.setFilterText("EMP");
        QCOMPARE(browser.filterText(), QString("EMP"));
    }

    void testFilterChangedSignal() {
        DBExplorerTreeBrowser browser;
        browser.setFilterEnabled(true);
        QSignalSpy spy(&browser, &DBExplorerTreeBrowser::filterChanged);
        QVERIFY(spy.isValid());

        browser.setFilterText("test");
        QVERIFY(spy.count() >= 1);
    }

    void testClearFilter() {
        DBExplorerTreeBrowser browser;
        browser.setFilterEnabled(true);
        browser.addRootNode("Node1");
        browser.addRootNode("Node2");

        browser.setFilterText("Node1");
        browser.setFilterText("");
        QCOMPARE(browser.filterText(), QString());
    }

    // ── Appearance ────────────────────────────────────
    void testAnimated() {
        DBExplorerTreeBrowser browser;
        browser.setAnimated(true);
        browser.setAnimated(false);
        // 크래시 없이 동작 확인
    }

    void testHeaderVisible() {
        DBExplorerTreeBrowser browser;
        browser.setHeaderVisible(false);
        browser.setHeaderVisible(true);
    }

    // ── Lazy Load ─────────────────────────────────────
    void testLazyLoadSignal() {
        DBExplorerTreeBrowser browser;
        QSignalSpy spy(&browser, &DBExplorerTreeBrowser::lazyLoadRequested);
        QVERIFY(spy.isValid());
    }

    void testNodeExpandableFlag() {
        DBExplorerTreeBrowser browser;
        auto node = browser.addRootNode("LazyNode");
        browser.setNodeExpandable(node, true);
        browser.setNodeLoaded(node, false);
        QVERIFY(!browser.isNodeLoaded(node));

        browser.setNodeLoaded(node, true);
        QVERIFY(browser.isNodeLoaded(node));
    }

    // ── TopLevel 접근 ─────────────────────────────────
    void testTopLevelNode() {
        DBExplorerTreeBrowser browser;
        auto n1 = browser.addRootNode("First");
        auto n2 = browser.addRootNode("Second");
        QCOMPARE(browser.topLevelCount(), 2);
        QCOMPARE(browser.topLevelNode(0), n1);
        QCOMPARE(browser.topLevelNode(1), n2);
    }
};

QTEST_MAIN(tst_DBExplorerTreeBrowser)
#include "tst_DBExplorerTreeBrowser.moc"
