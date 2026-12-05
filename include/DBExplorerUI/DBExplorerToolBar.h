#pragma once

/**
 * @file DBExplorerToolBar.h
 * @brief Simplified toolbar with fluent API for buttons, combos, search fields.
 *
 * MFC equivalent: CToolBar
 */

#include "DBExplorerUI_Global.h"
#include <QToolBar>
#include <QToolButton>
#include <QAction>
#include <QComboBox>
#include <QLineEdit>
#include <QLabel>
#include <QMenu>
#include <QIcon>
#include <functional>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerToolBar : public QToolBar {
    Q_OBJECT

public:
    explicit DBExplorerToolBar(QWidget* parent = nullptr);
    explicit DBExplorerToolBar(const QString& title, QWidget* parent = nullptr);
    virtual ~DBExplorerToolBar() = default;

    // ─── Buttons ────────────────────────────────────────────────────
    // 표준 QToolBar::addAction() 메서드를 사용하고, 반환된 QAction* 에 대해 connect() 하세요.
    // 분할 버튼이 필요한 경우 QToolButton을 생성하여 addWidget() 하세요.

    // ─── Widgets ────────────────────────────────────────────────────
    QComboBox* addComboBox(const QStringList& items, int defaultIndex = 0);
    QLineEdit* addSearchField(const QString& placeholder = "Filter...", int maxWidth = 200);
    QLabel* addLabel(const QString& text);

    // ─── Layout ─────────────────────────────────────────────────────
    void addSpacer();
    void addFixedSpacer(int width);

    // ─── Utility ────────────────────────────────────────────────────
    void setButtonEnabled(QAction* action, bool enabled);
    void setButtonText(QAction* action, const QString& text);
};

} // namespace DBExplorerUI
