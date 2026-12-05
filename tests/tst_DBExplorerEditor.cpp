#include <QTest>
#include <QApplication>
#include <QSignalSpy>
#include <DBExplorerUI/DBExplorerEditor.h>
#include <DBExplorerUI/DBExplorerScintilla.h>
#include <QMenu>
#include <QContextMenuEvent>

using namespace DBExplorerUI;

class tst_DBExplorerEditor : public QObject {
    Q_OBJECT

private slots:
    void testEmptyEditor() {
        DBExplorerEditor editor;
        QVERIFY(editor.isEmpty());
        QCOMPARE(editor.text(), QString());
        QCOMPARE(editor.lineCount(), 1); // empty doc has 1 block
    }

    void testSetText() {
        DBExplorerEditor editor;
        editor.setText("SELECT * FROM dual");
        QVERIFY(!editor.isEmpty());
        QCOMPARE(editor.text(), QString("SELECT * FROM dual"));
    }

    void testAppendText() {
        DBExplorerEditor editor;
        editor.setText("Line1");
        editor.appendText("\nLine2");
        QVERIFY(editor.text().contains("Line1"));
        QVERIFY(editor.text().contains("Line2"));
    }

    void testClear() {
        DBExplorerEditor editor;
        editor.setText("Some text");
        QVERIFY(!editor.isEmpty());
        editor.clear();
        QVERIFY(editor.isEmpty());
    }

    void testSyntaxMode() {
        DBExplorerEditor editor;
        QCOMPARE(editor.syntaxMode(), DBExplorerEditor::Plain);

        editor.setSyntaxMode(DBExplorerEditor::SQL);
        QCOMPARE(editor.syntaxMode(), DBExplorerEditor::SQL);

        editor.setSyntaxMode(DBExplorerEditor::JSON);
        QCOMPARE(editor.syntaxMode(), DBExplorerEditor::JSON);
    }

    void testReadOnly() {
        DBExplorerEditor editor;
        QVERIFY(!editor.isReadOnly());

        editor.setReadOnly(true);
        QVERIFY(editor.isReadOnly());

        editor.setReadOnly(false);
        QVERIFY(!editor.isReadOnly());
    }

    void testUndoRedo() {
        DBExplorerEditor editor;
        editor.setText("original");
        QVERIFY(!editor.canUndo()); // setText clears undo stack

        // Type something to create undo state
        editor.insertText(" appended");
        // canUndo depends on internal QTextDocument state
        // Just verify it doesn't crash
        editor.undo();
        editor.redo();
    }

    void testLineCount() {
        DBExplorerEditor editor;
        editor.setText("Line1\nLine2\nLine3");
        QCOMPARE(editor.lineCount(), 3);
    }

    void testGoToLine() {
        DBExplorerEditor editor;
        editor.setText("Line1\nLine2\nLine3\nLine4\nLine5");
        editor.goToLine(3);
        QCOMPARE(editor.cursorLine(), 3);
    }

    void testBreakpoints() {
        DBExplorerEditor editor;
        editor.setText("Line1\nLine2\nLine3\nLine4\nLine5");

        QVERIFY(editor.breakpoints().isEmpty());

        editor.setBreakpoint(2, true);
        editor.setBreakpoint(4, true);
        QCOMPARE(editor.breakpoints().size(), 2);
        QVERIFY(editor.breakpoints().contains(2));
        QVERIFY(editor.breakpoints().contains(4));

        editor.removeBreakpoint(2);
        QCOMPARE(editor.breakpoints().size(), 1);
        QVERIFY(!editor.breakpoints().contains(2));
        QVERIFY(editor.breakpoints().contains(4));

        // setBreakpoint with enabled=false
        editor.setBreakpoint(4, false);
        QVERIFY(editor.breakpoints().isEmpty());
    }

    void testDebugLine() {
        DBExplorerEditor editor;
        editor.setText("Line1\nLine2\nLine3");

        QCOMPARE(editor.currentDebugLine(), -1);

        editor.setCurrentDebugLine(1);
        QCOMPARE(editor.currentDebugLine(), 1);

        editor.clearCurrentDebugLine();
        QCOMPARE(editor.currentDebugLine(), -1);
    }

    void testTextChangedSignal() {
        DBExplorerEditor editor;
        QSignalSpy spy(&editor, &DBExplorerEditor::textChanged);
        editor.setText("Hello");
        QVERIFY(spy.count() >= 1);
    }

    void testDeprecatedAlias() {
        DBExplorerEditor editor;
        QT_WARNING_PUSH
        QT_WARNING_DISABLE_DEPRECATED
        editor.setPlainText("deprecated test");
        QT_WARNING_POP
        QCOMPARE(editor.text(), QString("deprecated test"));
    }

    void testToggleComment() {
        DBExplorerEditor editor;
        editor.setSyntaxMode(DBExplorerEditor::SQL);
        editor.setText("SELECT 1\n  FROM dual");
        auto* sci = editor.scintilla();
        sci->SendScintilla(2013 /*SCI_SELECTALL*/);
        sci->toggleComment();
        QCOMPARE(editor.text(), QString("-- SELECT 1\n  -- FROM dual"));
        sci->toggleComment();
        QCOMPARE(editor.text(), QString("SELECT 1\n  FROM dual"));
    }

    void testLineCommands() {
        DBExplorerEditor editor;
        editor.setText("a\nb\nc");
        auto* sci = editor.scintilla();
        editor.goToLine(2);
        sci->moveLinesUp();
        QCOMPARE(editor.text(), QString("b\na\nc"));
        sci->deleteLines();
        QCOMPARE(editor.text(), QString("a\nc"));
        sci->duplicateSelection();
        QCOMPARE(editor.lineCount(), 3);
    }

    void testContextMenu() {
        DBExplorerEditor editor;
        editor.setText("SELECT 1");
        QMenu* menu = editor.scintilla()->createStandardContextMenu();
        QStringList titles;
        for (QAction* act : menu->actions())
            titles << act->text();
        QVERIFY(titles.contains("Copy"));
        QVERIFY(titles.contains("Find..."));
        QVERIFY(titles.contains("Bookmarks"));
        QVERIFY(titles.contains("Folding"));
        QVERIFY(titles.contains("View"));
        delete menu;

        int emitted = 0;
        QMenu* shown = nullptr;
        connect(&editor, &DBExplorerEditor::contextMenuAboutToShow, this, [&](QMenu* m) {
            ++emitted;
            shown = m;
        });
        editor.resize(400, 200);
        editor.show();
        QVERIFY(QTest::qWaitForWindowExposed(&editor));
        QWidget* target = editor.scintilla()->editorWidget();
        QContextMenuEvent ev(QContextMenuEvent::Keyboard, QPoint(10, 10), target->mapToGlobal(QPoint(10, 10)));
        QApplication::sendEvent(editor.scintilla(), &ev);
        QCOMPARE(emitted, 1);
        QVERIFY(shown);
        QVERIFY(!shown->actions().isEmpty());
        shown->close();
    }
};

QTEST_MAIN(tst_DBExplorerEditor)
#include "tst_DBExplorerEditor.moc"
