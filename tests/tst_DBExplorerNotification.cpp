#include <QTest>
#include <QApplication>
#include <QWidget>
#include <DBExplorerUI/DBExplorerNotification.h>

using namespace DBExplorerUI;

class tst_DBExplorerNotification : public QObject {
    Q_OBJECT

private slots:
    void testDefaultState() {
        QWidget parent;
        parent.resize(800, 600);
        DBExplorerNotification notif(&parent);
        // Default construction without crash
    }

    void testPosition() {
        QWidget parent;
        parent.resize(800, 600);
        DBExplorerNotification notif(&parent);
        notif.setPosition(Qt::TopRightCorner);
        notif.setPosition(Qt::TopLeftCorner);
        notif.setPosition(Qt::BottomRightCorner);
        notif.setPosition(Qt::BottomLeftCorner);
    }

    void testAnimated() {
        QWidget parent;
        parent.resize(800, 600);
        DBExplorerNotification notif(&parent);
        notif.setAnimated(true);
        notif.setAnimated(false);
    }

    void testMaxVisible() {
        QWidget parent;
        parent.resize(800, 600);
        DBExplorerNotification notif(&parent);
        notif.setMaxVisible(5);
        notif.setMaxVisible(1);
    }
};

QTEST_MAIN(tst_DBExplorerNotification)
#include "tst_DBExplorerNotification.moc"
