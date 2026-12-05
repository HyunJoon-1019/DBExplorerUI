#include <QTest>
#include <QApplication>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QFile>
#include <DBExplorerUI/DBExplorerCodeDiff.h>
#include <DBExplorerUI/DBExplorerScintilla.h>

using namespace DBExplorerUI;

class tst_DBExplorerCodeDiff : public QObject {
    Q_OBJECT

    static QString types(const DBExplorerCodeDiff& diff) {
        QString s;
        for (const auto& dl : diff.diffLines()) {
            switch (dl.type) {
                case DBExplorerCodeDiff::Unchanged: s += '='; break;
                case DBExplorerCodeDiff::Added:     s += '+'; break;
                case DBExplorerCodeDiff::Removed:   s += '-'; break;
                case DBExplorerCodeDiff::Modified:  s += '~'; break;
            }
        }
        return s;
    }

private slots:
    void testIdentical() {
        DBExplorerCodeDiff diff;
        diff.setLeftText("a\nb\nc");
        diff.setRightText("a\nb\nc");
        diff.computeDiff();
        QCOMPARE(types(diff), QString("==="));
        QCOMPARE(diff.differenceCount(), 0);
    }

    void testAddRemoveModify() {
        DBExplorerCodeDiff diff;
        diff.setLeftText("a\nb\nc\nd");
        diff.setRightText("a\nB\nc\nd\ne");
        diff.computeDiff();
        // b → B 는 Modified, e 는 Added
        QCOMPARE(types(diff), QString("=~==+"));
        QCOMPARE(diff.modifiedCount(), 1);
        QCOMPARE(diff.addedCount(), 1);
        QCOMPARE(diff.removedCount(), 0);
        QCOMPARE(diff.differenceCount(), 2);

        const auto& m = diff.diffLines()[1];
        QCOMPARE(m.leftText, QString("b"));
        QCOMPARE(m.rightText, QString("B"));
        QCOMPARE(m.leftLineNo, 2);
        QCOMPARE(m.rightLineNo, 2);
        QCOMPARE(diff.diffLines()[4].leftLineNo, -1);
        QCOMPARE(diff.diffLines()[4].rightLineNo, 5);
    }

    void testSimilarityPairing() {
        DBExplorerCodeDiff diff;
        diff.setLeftText("CREATE TABLE t (\n"
                         "    salary INT,\n"
                         "    created_at TIMESTAMP\n"
                         ");");
        diff.setRightText("CREATE TABLE t (\n"
                          "    department VARCHAR(50),\n"
                          "    salary DECIMAL(10,2),\n"
                          "    created_at TIMESTAMP DEFAULT NOW(),\n"
                          "    updated_at TIMESTAMP\n"
                          ");");
        diff.computeDiff();
        // department/updated_at 은 추가, salary / created_at 은 같은 컬럼끼리 수정
        QCOMPARE(types(diff), QString("=+~~+="));
        QCOMPARE(diff.diffLines()[3].rightText, QString("    created_at TIMESTAMP DEFAULT NOW(),"));
        QCOMPARE(diff.diffLines()[2].leftText, QString("    salary INT,"));
        QCOMPARE(diff.diffLines()[2].rightText, QString("    salary DECIMAL(10,2),"));
    }

    void testRemovedAlignment() {
        DBExplorerCodeDiff diff;
        diff.setLeftText("x\ny\nz");
        diff.setRightText("x\nz");
        diff.computeDiff();
        QCOMPARE(types(diff), QString("=-="));
        // 좌/우 에디터 행 수가 같아야 정렬이 유지된다
        QCOMPARE(diff.leftEditor()->lineCount(), 3);
        QCOMPARE(diff.rightEditor()->lineCount(), 3);
        QCOMPARE(diff.rightEditor()->text(), QString("x\n\nz"));
    }

    void testDuplicateLines() {
        DBExplorerCodeDiff diff;
        diff.setLeftText("END;\nEND;\nBEGIN");
        diff.setRightText("BEGIN\nEND;\nEND;");
        diff.computeDiff();
        int unchanged = 0;
        for (const auto& dl : diff.diffLines())
            if (dl.type == DBExplorerCodeDiff::Unchanged) ++unchanged;
        QCOMPARE(unchanged, 2);   // LCS = "END;","END;"
    }

    void testRecomputeUsesSource() {
        DBExplorerCodeDiff diff;
        diff.setLeftText("a\nb");
        diff.setRightText("a");
        diff.computeDiff();
        diff.computeDiff();   // 정렬된 텍스트가 아니라 원본으로 다시 계산
        QCOMPARE(types(diff), QString("=-"));
    }

    void testMarkersAndLineNumbers() {
        DBExplorerCodeDiff diff;
        diff.setLeftText("a\nb");
        diff.setRightText("a\nX\nb");
        diff.computeDiff();
        QCOMPARE(types(diff), QString("=+="));
        // 좌측 1행(0-based)은 정렬용 빈 줄: 마커는 있고 줄 번호는 없음
        QVERIFY(diff.leftEditor()->SendScintilla(2046 /*SCI_MARKERGET*/, 1) != 0);
        QVERIFY(diff.rightEditor()->SendScintilla(2046 /*SCI_MARKERGET*/, 1) != 0);
        QCOMPARE(diff.leftEditor()->SendScintilla(2046 /*SCI_MARKERGET*/, 0), intptr_t(0));
    }

    void testNavigation() {
        DBExplorerCodeDiff diff;
        diff.setLeftText("1\n2\n3\n4\n5\n6");
        diff.setRightText("1\nX\n3\n4\nY\n6");
        diff.computeDiff();
        QSignalSpy spy(&diff, &DBExplorerCodeDiff::differenceSelected);
        diff.nextDifference();
        diff.nextDifference();
        diff.nextDifference();   // 마지막 이후에는 이동하지 않음
        QCOMPARE(spy.count(), 2);
        QCOMPARE(spy.at(0).at(0).toInt(), 1);
        QCOMPARE(spy.at(1).at(0).toInt(), 4);
        diff.previousDifference();
        QCOMPARE(spy.count(), 3);
        QCOMPARE(spy.at(2).at(0).toInt(), 1);
    }

    void testClearAndExport() {
        DBExplorerCodeDiff diff;
        diff.setLeftText("a\nb");
        diff.setRightText("a\nc");
        diff.computeDiff();
        QTemporaryDir dir;
        const QString path = dir.filePath("out.diff");
        diff.exportDiffToFile(path);
        QFile f(path);
        QVERIFY(f.open(QIODevice::ReadOnly | QIODevice::Text));
        QCOMPARE(QString::fromUtf8(f.readAll()), QString(" a\n-b\n+c\n"));

        diff.clear();
        QVERIFY(diff.diffLines().isEmpty());
        QCOMPARE(diff.leftEditor()->text(), QString());
    }
};

QTEST_MAIN(tst_DBExplorerCodeDiff)
#include "tst_DBExplorerCodeDiff.moc"
