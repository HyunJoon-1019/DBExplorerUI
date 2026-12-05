#include <QtTest>
#include <QApplication>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#include <DBExplorerUI/DBExplorerScintilla.h>
#include <DBExplorerUI/DBExplorerSqlFormatter.h>

using namespace DBExplorerUI;

class tst_DBExplorerSqlFormatter : public QObject {
    Q_OBJECT

private slots:
    void basicSelect();
    void keywordCase();
    void keepsStringLiteral();
    void keepsComments();
    void joinStyleAfter();
    void emptyInput();
    void koreanIdentifier();
    void eolIsNormalized();
    void editorFormatSelection();
    void editorFormatSelectionAndUndo();
    void editorNoSelectionIgnored();
    void editorReadOnlyIgnored();
    void goldenOutputs();
    void defaultOptionsAndOverride();
    void optionsDialogHandler();
};

void tst_DBExplorerSqlFormatter::basicSelect() {
    const QString out = DBExplorerSqlFormatter::format(
        QStringLiteral("select a, b, c from table1 where a = 1 and b = 2"));
    QVERIFY(out.contains(QStringLiteral("SELECT")));
    QVERIFY(out.contains(QStringLiteral("FROM")));
    QVERIFY(out.contains(QStringLiteral("WHERE")));
    QVERIFY(out.contains(QStringLiteral("AND")));
    QVERIFY2(out.count(QLatin1Char('\n')) >= 3, qPrintable(out));
    QVERIFY(out.contains(QStringLiteral("table1")));  // 식별자는 원본 유지
}

void tst_DBExplorerSqlFormatter::keywordCase() {
    SqlFormatOptions opt;
    opt.keywordCase = 2;
    const QString lower = DBExplorerSqlFormatter::format(
        QStringLiteral("SELECT A FROM T WHERE A = 1"), opt);
    QVERIFY2(lower.contains(QStringLiteral("select")), qPrintable(lower));
    QVERIFY2(lower.contains(QStringLiteral("from")), qPrintable(lower));
    QVERIFY(!lower.contains(QStringLiteral("SELECT")));

    opt.keywordCase = 1;
    const QString upper = DBExplorerSqlFormatter::format(
        QStringLiteral("select a from t where a = 1"), opt);
    QVERIFY(upper.contains(QStringLiteral("SELECT")));
    QVERIFY(upper.contains(QStringLiteral("WHERE")));
}

void tst_DBExplorerSqlFormatter::keepsStringLiteral() {
    const QString out = DBExplorerSqlFormatter::format(
        QStringLiteral("select 'select from where' as x from dual"));
    QVERIFY2(out.contains(QStringLiteral("'select from where'")), qPrintable(out));
}

void tst_DBExplorerSqlFormatter::keepsComments() {
    const QString out = DBExplorerSqlFormatter::format(
        QStringLiteral("select a /* keep me */ from t -- tail comment\nwhere a = 1"));
    QVERIFY2(out.contains(QStringLiteral("keep me")), qPrintable(out));
    QVERIFY2(out.contains(QStringLiteral("tail comment")), qPrintable(out));
}

void tst_DBExplorerSqlFormatter::joinStyleAfter() {
    SqlFormatOptions opt;
    opt.joinStyle = SqlJoinStyle::NewlineAfter;
    const QString out = DBExplorerSqlFormatter::format(
        QStringLiteral("select * from a inner join b on a.id = b.id where a.x = 1"), opt);
    QVERIFY2(out.contains(QStringLiteral("JOIN")), qPrintable(out));
    QVERIFY2(out.contains(QStringLiteral("ON")), qPrintable(out));
}

void tst_DBExplorerSqlFormatter::emptyInput() {
    QCOMPARE(DBExplorerSqlFormatter::format(QString()), QString());
    QCOMPARE(DBExplorerSqlFormatter::format(QStringLiteral("   \n ")), QStringLiteral("   \n "));
}

void tst_DBExplorerSqlFormatter::koreanIdentifier() {
    const QString out = DBExplorerSqlFormatter::format(
        QStringLiteral("select 이름, 나이 from 사원 where 부서 = '영업'"));
    QVERIFY2(out.contains(QStringLiteral("이름")), qPrintable(out));
    QVERIFY2(out.contains(QStringLiteral("사원")), qPrintable(out));
    QVERIFY2(out.contains(QStringLiteral("'영업'")), qPrintable(out));
}

void tst_DBExplorerSqlFormatter::eolIsNormalized() {
    const QString out = DBExplorerSqlFormatter::format(
        QStringLiteral("select a,\r\n b from t\r\nwhere a=1"));
    QVERIFY(!out.contains(QLatin1Char('\r')));
}

