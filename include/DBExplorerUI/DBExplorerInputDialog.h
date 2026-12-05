#pragma once

/**
 * @file DBExplorerInputDialog.h
 * @brief 테마 호환 텍스트 입력 다이얼로그.
 *
 * QInputDialog를 대체하며, DBExplorerDialog 기반으로 동작합니다.
 * DBExplorerTheme의 다크/라이트 테마를 100% 준수합니다.
 *
 * @code
 *   bool ok;
 *   QString name = DBExplorerUI::DBExplorerInputDialog::getText(
 *       this, "Rename", "Enter new name:", QLineEdit::Normal, "old name", &ok);
 *   if (ok && !name.isEmpty()) { ... }
 * @endcode
 */

#include "DBExplorerUI_Global.h"
#include <QString>
#include <QWidget>
#include <QLineEdit>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerInputDialog {
public:
    /// 텍스트 입력 다이얼로그 (QInputDialog::getText 호환)
    static QString getText(QWidget* parent,
                           const QString& title,
                           const QString& label,
                           QLineEdit::EchoMode echoMode = QLineEdit::Normal,
                           const QString& text = QString(),
                           bool* ok = nullptr,
                           int dialogWidth = 400,
                           int dialogHeight = 180);
};

} // namespace DBExplorerUI
