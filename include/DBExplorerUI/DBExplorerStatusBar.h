#pragma once

/**
 * @file DBExplorerStatusBar.h
 * @brief Status bar with session info, message, progress, cursor position.
 *
 * MFC equivalent: CStatusBar
 */

#include "DBExplorerUI_Global.h"
#include <QStatusBar>
#include <QLabel>
#include <QProgressBar>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerStatusBar : public QStatusBar {
    Q_OBJECT

public:
    explicit DBExplorerStatusBar(QWidget* parent = nullptr);
    virtual ~DBExplorerStatusBar() = default;

    // ─── Messages ───────────────────────────────────────────────────
    void showMessage(const QString& message, int timeoutMs = 0);
    void clearMessage();

    // ─── Session Info ───────────────────────────────────────────────
    void setSessionInfo(const QString& dbType, const QString& connectionStr);
    void clearSessionInfo();

    // ─── Progress ───────────────────────────────────────────────────
    void showProgress(int percent);
    void showIndeterminate();
    void hideProgress();

    // ─── Custom Sections ────────────────────────────────────────────
    QLabel* addSection(const QString& text);
    void setSectionText(QLabel* section, const QString& text);

    // ─── Position Info ──────────────────────────────────────────────
    void setCursorPosition(int line, int column);
    void setRowCount(int rows, int totalRows = -1);

protected:
    virtual void setupUI();

    QLabel* m_messageLabel = nullptr;
    QLabel* m_sessionLabel = nullptr;
    QLabel* m_cursorLabel = nullptr;
    QLabel* m_rowCountLabel = nullptr;
    QProgressBar* m_progressBar = nullptr;
};

} // namespace DBExplorerUI
