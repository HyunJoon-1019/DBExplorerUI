#pragma once

/**
 * @file DBExplorerCustomDialog.h
 * @brief 메시지 + 체크박스 목록을 제공하는 범용 커스텀 다이얼로그.
 *
 * DBExplorerDialog를 상속하여 DBExplorerTheme을 100% 준수합니다.
 * QMessageBox의 체크박스 제약 없이, 여러 개의 체크박스를 자유롭게 배치할 수 있습니다.
 *
 * @code
 *   DBExplorerCustomDialog dlg("Load Result", "10 rows loaded\n5 rows failed", this);
 *   dlg.setIcon(DBExplorerCustomDialog::Warning);
 *   int idx1 = dlg.addCheckBox("Open Bad File (data.bad)", true);
 *   int idx2 = dlg.addCheckBox("Open Error File (data.err)", true);
 *   dlg.exec();
 *   if (dlg.isChecked(idx1)) { ... }
 *   if (dlg.isChecked(idx2)) { ... }
 * @endcode
 */

#include "DBExplorerUI_Global.h"
#include <DBExplorerUI/DBExplorerDialog.h>
#include <QLabel>
#include <QCheckBox>
#include <QList>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerCustomDialog : public DBExplorerDialog {
    Q_OBJECT

public:
    enum Icon {
        NoIcon,
        Information,
        Warning,
        Critical,
        Question
    };

    explicit DBExplorerCustomDialog(const QString& title,
                                 const QString& message,
                                 QWidget* parent = nullptr);
    ~DBExplorerCustomDialog() override = default;

    /// 아이콘 타입 설정
    void setIcon(Icon icon);

    /// 체크박스 추가. 반환값은 인덱스 (isChecked에 사용)
    int addCheckBox(const QString& text, bool checked = false);

    /// 체크박스 상태 조회
    bool isChecked(int index) const;

private:
    void buildContent();

    QString m_message;
    Icon m_icon = NoIcon;
    QLabel* m_iconLabel = nullptr;
    QLabel* m_messageLabel = nullptr;
    QWidget* m_contentWidget = nullptr;
    QVBoxLayout* m_checkLayout = nullptr;
    QList<QCheckBox*> m_checkBoxes;
};

} // namespace DBExplorerUI
