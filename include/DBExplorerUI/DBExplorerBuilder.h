#pragma once

#include "DBExplorerUI_Global.h"
#include "DBExplorerIcon.h"
#include <QMenu>
#include <QToolBar>
#include <QAction>
#include <QKeySequence>
#include <functional>

namespace DBExplorerUI {

/**
 * @class DBExplorerMenuBuilder
 * @brief 체이닝(Fluent) 패턴을 사용하여 QMenu를 선언적으로 생성하는 헬퍼.
 */
class DBExplorerMenuBuilder {
public:
    explicit DBExplorerMenuBuilder(QMenu* menu = nullptr, QWidget* parent = nullptr) {
        m_menu = menu ? menu : new QMenu(parent);
    }

    QAction* addAction(const QString& text, const std::function<void()>& onTriggered) {
        QAction* act = new QAction(text, m_menu);
        QObject::connect(act, &QAction::triggered, m_menu, onTriggered);
        m_menu->addAction(act);
        return act;
    }

    QAction* addAction(const QString& text, const QString& svgIconPath, const std::function<void()>& onTriggered) {
        QAction* act = new QAction(DBExplorerIcon::create(svgIconPath), text, m_menu);
        QObject::connect(act, &QAction::triggered, m_menu, onTriggered);
        m_menu->addAction(act);
        return act;
    }

    QAction* addAction(const QString& text, const QString& svgIconPath, const QKeySequence& shortcut, const std::function<void()>& onTriggered) {
        QAction* act = new QAction(DBExplorerIcon::create(svgIconPath), text, m_menu);
        act->setShortcut(shortcut);
        QObject::connect(act, &QAction::triggered, m_menu, onTriggered);
        m_menu->addAction(act);
        return act;
    }

    DBExplorerMenuBuilder& addSeparator() {
        m_menu->addSeparator();
        return *this;
    }
    
    DBExplorerMenuBuilder& addMenu(QMenu* subMenu) {
        m_menu->addMenu(subMenu);
        return *this;
    }

    QMenu* build() { return m_menu; }

private:
    QMenu* m_menu;
};

/**
 * @class DBExplorerToolBarBuilder
 * @brief 체이닝(Fluent) 패턴을 사용하여 QToolBar를 선언적으로 생성하는 헬퍼.
 */
class DBExplorerToolBarBuilder {
public:
    explicit DBExplorerToolBarBuilder(QToolBar* toolbar = nullptr, QWidget* parent = nullptr) {
        m_toolbar = toolbar ? toolbar : new QToolBar(parent);
    }

    QAction* addAction(const QString& text, const QString& svgIconPath, const std::function<void()>& onTriggered) {
        QAction* act = new QAction(DBExplorerIcon::create(svgIconPath), text, m_toolbar);
        QObject::connect(act, &QAction::triggered, m_toolbar, onTriggered);
        m_toolbar->addAction(act);
        return act;
    }

    QAction* addAction(const QString& text, const QIcon& icon, const std::function<void()>& onTriggered) {
        QAction* act = new QAction(icon, text, m_toolbar);
        QObject::connect(act, &QAction::triggered, m_toolbar, onTriggered);
        m_toolbar->addAction(act);
        return act;
    }
    
    DBExplorerToolBarBuilder& addAction(QAction* action) {
        m_toolbar->addAction(action);
        return *this;
    }

    DBExplorerToolBarBuilder& addSeparator() {
        m_toolbar->addSeparator();
        return *this;
    }
    
    DBExplorerToolBarBuilder& addWidget(QWidget* widget) {
        m_toolbar->addWidget(widget);
        return *this;
    }

    QToolBar* build() { return m_toolbar; }

private:
    QToolBar* m_toolbar;
};

} // namespace DBExplorerUI
