#pragma once

/**
 * @file DBExplorerPanel.h
 * @brief Base panel container with title bar, toolbar, split layout, and status bar.
 *
 * MFC equivalent: CFormView / CDockablePane
 */

#include "DBExplorerUI_Global.h"
#include <QWidget>
#include <QString>
#include <memory>

namespace DBExplorerUI {

class DBExplorerToolBar;

class DBEXPLORERUI_EXPORT DBExplorerPanel : public QWidget {
    Q_OBJECT
public:
    explicit DBExplorerPanel(QWidget* parent = nullptr);
    ~DBExplorerPanel() override;

    // ─── Title ──────────────────────────────────────────────────────
    void setTitle(const QString& title);
    QString title() const;
    void setTitleVisible(bool visible);

    // ─── Toolbar ────────────────────────────────────────────────────
    DBExplorerToolBar* toolbar() const;
    void setToolbarVisible(bool visible);

    // ─── Content ────────────────────────────────────────────────────
    void setCentralWidget(QWidget* widget);
    
    // Qt의 Qt::Orientation (0: Horizontal, 1: Vertical)과 대응되도록 편의를 위해 enum 사용
    enum Orientation {
        Horizontal = 1,
        Vertical = 2
    };
    void setSplitLayout(QWidget* first, QWidget* second,
                        Orientation orientation = Vertical,
                        int firstPercent = 50, int secondPercent = 50);

    // ─── Status Bar ─────────────────────────────────────────────────
    void setStatusText(const QString& text);
    void setStatusVisible(bool visible);
    void showProgress(int percent);
    void showIndeterminate();
    void hideProgress();

private:
    class Impl;
    std::unique_ptr<Impl> m_impl;
};

} // namespace DBExplorerUI
