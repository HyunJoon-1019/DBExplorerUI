#pragma once

/**
 * @file DBExplorerTheme.h
 * @brief Theme manager for DBExplorerUI — supports Light, Dark, and custom themes.
 *
 * Usage:
 *   DBExplorerTheme::instance().setTheme(DBExplorerTheme::Dark);
 *   DBExplorerTheme::instance().applyTo(qApp);   // apply to entire app
 *   DBExplorerTheme::instance().applyTo(widget);  // apply to single widget
 *
 *   // Custom theme
 *   DBExplorerTheme::ThemeColors custom;
 *   custom.background = QColor("#1a1b26");
 *   custom.foreground = QColor("#c0caf5");
 *   DBExplorerTheme::instance().setCustomTheme("TokyoNight", custom);
 */

#include "DBExplorerUI_Global.h"
#include <QObject>
#include <QColor>
#include <QFont>
#include <QString>
#include <QMap>

class QWidget;
class QApplication;

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerTheme : public QObject {
    Q_OBJECT

public:
    enum Theme {
        Light = 0,
        Dark,
        HighContrast,
        Custom
    };
    Q_ENUM(Theme)

    struct ThemeColors {
        // Base
        QColor background;
        QColor foreground;
        QColor surface;          // card/panel backgrounds
        QColor surfaceHover;

        // Accents
        QColor primary;          // buttons, links
        QColor primaryHover;
        QColor secondary;
        QColor accent;

        // Status
        QColor success;
        QColor warning;
        QColor error;
        QColor info;

        // Editor
        QColor editorBackground;
        QColor editorForeground;
        QColor editorLineNumber;
        QColor editorCurrentLine;
        QColor editorSelection;

        // Grid
        QColor gridBackground;
        QColor gridAlternateRow;
        QColor gridHeader;
        QColor gridBorder;
        QColor gridNull;         // NULL value display color
        QColor gridNullBg;       // NULL 셀 배경 (미묘한 패턴 색상)

        // Grid — Change Tracking (변경 추적)
        QColor gridDeletedBg;    // 삭제된 행 배경
        QColor gridDeletedFg;    // 삭제된 행 글자
        QColor gridInsertedBg;   // 추가된 행 배경
        QColor gridInsertedFg;   // 추가된 행 글자
        QColor gridModifiedBg;   // 수정된 셀 배경
        QColor gridModifiedFg;   // 수정된 셀 글자

        // Tree
        QColor treeBranch;
        QColor treeSelected;

        // Toolbar
        QColor toolbarBackground;
        QColor toolbarBorder;

        // Tab
        QColor tabActive;
        QColor tabInactive;
        QColor tabBorder;

        // Scrollbar
        QColor scrollbarTrack;
        QColor scrollbarThumb;
        QColor scrollbarThumbHover;

        // Border & Separator
        QColor border;
        QColor separator;

        // Text variants
        QColor textMuted;
        QColor textDisabled;

        // Syntax Highlighting
        QColor syntaxKeyword;
        QColor syntaxType;
        QColor syntaxString;
        QColor syntaxNumber;
        QColor syntaxComment;
        QColor syntaxFunction;
        QColor syntaxOperator;
        QColor syntaxBuiltin;

        // Destructive actions (Drop/Truncate/Kill 등 위험 동작 강조용)
        // (구조체 끝에 추가 — 기존 필드 순서 유지)
        QColor danger;
    };

    // ─── Singleton ──────────────────────────────────────────────────

    /// @brief 테마 매니저 싱글톤 인스턴스를 반환합니다.
    /// @note GUI 스레드에서만 호출해야 합니다.
    static DBExplorerTheme& instance();

    // ─── Theme Control ──────────────────────────────────────────────

    /// @brief 테마를 변경합니다. themeChanged 시그널을 발생시킵니다.
    /// @param theme Light, Dark, Custom 중 하나
    void setTheme(Theme theme);
    /// @brief 현재 활성 테마를 반환합니다.
    Theme currentTheme() const { return m_currentTheme; }
    /// @brief 현재 다크 테마인지 반환합니다.
    bool isDarkTheme() const { return m_currentTheme == Dark || m_currentTheme == HighContrast; }
    /// @brief 현재 테마 이름을 문자열로 반환합니다 ("Light", "Dark", 또는 커스텀 이름).
    QString currentThemeName() const;

    // ─── Custom Themes ──────────────────────────────────────────────

    /// @brief 커스텀 테마를 등록합니다.
    /// @param name 테마 이름
    /// @param colors 테마 색상 세트
    void setCustomTheme(const QString& name, const ThemeColors& colors);
    /// @brief 등록된 커스텀 테마를 활성화합니다.
    /// @param name 활성화할 커스텀 테마 이름
    void activateCustomTheme(const QString& name);
    /// @brief 등록된 모든 커스텀 테마 이름 목록을 반환합니다.
    QStringList availableCustomThemes() const;

    // ─── Apply ──────────────────────────────────────────────────────

    /// @brief 현재 테마를 QApplication 전체에 적용합니다.
    /// @param app 대상 애플리케이션
    void applyTo(QApplication* app);
    /// @brief 현재 테마를 특정 위젯에만 적용합니다.
    /// @param widget 대상 위젯
    void applyTo(QWidget* widget);

    // ─── Colors Access ──────────────────────────────────────────────

    /// @brief 현재 테마의 색상 세트를 반환합니다.
    const ThemeColors& colors() const { return m_colors; }

    // ─── Font ───────────────────────────────────────────────────────

    /// @brief 기본 UI 폰트를 설정합니다.
    /// @param family 폰트 패밀리
    /// @param size 폰트 크기 (pt)
    void setDefaultFont(const QString& family, int size);
    /// @brief 에디터 전용 폰트를 설정합니다.
    /// @param family 폰트 패밀리 (예: "Consolas", "D2Coding")
    /// @param size 폰트 크기 (pt)
    void setEditorFont(const QString& family, int size);
    /// @brief 현재 기본 UI 폰트를 반환합니다.
    QFont defaultFont() const { return m_defaultFont; }
    /// @brief 현재 에디터 폰트를 반환합니다.
    QFont editorFont() const { return m_editorFont; }

    // ─── Stylesheet Helpers ─────────────────────────────────────────

    /// @brief 현재 테마에 맞는 QSS 스타일시트를 생성합니다.
    QString generateStylesheet() const;
    /// @brief QColor를 CSS rgba() 문자열로 변환합니다.
    QString colorToCss(const QColor& color) const;

    // ─── Platform ───────────────────────────────────────────────────

    /// @brief 윈도우 타이틀바를 다크 모드로 설정합니다 (Windows 10/11, macOS).
    static void applyDarkTitleBar(QWidget* window);
    /// @brief 윈도우 타이틀바를 라이트 모드로 설정합니다 (Windows 10/11).
    static void applyLightTitleBar(QWidget* window);
    /// @brief 윈도우 타이틀바를 지정된 테마에 맞게 설정합니다.
    /// @param window 대상 윈도우
    /// @param theme 적용할 테마
    static void applyTitleBarTheme(QWidget* window, Theme theme);

signals:
    /// @brief 테마가 변경되었을 때 발생합니다.
    /// @param newTheme 새로 적용된 테마
    void themeChanged(Theme newTheme);

private:
    DBExplorerTheme();
    ~DBExplorerTheme() = default;

    void initLightTheme();
    void initDarkTheme();
    void initHighContrastTheme();

    Theme m_currentTheme = Light;
    ThemeColors m_colors;
    QFont m_defaultFont;
    QFont m_editorFont;
    QMap<QString, ThemeColors> m_customThemes;
    QString m_activeCustomName;
};

} // namespace DBExplorerUI
