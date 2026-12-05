#pragma once

/**
 * @file DBExplorerNotification.h
 * @brief Toast / notification popup system.
 *
 * Usage:
 *   DBExplorerNotification::success(this, "Query executed successfully", 3000);
 *   DBExplorerNotification::error(this, "Connection failed: timeout");
 */

#include "DBExplorerUI_Global.h"
#include <QWidget>
#include <QLabel>
#include <QPropertyAnimation>
#include <QTimer>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerNotification : public QWidget {
    Q_OBJECT
    Q_PROPERTY(qreal opacity READ windowOpacity WRITE setWindowOpacity)

public:
    enum NotificationType {
        Success = 0,
        Info,
        Warning,
        Error
    };

    explicit DBExplorerNotification(QWidget* parent = nullptr);
    virtual ~DBExplorerNotification();

    // ─── Static convenience methods ─────────────────────────────────
    static void success(QWidget* parent, const QString& message, int durationMs = 3000);
    static void info(QWidget* parent, const QString& message, int durationMs = 3000);
    static void warning(QWidget* parent, const QString& message, int durationMs = 4000);
    static void error(QWidget* parent, const QString& message, int durationMs = 5000);

    // ─── Instance methods ───────────────────────────────────────────
    void show(NotificationType type, const QString& title, const QString& message,
              int durationMs = 3000);
    void dismiss();

    // ─── Settings ───────────────────────────────────────────────────
    void setPosition(Qt::Corner corner);
    void setMaxVisible(int max);
    void setAnimated(bool animated);

signals:
    void clicked();
    void dismissed();

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;

    void setupUI();
    void animateIn();
    void animateOut();
    void positionNotification();

    QLabel* m_iconLabel = nullptr;
    QLabel* m_titleLabel = nullptr;
    QLabel* m_messageLabel = nullptr;
    QPropertyAnimation* m_fadeAnim = nullptr;
    QTimer* m_autoCloseTimer = nullptr;
    NotificationType m_type = Info;
    Qt::Corner m_position = Qt::TopRightCorner;
    bool m_animated = true;
};

} // namespace DBExplorerUI
