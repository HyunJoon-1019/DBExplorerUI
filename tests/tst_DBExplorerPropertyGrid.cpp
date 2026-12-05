#include <QTest>
#include <QApplication>
#include <QJsonObject>
#include <DBExplorerUI/DBExplorerPropertyGrid.h>

using namespace DBExplorerUI;

class tst_DBExplorerPropertyGrid : public QObject {
    Q_OBJECT

private slots:
    void testDefaultState() {
        DBExplorerPropertyGrid grid;
        auto props = grid.allProperties();
        QVERIFY(props.isEmpty());
    }

    void testAddCategory() {
        DBExplorerPropertyGrid grid;
        grid.addCategory("General");
        grid.addCategory("Advanced");
        // Categories added without crash
    }

    void testAddProperty() {
        DBExplorerPropertyGrid grid;
        grid.addCategory("General");
        grid.addProperty("General", "Name", "users", DBExplorerPropertyGrid::String);
        grid.addProperty("General", "Schema", "public", DBExplorerPropertyGrid::String, true);

        QVariant val = grid.propertyValue("General", "Name");
        QCOMPARE(val.toString(), QString("users"));
    }

    void testSetPropertyValue() {
        DBExplorerPropertyGrid grid;
        grid.addCategory("Settings");
        grid.addProperty("Settings", "Timeout", 30, DBExplorerPropertyGrid::Integer);

        grid.setPropertyValue("Settings", "Timeout", 60);
        QCOMPARE(grid.propertyValue("Settings", "Timeout").toInt(), 60);
    }

    void testMultipleTypes() {
        DBExplorerPropertyGrid grid;
        grid.addCategory("Types");
        grid.addProperty("Types", "Text", "hello", DBExplorerPropertyGrid::String);
        grid.addProperty("Types", "Number", 42, DBExplorerPropertyGrid::Integer);
        grid.addProperty("Types", "Decimal", 3.14, DBExplorerPropertyGrid::Double);
        grid.addProperty("Types", "Flag", true, DBExplorerPropertyGrid::Boolean);

        QCOMPARE(grid.propertyValue("Types", "Text").toString(), QString("hello"));
        QCOMPARE(grid.propertyValue("Types", "Number").toInt(), 42);
        QVERIFY(qAbs(grid.propertyValue("Types", "Decimal").toDouble() - 3.14) < 0.01);
        QCOMPARE(grid.propertyValue("Types", "Flag").toBool(), true);
    }

    void testRemoveProperty() {
        DBExplorerPropertyGrid grid;
        grid.addCategory("Cat");
        grid.addProperty("Cat", "Prop1", "val1", DBExplorerPropertyGrid::String);
        grid.addProperty("Cat", "Prop2", "val2", DBExplorerPropertyGrid::String);

        grid.removeProperty("Cat", "Prop1");
        // Prop1 removed; Prop2 still accessible
        QCOMPARE(grid.propertyValue("Cat", "Prop2").toString(), QString("val2"));
    }

    void testRemoveCategory() {
        DBExplorerPropertyGrid grid;
        grid.addCategory("ToRemove");
        grid.addProperty("ToRemove", "Key", "value", DBExplorerPropertyGrid::String);
        grid.removeCategory("ToRemove");
        // Removed without crash
    }

    void testClearAll() {
        DBExplorerPropertyGrid grid;
        grid.addCategory("Cat1");
        grid.addProperty("Cat1", "A", 1, DBExplorerPropertyGrid::Integer);
        grid.addCategory("Cat2");
        grid.addProperty("Cat2", "B", 2, DBExplorerPropertyGrid::Integer);

        grid.clearAll();
        QVERIFY(grid.allProperties().isEmpty());
    }

    void testAppearance() {
        DBExplorerPropertyGrid grid;
        grid.setShowCategories(true);
        grid.setAlternatingRowColors(true);
        grid.setNameColumnWidth(200);
        // Appearance settings applied without crash
    }

    void testPropertyOptions() {
        DBExplorerPropertyGrid grid;
        grid.addCategory("Enum");
        grid.addProperty("Enum", "Color", "Red", DBExplorerPropertyGrid::Enum);
        grid.setPropertyOptions("Enum", "Color", {"Red", "Green", "Blue"});
        // Options set without crash
    }

    void testPropertyTooltip() {
        DBExplorerPropertyGrid grid;
        grid.addCategory("Cat");
        grid.addProperty("Cat", "Name", "test", DBExplorerPropertyGrid::String);
        grid.setPropertyTooltip("Cat", "Name", "Enter the table name");
        // Tooltip set without crash
    }

    void testPropertyReadOnly() {
        DBExplorerPropertyGrid grid;
        grid.addCategory("Cat");
        grid.addProperty("Cat", "Editable", "yes", DBExplorerPropertyGrid::String, false);
        grid.setPropertyReadOnly("Cat", "Editable", true);
        // Read-only toggled without crash
    }

    void testAllProperties() {
        DBExplorerPropertyGrid grid;
        grid.addCategory("A");
        grid.addProperty("A", "X", 1, DBExplorerPropertyGrid::Integer);
        grid.addProperty("A", "Y", 2, DBExplorerPropertyGrid::Integer);

        auto all = grid.allProperties();
        QVERIFY(all.size() >= 2);
    }
};

QTEST_MAIN(tst_DBExplorerPropertyGrid)
#include "tst_DBExplorerPropertyGrid.moc"
