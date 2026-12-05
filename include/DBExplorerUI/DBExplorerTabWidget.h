#pragma once

/**
 * @file DBExplorerTabWidget.h
 * @brief Enhanced tab widget with close buttons, drag reordering, and tab management.
 *
 * MFC equivalent: CTabCtrl
 */

#include "DBExplorerUI_Global.h"
#include <QTabWidget>
#include <QIcon>
#include <functional>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerTabWidget : public QTabWidget {
    Q_OBJECT

public:
    explicit DBExplorerTabWidget(QWidget* parent = nullptr);
    virtual ~DBExplorerTabWidget() = default;

    // ─── Tab Management ─────────────────────────────────────────────
    int addTab(QWidget* widget, const QString& label);
    int addTab(QWidget* widget, const QIcon& icon, const QString& label);
    int insertTab(int index, QWidget* widget, const QString& label);
    void removeTab(int index);
    void closeTab(int index);

    // ─── Tab Properties ─────────────────────────────────────────────
    void setTabClosable(bool closable);
    void setTabDraggable(bool draggable);
    void setTabLabel(int index, const QString& label);
    void setTabIcon(int index, const QIcon& icon);
    void setTabTooltip(int index, const QString& tooltip);

    // ─── Active Tab ─────────────────────────────────────────────────
    QWidget* activeWidget() const;
    int activeIndex() const;
    void setActiveTab(int index);
    int indexOf(QWidget* widget) const;

    // ─── Appearance ─────────────────────────────────────────────────
    /// 탭바 표시/숨김
    void setTabBarVisible(bool visible);

signals:
    void currentChanged(int index);
    void tabCloseRequested(int index);
    void activeTabChanged(int index);

protected:
    void applyCloseButtonStyle();
};

} // namespace DBExplorerUI
