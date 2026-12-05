#include <QTest>
#include <QTextCodec>   // thirdparty/scintilla_qt6compat/QTextCodec (Core5Compat 대체)

class tst_QTextCodecShim : public QObject {
    Q_OBJECT

private slots:
    void testUtf8RoundTrip() {
        QTextCodec* codec = QTextCodec::codecForName("UTF-8");
        QVERIFY(codec);
        const QString text = QStringLiteral("SELECT '한글' FROM dual -- ✓");
        const QByteArray bytes = codec->fromUnicode(text);
        QCOMPARE(bytes, text.toUtf8());
        QCOMPARE(codec->toUnicode(bytes.constData(), int(bytes.size())), text);
        QCOMPARE(codec->toUnicode(bytes.constData()), text);
        QVERIFY(codec->canEncode(text));
    }

    void testLatin1() {
        QTextCodec* codec = QTextCodec::codecForName("ISO-8859-1");
        QVERIFY(codec);
        const QByteArray bytes("caf\xE9", 4);
        QCOMPARE(codec->toUnicode(bytes), QString::fromLatin1(bytes));
        QVERIFY(codec->canEncode(QStringLiteral("abc")));
        QVERIFY(!codec->canEncode(QStringLiteral("한")));
    }

    void testUnknownFallsBackToLatin1() {
        // Scintilla 는 반환값을 null 검사 없이 사용하므로 nullptr 이면 안 된다
        for (const char* name : {"CP949", "EUC-KR", "no-such-codec", "", static_cast<const char*>(nullptr)}) {
            QTextCodec* codec = QTextCodec::codecForName(name);
            QVERIFY(codec);
            QCOMPARE(codec->toUnicode("abc"), QStringLiteral("abc"));
        }
    }

    void testSameInstance() {
        QCOMPARE(QTextCodec::codecForName("UTF-8"), QTextCodec::codecForName("utf8"));
    }

    void testEmpty() {
        QTextCodec* codec = QTextCodec::codecForName("UTF-8");
        QCOMPARE(codec->toUnicode(nullptr, 0), QString());
        QCOMPARE(codec->fromUnicode(QString()), QByteArray());
    }
};

QTEST_APPLESS_MAIN(tst_QTextCodecShim)
#include "tst_QTextCodecShim.moc"
