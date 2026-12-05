#include <QTest>
#include <QApplication>
#include <QSignalSpy>
#include <DBExplorerUI/DBExplorerScintilla.h>

using namespace DBExplorerUI;

class tst_DBExplorerScintilla : public QObject {
    Q_OBJECT

private slots:
    // ── setText / text 라운드트립 ──────────────────────
    void testSetTextRoundTrip() {
        DBExplorerScintilla sci;
        QVERIFY(sci.isEmpty());
        QCOMPARE(sci.text(), QString());

        sci.setText("SELECT * FROM dual");
        QVERIFY(!sci.isEmpty());
        QCOMPARE(sci.text(), QString("SELECT * FROM dual"));
    }

    void testSetTextOverwrite() {
        DBExplorerScintilla sci;
        sci.setText("first");
        sci.setText("second");
        QCOMPARE(sci.text(), QString("second"));
    }

    void testClear() {
        DBExplorerScintilla sci;
        sci.setText("some content");
        sci.clear();
        QVERIFY(sci.isEmpty());
        QCOMPARE(sci.text(), QString());
    }

    // ── setLanguage (SyntaxMode) ──────────────────────
    void testDefaultSyntaxMode() {
        DBExplorerScintilla sci;
        QCOMPARE(sci.syntaxMode(), DBExplorerScintilla::Plain);
    }

    void testSetSyntaxModeSQL() {
        DBExplorerScintilla sci;
        sci.setSyntaxMode(DBExplorerScintilla::SQL);
        QCOMPARE(sci.syntaxMode(), DBExplorerScintilla::SQL);
    }

    void testSetSyntaxModeJSON() {
        DBExplorerScintilla sci;
        sci.setSyntaxMode(DBExplorerScintilla::JSON);
        QCOMPARE(sci.syntaxMode(), DBExplorerScintilla::JSON);
    }

    void testSetSyntaxModeXML() {
        DBExplorerScintilla sci;
        sci.setSyntaxMode(DBExplorerScintilla::XML);
        QCOMPARE(sci.syntaxMode(), DBExplorerScintilla::XML);
    }

    void testSetSyntaxModeCPP() {
        DBExplorerScintilla sci;
        sci.setSyntaxMode(DBExplorerScintilla::CPP);
        QCOMPARE(sci.syntaxMode(), DBExplorerScintilla::CPP);
    }

    void testSetSyntaxModePython() {
        DBExplorerScintilla sci;
        sci.setSyntaxMode(DBExplorerScintilla::Python);
        QCOMPARE(sci.syntaxMode(), DBExplorerScintilla::Python);
    }

    // ── Search / Replace ──────────────────────────────
    void testFindText() {
        DBExplorerScintilla sci;
        sci.setText("hello world hello");
        QVERIFY(sci.findText("hello"));
        QVERIFY(!sci.findText("xyz"));
    }

    void testFindTextCaseSensitive() {
        DBExplorerScintilla sci;
        sci.setText("Hello World");
        QVERIFY(sci.findText("Hello", true, true));
        QVERIFY(!sci.findText("hello", true, true));
        QVERIFY(sci.findText("hello", true, false)); // case-insensitive
    }

    void testMatchCount() {
        DBExplorerScintilla sci;
        sci.setText("aaa bbb aaa ccc aaa");
        QCOMPARE(sci.matchCount("aaa"), 3);
        QCOMPARE(sci.matchCount("xyz"), 0);
    }

    void testReplaceText() {
        DBExplorerScintilla sci;
        sci.setText("foo bar foo");
        // findText로 먼저 "foo"를 선택한 후 replace
        sci.findText("foo");
        bool replaced = sci.replaceText("foo", "baz");
        QVERIFY(replaced);
        QVERIFY(sci.text().contains("baz"));
    }

    void testReplaceAllText() {
        DBExplorerScintilla sci;
        sci.setText("aaa bbb aaa ccc aaa");
        int count = sci.replaceAllText("aaa", "xxx");
        QCOMPARE(count, 3);
        QVERIFY(!sci.text().contains("aaa"));
        QCOMPARE(sci.matchCount("xxx"), 3);
    }