void tst_DBExplorerSqlFormatter::editorFormatSelection() {
    DBExplorerScintilla ed;
    ed.setSyntaxMode(DBExplorerScintilla::SQL);
    ed.setText(QStringLiteral("select 1 from dual;\nselect a,b from t where a=1;"));
    // 두 번째 문장만 선택 → 첫 문장은 그대로여야 한다
    const QString all = ed.text();
    const int nFrom = all.indexOf(QStringLiteral("select a,b"));
    ed.show();
    QVERIFY(QTest::qWaitForWindowExposed(&ed));
    ed.setCursorPosition(nFrom);
    QTest::keyClick(ed.focusProxy(), Qt::Key_End, Qt::ControlModifier | Qt::ShiftModifier);
    QVERIFY(!ed.selectedText().isEmpty());
    ed.formatSql();
    const QString after = ed.text();
    QVERIFY2(after.startsWith(QStringLiteral("select 1 from dual;\n")), qPrintable(after));
    QVERIFY2(after.contains(QStringLiteral("SELECT")), qPrintable(after));
}

void tst_DBExplorerSqlFormatter::editorNoSelectionIgnored() {
    DBExplorerScintilla ed;
    ed.setSyntaxMode(DBExplorerScintilla::SQL);
    const QString orig = QStringLiteral("select a,b from t where a=1");
    ed.setText(orig);
    ed.formatSql();  // 선택 없음 → 전체 포맷하지 않음
    QCOMPARE(ed.text(), orig);
}

void tst_DBExplorerSqlFormatter::editorFormatSelectionAndUndo() {
    DBExplorerScintilla ed;
    ed.setSyntaxMode(DBExplorerScintilla::SQL);
    const QString orig = QStringLiteral("select a,b from t where a=1");
    ed.setText(orig);
    ed.show();
    QVERIFY(QTest::qWaitForWindowExposed(&ed));
    ed.setCursorPosition(0);
    QTest::keyClick(ed.focusProxy(), Qt::Key_End, Qt::ControlModifier | Qt::ShiftModifier);
    ed.formatSql();
    QVERIFY(ed.text() != orig);
    QVERIFY(ed.text().contains(QStringLiteral("SELECT")));
    ed.undo();  // 한 번의 Undo 로 복원
    QCOMPARE(ed.text(), orig);
}

void tst_DBExplorerSqlFormatter::editorReadOnlyIgnored() {
    DBExplorerScintilla ed;
    ed.setSyntaxMode(DBExplorerScintilla::SQL);
    const QString orig = QStringLiteral("select a from t");
    ed.setText(orig);
    ed.show();
    QVERIFY(QTest::qWaitForWindowExposed(&ed));
    ed.setCursorPosition(0);
    QTest::keyClick(ed.focusProxy(), Qt::Key_End, Qt::ControlModifier | Qt::ShiftModifier);
    ed.setReadOnly(true);
    ed.formatSql();
    QCOMPARE(ed.text(), orig);
}

// ── 골든 비교: 리팩터링 전후 출력이 바이트 단위로 같아야 한다 ──
// 갱신: DBEXPLORERUI_UPDATE_GOLDEN=1 로 실행하면 tests/data/sqlformatter_golden.json 을 다시 쓴다.
static SqlFormatOptions presetOptions(const QJsonObject& o) {
    SqlFormatOptions opt;
    opt.keywordRightAlign = o.value("keywordRightAlign").toBool(opt.keywordRightAlign);
    opt.leadingComma = o.value("leadingComma").toBool(opt.leadingComma);
    opt.keywordCase = o.value("keywordCase").toInt(opt.keywordCase);
    opt.multiLine = o.value("multiLine").toBool(opt.multiLine);
    opt.indent = o.value("indent").toBool(opt.indent);
    opt.width = o.value("width").toInt(opt.width);
    opt.indentSize = o.value("indentSize").toInt(opt.indentSize);
    opt.spaceAroundOperators = o.value("spaceAroundOperators").toBool(opt.spaceAroundOperators);
    opt.newlinePerColumn = o.value("newlinePerColumn").toBool(opt.newlinePerColumn);
    opt.leadingOperator = o.value("leadingOperator").toBool(opt.leadingOperator);
    opt.upperCaseBuiltinFuncs = o.value("upperCaseBuiltinFuncs").toBool(opt.upperCaseBuiltinFuncs);
    opt.alignColumnAliases = o.value("alignColumnAliases").toBool(opt.alignColumnAliases);
    opt.joinStyle = static_cast<SqlJoinStyle>(o.value("joinStyle").toInt(static_cast<int>(opt.joinStyle)));
    opt.orderGroupByMultiLine = o.value("orderGroupByMultiLine").toBool(opt.orderGroupByMultiLine);
    return opt;
}

