#pragma once

/**
 * @file DBExplorerMainWindow.h
 * @brief 애플리케이션의 메인 윈도우. QMainWindow를 래핑하여 테마 설정, 
 *        메뉴바, 툴바, 도킹 패널, 상태바 등을 쉽게 구성할 수 있습니다.
 *
 * MFC 대응: CMainFrame
 *
 * 사용 예시:
 * @code
 *   auto* mainWindow = new DBExplorerMainWindow("My App");
 *
 *   // 메뉴바
 *   auto* fileMenu = mainWindow->addMenu("&File");
 *   fileMenu->addItem("&New", "Ctrl+N", [](){ });
 *
 *   // 툴바
 *   auto* toolbar = mainWindow->addToolBar("Main");
 *
 *   // 도킹 패널
 *   auto* panel = mainWindow->addDockPanel("Browser", treeWidget, DockArea::Left);
 *
 *   // 중앙 탭
 *   mainWindow->addCenterTab("Editor", editorWidget);
 * @endcode
 */

#include "DBExplorerUI_Global.h"
#include "DBExplorerDockPanel.h"
#include "DBExplorerMenuBar.h"
#include <QMainWindow>
#include <QString>
#include <memory>

namespace DBExplorerUI {

class DBExplorerStatusBar;
class DBExplorerTabWidget;
class DBExplorerToolBar;

class DBEXPLORERUI_EXPORT DBExplorerMainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit DBExplorerMainWindow(const QString& title = "DBExplorerUI Application");
    ~DBExplorerMainWindow() override;

    // ─── 테마 ────────────────────────────────────────────────────
    void setTheme(int themeId);
    void setWindowIcon(const QString& iconPath);

    // ─── 메뉴바 ──────────────────────────────────────────────────
    /// 메뉴를 추가합니다. 최초 호출 시 메뉴바가 자동 생성됩니다.
    DBExplorerMenu* addMenu(const QString& title);
    DBExplorerMenu* addMenu(const QString& title, const QIcon& icon);
    DBExplorerMenuBar* menuBar() const;

    // ─── 툴바 ────────────────────────────────────────────────────
    /// 새 툴바를 추가합니다.
    DBExplorerToolBar* addToolBar(const QString& title);
    /// 기존 DBExplorerToolBar 인스턴스를 추가합니다.
    void addToolBar(DBExplorerToolBar* toolbar);
    /// 툴바 사이에 줄바꿈을 추가합니다.
    void addToolBarBreak();

    // ─── 도킹 패널 ──────────────────────────────────────────────
    /// 도킹 패널을 지정된 위치에 추가합니다.
    DBExplorerDockPanel* addDockPanel(const QString& title, QWidget* content, DockArea area = DockArea::Left);

    // ─── 하위 호환 ─────────────────────────────────────────────
    /// 도킹 패널을 간단히 추가합니다 (하위 호환).
    void addLeftPanel(const QString& title, QWidget* widget);
    void addBottomPanel(const QString& title, QWidget* widget);
    void addRightPanel(const QString& title, QWidget* widget);

    // ─── 중앙 탭 ────────────────────────────────────────────────
    int addCenterTab(const QString& title, QWidget* widget);
    void removeCenterTab(int index);

    // ─── 컴포넌트 접근 ────────────────────────────────────────────
    DBExplorerStatusBar* statusBar() const;
    DBExplorerTabWidget* centerTabs() const;

private:
    void setupUI();

    class Impl;
    std::unique_ptr<Impl> m_impl;
};

} // namespace DBExplorerUI
