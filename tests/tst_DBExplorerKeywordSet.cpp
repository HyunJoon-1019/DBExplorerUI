#include <QTest>
#include <QApplication>
#include <QTemporaryDir>
#include <QFile>
#include <DBExplorerUI/DBExplorerKeywordSet.h>
#include <DBExplorerUI/DBExplorerEditor.h>
#include <DBExplorerUI/DBExplorerScintilla.h>

using namespace DBExplorerUI;
using KS = DBExplorerKeywordSet;

class tst_DBExplorerKeywordSet : public QObject {
    Q_OBJECT

    static void writeFile(const QString& path, const QByteArray& content) {
        QFile f(path);
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.write(content);
    }
    static int styleAt(DBExplorerEditor& editor, int pos) {
        auto* sci = editor.scintilla();
        sci->SendScintilla(4003 /*SCI_COLOURISE*/, 0, -1);
        return int(sci->SendScintilla(2010 /*SCI_GETSTYLEAT*/, uintptr_t(pos)));
    }

private slots:
    void testBuiltin() {
        const KS set = KS::builtin();
        QVERIFY(!set.isEmpty());
        QCOMPARE(set.name(), QString("rdbms-common"));
        QCOMPARE(set.categoryOf("select"), int(KS::Keywords));
        QCOMPARE(set.categoryOf("BEGIN"), int(KS::Keywords));
        QCOMPARE(set.categoryOf("ABS"), int(KS::Functions));
        QCOMPARE(set.categoryOf("LOOP"), int(KS::Procedural));
        QCOMPARE(set.categoryOf("VARCHAR"), int(KS::Types));
        QCOMPARE(set.categoryOf("LEVEL"), -1);   // 식별자 제외 단어
        QVERIFY(set.words(KS::Packages).isEmpty());
        QVERIFY(KS::builtin("no-such").isEmpty());
    }

