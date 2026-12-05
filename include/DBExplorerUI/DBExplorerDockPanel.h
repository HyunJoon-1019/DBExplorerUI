#pragma once

/**
 * @file DBExplorerDockPanel.h
 * @brief 도킹 가능한 패널 위젯. QDockWidget를 래핑하여 커스텀 타이틀바,
 *        테마 기반 테두리, Float/Close 버튼을 자동으로 제공합니다.
 *
 * MFC 대응: CDockablePane
 *
 * 사용 예시:
 * @code
 *   auto* panel = new DBExplorerDockPanel("Schema Browser", treeBrowser);
 *   panel->setClosable(true);
 *   panel->setFloatable(true);
 * @endcode
 */

#include "DBExplorerUI_Global.h"
#include <QWidget>
#include <QString>
#include <functional>
#include <memory>

class QDockWidget;

namespace DBExplorerUI {

/// 도킹 위치
enum class DockArea {
    Left,
    Right,
    Top,
    Bottom
};

class DBEXPLORERUI_EXPORT DBExplorerDockPanel : public QObject {
    Q_OBJECT
public:
    /**
     * @brief 도킹 패널을 생성합니다.
     * @param title   타이틀바에 표시할 제목
     * @param content 패널 내부에 배치할 위젯
     * @param parent  부모 위젯 (보통 DBExplorerMainWindow)
     */
    explicit DBExplorerDockPanel(const QString& title, QWidget* content, QWidget* parent = nullptr);
    ~DBExplorerDockPanel() override;

    // ─── 속성 설정 ────────────────────────────────────────────────
    void setClosable(bool closable);
    void setFloatable(bool floatable);
    void setMovable(bool movable);

    /// 타이틀 텍스트 변경
    void setTitle(const QString& title);
    QString title() const;

    // ─── 표시/숨김 ────────────────────────────────────────────────
    void show();
    void hide();
    void toggle();
    bool isVisible() const;

    // ─── 내부 접근 (고급 사용) ────────────────────────────────────
    /// 내부 QDockWidget 포인터 (DBExplorerMainWindow::addDockWidget 등에 사용)
    QDockWidget* dockWidget() const;
    /// 콘텐츠 위젯
    QWidget* contentWidget() const;

signals:
    void visibilityChanged(bool visible);
    void dockLocationChanged();

private:
    void setupTitleBar();
    void updateTheme();

    class Impl;
    std::unique_ptr<Impl> m_impl;
};

} // namespace DBExplorerUI
