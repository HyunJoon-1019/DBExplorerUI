#pragma once

/**
 * @file DBExplorerMenuBar.h
 * @brief 메뉴바 및 메뉴 래퍼. QMenuBar/QMenu를 래핑하여
 *        간결한 API로 메뉴를 구성할 수 있습니다.
 *
 * MFC 대응: CMenu
 */

#include "DBExplorerUI_Global.h"
#include <QObject>
#include <QString>
#include <QIcon>
#include <functional>

class QMenuBar;
class QMenu;
class QAction;

namespace DBExplorerUI {

// ─── DBExplorerMenu (개별 메뉴) ─────────────────────────────────

class DBEXPLORERUI_EXPORT DBExplorerMenu : public QObject {
    Q_OBJECT
public:
    explicit DBExplorerMenu(QMenu* menu, QObject* parent = nullptr);

    /// 메뉴 아이템 추가
    QAction* addItem(const QString& text, const std::function<void()>& handler);
    QAction* addItem(const QString& text, const QString& shortcut, const std::function<void()>& handler);
    QAction* addItem(const QString& text, const QIcon& icon, const QString& shortcut, const std::function<void()>& handler);

    /// 체크 가능한 메뉴 아이템
    QAction* addCheckItem(const QString& text, bool checked, const std::function<void(bool)>& handler);
    QAction* addCheckItem(const QString& text, const QString& shortcut, bool checked, const std::function<void(bool)>& handler);

    /// 구분선
    void addSeparator();

    /// 서브메뉴 추가
    DBExplorerMenu* addSubMenu(const QString& text);
    DBExplorerMenu* addSubMenu(const QString& text, const QIcon& icon);

    /// 내부 QMenu 접근 (고급 사용)
    QMenu* qMenu() const;

private:
    QMenu* m_menu;
};

// ─── DBExplorerMenuBar (메뉴바) ──────────────────────────────────

class DBEXPLORERUI_EXPORT DBExplorerMenuBar : public QObject {
    Q_OBJECT
public:
    explicit DBExplorerMenuBar(QWidget* parent = nullptr);

    /// 메뉴 추가
    DBExplorerMenu* addMenu(const QString& title);
    DBExplorerMenu* addMenu(const QString& title, const QIcon& icon);

    /// 내부 QMenuBar 접근 (고급 사용)
    QMenuBar* qMenuBar() const;

private:
    void applyTheme();
    QMenuBar* m_menuBar;
};

} // namespace DBExplorerUI