void tst_DBExplorerSqlFormatter::goldenOutputs() {
    const QString dataDir = QStringLiteral(DBEXPLORERUI_TEST_DATA_DIR);
    QFile fCases(dataDir + QStringLiteral("/sqlformatter_cases.json"));
    QVERIFY2(fCases.open(QIODevice::ReadOnly), qPrintable(fCases.fileName()));
    const QJsonObject cases = QJsonDocument::fromJson(fCases.readAll()).object();
    const QJsonArray sqls = cases.value("sqls").toArray();
    const QJsonObject presets = cases.value("presets").toObject();
    QVERIFY(!sqls.isEmpty());
    QVERIFY(!presets.isEmpty());

    QJsonObject actual;
    for (auto it = presets.begin(); it != presets.end(); ++it) {
        const SqlFormatOptions opt = presetOptions(it.value().toObject());
        for (int i = 0; i < sqls.size(); ++i) {
            const QString key = QStringLiteral("%1/%2").arg(it.key()).arg(i, 3, 10, QLatin1Char('0'));
            actual.insert(key, DBExplorerSqlFormatter::format(sqls.at(i).toString(), opt));
        }
    }

    const QString goldenPath = dataDir + QStringLiteral("/sqlformatter_golden.json");
    if (qEnvironmentVariableIntValue("DBEXPLORERUI_UPDATE_GOLDEN") == 1) {
        QFile fOut(goldenPath);
        QVERIFY(fOut.open(QIODevice::WriteOnly | QIODevice::Truncate));
        fOut.write(QJsonDocument(actual).toJson(QJsonDocument::Indented));
        qInfo("golden updated: %d cases", int(actual.size()));
        return;
    }

    QFile fGolden(goldenPath);
    QVERIFY2(fGolden.open(QIODevice::ReadOnly), "golden file missing (run with DBEXPLORERUI_UPDATE_GOLDEN=1)");
    const QJsonObject golden = QJsonDocument::fromJson(fGolden.readAll()).object();
    QCOMPARE(actual.size(), golden.size());

    int nFail = 0;
    for (auto it = golden.begin(); it != golden.end(); ++it) {
        const QString got = actual.value(it.key()).toString();
        const QString want = it.value().toString();
        if (got != want) {
            if (++nFail <= 5)
                qWarning().noquote() << "MISMATCH" << it.key() << "\n--- want ---\n" << want
                                     << "\n--- got ---\n" << got;
        }
    }
    QVERIFY2(nFail == 0, qPrintable(QStringLiteral("%1 / %2 golden cases differ").arg(nFail).arg(golden.size())));
}

void tst_DBExplorerSqlFormatter::defaultOptionsAndOverride() {
    const SqlFormatOptions saved = DBExplorerSqlFormatter::defaultOptions();
    SqlFormatOptions lower;
    lower.keywordCase = 2;
    DBExplorerSqlFormatter::setDefaultOptions(lower);
    QVERIFY(DBExplorerSqlFormatter::format(QStringLiteral("SELECT A FROM T")).contains(QStringLiteral("select")));

    DBExplorerScintilla ed;
    ed.setSyntaxMode(DBExplorerScintilla::SQL);
    QCOMPARE(ed.sqlFormatOptions().keywordCase, 2);   // 전역 기본값을 따른다
    SqlFormatOptions upper;
    upper.keywordCase = 1;
    ed.setSqlFormatOptions(upper);                    // 개별 지정이 우선
    QCOMPARE(ed.sqlFormatOptions().keywordCase, 1);
    ed.resetSqlFormatOptions();                       // 해제 시 다시 전역값
    QCOMPARE(ed.sqlFormatOptions().keywordCase, 2);

    DBExplorerSqlFormatter::setDefaultOptions(saved);
}

void tst_DBExplorerSqlFormatter::optionsDialogHandler() {
    QVERIFY(!DBExplorerSqlFormatter::hasOptionsDialogHandler());
    int nCalls = 0;
    DBExplorerSqlFormatter::setOptionsDialogHandler([&nCalls](QWidget*) { ++nCalls; });
    QVERIFY(DBExplorerSqlFormatter::hasOptionsDialogHandler());
    DBExplorerSqlFormatter::openOptionsDialog(nullptr);
    QCOMPARE(nCalls, 1);
    DBExplorerSqlFormatter::setOptionsDialogHandler(nullptr);
    QVERIFY(!DBExplorerSqlFormatter::hasOptionsDialogHandler());
    DBExplorerSqlFormatter::openOptionsDialog(nullptr);   // 해제 후에는 호출되지 않음
    QCOMPARE(nCalls, 1);
}

QTEST_MAIN(tst_DBExplorerSqlFormatter)
#include "tst_DBExplorerSqlFormatter.moc"