    void testHighlightAllMatches() {
        DBExplorerScintilla sci;
        sci.setText("abc def abc ghi abc");
        // highlightAllMatches는 크래시 없이 동작해야 함
        sci.highlightAllMatches("abc");
        sci.clearMatchHighlight();
    }

    // ── Line Number Operations ────────────────────────
    void testLineCount() {
        DBExplorerScintilla sci;
        sci.setText("line1\nline2\nline3");
        QCOMPARE(sci.lineCount(), 3);
    }

    void testGoToLine() {
        DBExplorerScintilla sci;
        sci.setText("L1\nL2\nL3\nL4\nL5");
        sci.goToLine(3);
        QCOMPARE(sci.cursorLine(), 3);
    }

    void testCursorPosition() {
        DBExplorerScintilla sci;
        sci.setText("Hello\nWorld");
        sci.goToLine(1);
        QCOMPARE(sci.cursorLine(), 1);
    }

    void testLineNumbers() {
        DBExplorerScintilla sci;
        sci.setLineNumbers(true);
        QVERIFY(sci.isLineNumbersEnabled());
        sci.setLineNumbers(false);
        QVERIFY(!sci.isLineNumbersEnabled());
    }

    // ── Read-Only Mode ────────────────────────────────
    void testReadOnlyDefault() {
        DBExplorerScintilla sci;
        QVERIFY(!sci.isReadOnly());
    }

    void testSetReadOnly() {
        DBExplorerScintilla sci;
        sci.setReadOnly(true);
        QVERIFY(sci.isReadOnly());

        sci.setReadOnly(false);
        QVERIFY(!sci.isReadOnly());
    }

    void testReadOnlyToggle() {
        DBExplorerScintilla sci;
        sci.setText("initial");
        sci.setReadOnly(true);
        QVERIFY(sci.isReadOnly());
        // 읽기 전용 상태에서도 text()는 정상 반환
        QCOMPARE(sci.text(), QString("initial"));
    }

    // ── Append / Insert ───────────────────────────────
    void testAppendText() {
        DBExplorerScintilla sci;
        sci.setText("A");
        sci.appendText("B");
        QVERIFY(sci.text().contains("A"));
        QVERIFY(sci.text().contains("B"));
    }

    // ── Modified 상태 ─────────────────────────────────
    void testSavePoint() {
        DBExplorerScintilla sci;
        sci.setText("test");
        sci.setSavePoint();
        QVERIFY(!sci.isModified());
    }

    // ── textChanged 시그널 ────────────────────────────
    void testTextChangedSignal() {
        DBExplorerScintilla sci;
        QSignalSpy spy(&sci, &DBExplorerScintilla::textChanged);
        sci.setText("signal test");
        QVERIFY(spy.count() >= 1);
    }

    void testAutoCompleteEscapeCancel() {
        DBExplorerScintilla sci;
        sci.setCompletionWords({"apple", "application", "apt"});
        sci.setText("app");
        sci.setCursorPosition(3);
        sci.show();

        // 자동완성 활성화
        sci.showCompletion();
        // SCI_AUTOCACTIVE = 2102
        bool isActive = (sci.SendScintilla(2102) != 0);
        QVERIFY(isActive);

        // ESC 키 이벤트 전송
        QKeyEvent escPress(QEvent::KeyPress, Qt::Key_Escape, Qt::NoModifier);
        QCoreApplication::sendEvent(sci.editorWidget(), &escPress);

        // ESC 누른 후 자동완성이 즉시 취소되었는지 검증
        bool isActiveAfterEsc = (sci.SendScintilla(2102) != 0);
        QVERIFY(!isActiveAfterEsc);
    }
};

QTEST_MAIN(tst_DBExplorerScintilla)
#include "tst_DBExplorerScintilla.moc"
