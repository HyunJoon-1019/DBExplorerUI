#include <QTest>
#include <QApplication>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <DBExplorerUI/DBExplorerJsonViewer.h>

using namespace DBExplorerUI;

class tst_DBExplorerJsonViewer : public QObject {
    Q_OBJECT

private slots:
    void testDefaultState() {
        DBExplorerJsonViewer viewer;
        QVERIFY(viewer.toolbar() != nullptr);
    }

    void testSetJsonString() {
        DBExplorerJsonViewer viewer;
        QString json = R"({"name": "Alice", "age": 30, "city": "Seoul"})";
        viewer.setJson(json);
        // Parse and display without crash
    }

    void testSetJsonObject() {
        DBExplorerJsonViewer viewer;
        QJsonObject obj;
        obj["name"] = "Bob";
        obj["score"] = 95.5;
        obj["active"] = true;
        viewer.setJson(obj);
    }

    void testSetJsonArray() {
        DBExplorerJsonViewer viewer;
        QJsonArray arr;
        arr.append("item1");
        arr.append("item2");
        arr.append(42);
        viewer.setJson(arr);
    }

    void testSetJsonDocument() {
        DBExplorerJsonViewer viewer;
        QJsonObject obj;
        obj["key"] = "value";
        QJsonDocument doc(obj);
        viewer.setJson(doc);
    }

    void testToJson() {
        DBExplorerJsonViewer viewer;
        QJsonObject obj;
        obj["hello"] = "world";
        viewer.setJson(obj);
        QString output = viewer.toJson(true);
        QVERIFY(output.contains("hello"));
        QVERIFY(output.contains("world"));
    }

    void testClear() {
        DBExplorerJsonViewer viewer;
        viewer.setJson(R"({"a":1})");
        viewer.clear();
        // Cleared without crash
    }

    void testNestedJson() {
        DBExplorerJsonViewer viewer;
        QString json = R"({
            "user": {
                "name": "Charlie",
                "address": {
                    "city": "Busan",
                    "zip": "12345"
                },
                "tags": ["admin", "user"]
            }
        })";
        viewer.setJson(json);
        // Nested JSON parsed without crash
    }

    void testExpandCollapse() {
        DBExplorerJsonViewer viewer;
        viewer.setJson(R"({"a":{"b":{"c":1}}})");
        viewer.expandAll();
        viewer.collapseAll();
        viewer.expandToDepth(1);
        // Navigation without crash
    }

    void testAppearanceSettings() {
        DBExplorerJsonViewer viewer;
        viewer.setShowToolbar(true);
        viewer.setShowTypes(false);
        viewer.setShowArrayIndices(true);
        viewer.setEditable(false);
        viewer.setMaxArrayDisplay(500);
        // Appearance settings applied without crash
    }

    void testFilter() {
        DBExplorerJsonViewer viewer;
        viewer.setJson(R"({"name":"Alice","age":30,"city":"Seoul"})");
        viewer.setFilterEnabled(true);
        viewer.setFilterText("name");
        // Filter applied without crash
    }

    void testEmptyJson() {
        DBExplorerJsonViewer viewer;
        viewer.setJson("{}");
        viewer.setJson("[]");
        viewer.setJson("");
        // Empty JSON handled without crash
    }
};

QTEST_MAIN(tst_DBExplorerJsonViewer)
#include "tst_DBExplorerJsonViewer.moc"
