#pragma once

#include "DBExplorerUI_Global.h"
#include <QString>
#include <QWidget>

namespace DBExplorerUI {

/**
 * @class DBExplorerMessageBox
 * @brief 테마 호환성을 유지하는 메시지 박스 헬퍼.
 * 
 * 내부적으로 DBExplorerDialog를 사용하여 QDialog 기반으로 동작하며,
 * OS 기본 룩앤필이 아닌 DBExplorerTheme의 다크/라이트 테마를 100% 준수합니다.
 */
class DBEXPLORERUI_EXPORT DBExplorerMessageBox {
public:
    enum StandardButton {
        NoButton = 0,
        Ok = 1,
        Save = 2,
        SaveAll = 4,
        Open = 8,
        Yes = 16,
        YesToAll = 32,
        No = 64,
        NoToAll = 128,
        Abort = 256,
        Retry = 512,
        Ignore = 1024,
        Close = 2048,
        Cancel = 4096,
        Discard = 8192,
        Help = 16384,
        Apply = 32768,
        Reset = 65536,
        RestoreDefaults = 131072
    };
    Q_DECLARE_FLAGS(StandardButtons, StandardButton)

    static StandardButton information(QWidget* parent, const QString& title, const QString& text,
                                      StandardButtons buttons = Ok,
                                      StandardButton defaultButton = NoButton);

    static StandardButton question(QWidget* parent, const QString& title, const QString& text,
                                   StandardButtons buttons = StandardButtons(Yes | No),
                                   StandardButton defaultButton = NoButton);

    static StandardButton warning(QWidget* parent, const QString& title, const QString& text,
                                  StandardButtons buttons = Ok,
                                  StandardButton defaultButton = NoButton);

    static StandardButton critical(QWidget* parent, const QString& title, const QString& text,
                                   StandardButtons buttons = Ok,
                                   StandardButton defaultButton = NoButton);

    // ─── HTML 본문 (informativeText) 지원 오버로드 ──────────────────
    static StandardButton information(QWidget* parent, const QString& title, const QString& text,
                                      const QString& informativeText,
                                      StandardButtons buttons = Ok,
                                      StandardButton defaultButton = NoButton);

    static StandardButton warning(QWidget* parent, const QString& title, const QString& text,
                                  const QString& informativeText,
                                  StandardButtons buttons = Ok,
                                  StandardButton defaultButton = NoButton);

    static StandardButton critical(QWidget* parent, const QString& title, const QString& text,
                                   const QString& informativeText,
                                   StandardButtons buttons = Ok,
                                   StandardButton defaultButton = NoButton);
};

Q_DECLARE_OPERATORS_FOR_FLAGS(DBExplorerMessageBox::StandardButtons)

} // namespace DBExplorerUI