    void testExtendsAddRemoveAndPriority() {
        const QByteArray json = R"({
            "name": "child", "extends": "rdbms-common",
            "keywords":   { "add": ["CONNECT", "CONTINUE"], "remove": ["MERGE"] },
            "functions":  { "add": ["NVL", "SELECT"] },
            "packages":   ["DBMS_OUTPUT"],
            "_comment": "ignored"
        })";
        QString err;
        const KS set = KS::fromJson(json, {}, &err);
        QVERIFY2(!set.isEmpty(), qPrintable(err));
        QCOMPARE(set.name(), QString("child"));
        QCOMPARE(set.categoryOf("CONNECT"), int(KS::Keywords));
        QCOMPARE(set.categoryOf("CONTINUE"), int(KS::Keywords));   // procedural → keywords 로 승격
        QCOMPARE(set.categoryOf("MERGE"), -1);                       // remove
        QCOMPARE(set.categoryOf("NVL"), int(KS::Functions));
        QCOMPARE(set.categoryOf("SELECT"), int(KS::Keywords));       // 낮은 분류로는 내려가지 않음
        QCOMPARE(set.categoryOf("dbms_output"), int(KS::Packages));
        QCOMPARE(set.categoryOf("ABS"), int(KS::Functions));         // 상속
    }

    void testResolverAndOverlay() {
        QTemporaryDir dir;
        writeFile(dir.filePath("family.json"),
                  R"({"name":"family","extends":"rdbms-common","types":{"add":["VARCHAR2"]}})");
        writeFile(dir.filePath("db.json"),
                  R"({"name":"db","extends":"family","keywords":{"add":["ROWNUM"]}})");
        writeFile(dir.filePath("user.json"),
                  R"({"packages":{"add":["PKG_COMMON"]},"keywords":{"remove":["ROWNUM"]},"extends":"ignored"})");

        const auto resolver = [&](const QString& name) {
            const QString p = dir.filePath(name + ".json");
            return QFile::exists(p) ? p : QString();
        };
        QString err;
        KS set = KS::fromFile(dir.filePath("db.json"), resolver, &err);
        QVERIFY2(!set.isEmpty(), qPrintable(err));
        QCOMPARE(set.categoryOf("VARCHAR2"), int(KS::Types));
        QCOMPARE(set.categoryOf("ROWNUM"), int(KS::Keywords));
        QCOMPARE(set.categoryOf("SELECT"), int(KS::Keywords));

        QVERIFY(set.applyOverlayFile(dir.filePath("user.json"), &err));
        QCOMPARE(set.name(), QString("db"));
        QCOMPARE(set.categoryOf("PKG_COMMON"), int(KS::Packages));
        QCOMPARE(set.categoryOf("ROWNUM"), -1);
    }

    void testErrors() {
        QString err;
        QVERIFY(KS::fromJson("{ broken", {}, &err).isEmpty());
        QVERIFY(!err.isEmpty());
        err.clear();
        QVERIFY(KS::fromJson(R"({"extends":"missing-parent"})", {}, &err).isEmpty());
        QVERIFY(!err.isEmpty());
        QVERIFY(KS::fromFile("Z:/no/such/file.json", {}, &err).isEmpty());
        // 순환 extends 는 깊이 제한으로 실패
        QTemporaryDir dir;
        writeFile(dir.filePath("a.json"), R"({"extends":"b"})");
        writeFile(dir.filePath("b.json"), R"({"extends":"a"})");
        const auto resolver = [&](const QString& n) { return dir.filePath(n + ".json"); };
        QVERIFY(KS::fromFile(dir.filePath("a.json"), resolver, &err).isEmpty());
    }

    void testCompletionAndLexerLists() {
        KS set;
        set.add(KS::Keywords, {"Select"});
        set.add(KS::Functions, {"to_char"});
        set.add(KS::Packages, {"sp_help", "DBMS_OUTPUT"});
        QCOMPARE(set.completionWords(KS::CompletionCase::Upper),
                 QStringList({"SELECT", "TO_CHAR", "sp_help", "DBMS_OUTPUT"}));   // packages 원문 유지
        QCOMPARE(set.completionWords(KS::CompletionCase::Lower),
                 QStringList({"select", "to_char", "sp_help", "DBMS_OUTPUT"}));
        QCOMPARE(set.lexerList(KS::Packages), QByteArray("sp_help dbms_output"));

        // 자동완성 전용: 강조 목록에는 없고, 강조 단어와 겹치면 한 번만 나온다
        const KS json = KS::fromJson(R"({"keywords":["SELECT"],"completion":["day","select","Month"]})");
        QCOMPARE(json.categoryOf("DAY"), -1);
        QVERIFY(!json.lexerList(KS::Keywords).contains("day"));
        QCOMPARE(json.completionWords(KS::CompletionCase::Upper), QStringList({"SELECT", "DAY", "MONTH"}));
        QCOMPARE(KS::lexerSlot(KS::Commands), 3);
        QCOMPARE(KS::lexerSlot(KS::Packages), 6);
    }

    void testEditorDefaultAndCompletion() {
        DBExplorerEditor editor;
        editor.setSyntaxMode(DBExplorerEditor::SQL);
        const QStringList words = editor.scintilla()->completionWords();
        QVERIFY(words.contains("SELECT"));
        QVERIFY(words.contains("COALESCE"));

        editor.setCompletionWords({"EMP_ID", "select"});   // 사용자 단어 + 키워드, 대소문자 무시 중복 제거
        const QStringList merged = editor.scintilla()->completionWords();
        QVERIFY(merged.contains("EMP_ID"));
        QCOMPARE(merged.filter("select", Qt::CaseInsensitive).size(), 1);

        editor.setCompletionCase(KS::CompletionCase::Lower);
        QVERIFY(editor.scintilla()->completionWords().contains("coalesce"));

        // Plain 모드에서는 키워드 자동완성 없음
        editor.setSyntaxMode(DBExplorerEditor::Plain);
        QVERIFY(!editor.scintilla()->completionWords().contains("coalesce"));
    }

    void testEditorStylesPerCategory() {
        DBExplorerEditor editor;
        editor.setSyntaxMode(DBExplorerEditor::SQL);
        KS set = KS::builtin();
        set.add(KS::Packages, {"DBMS_OUTPUT"});
        set.add(KS::Commands, {"SPOOL"});
        editor.setKeywordSet(set);
        //            0         1         2         3
        //            0123456789012345678901234567890123
        editor.setText("SELECT LOOP DBMS_OUTPUT VARCHAR ABS\nSPOOL x");
        QCOMPARE(styleAt(editor, 0), 5);    // SCE_SQL_WORD
        QCOMPARE(styleAt(editor, 7), 20);   // SCE_SQL_USER2 (procedural)
        QCOMPARE(styleAt(editor, 12), 21);  // SCE_SQL_USER3 (packages)
        QCOMPARE(styleAt(editor, 24), 16);  // SCE_SQL_WORD2 (types)
        QCOMPARE(styleAt(editor, 32), 19);  // SCE_SQL_USER1 (functions)
        QCOMPARE(styleAt(editor, 36), 8);   // SCE_SQL_SQLPLUS (commands)
        QVERIFY(editor.keywordSet().contains("DBMS_OUTPUT"));
    }
};

QTEST_MAIN(tst_DBExplorerKeywordSet)
#include "tst_DBExplorerKeywordSet.moc"
