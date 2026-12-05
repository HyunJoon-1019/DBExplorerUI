#pragma once

/**
 * @file DBExplorerShortcutManager.h
 * @brief 중앙 단축키 관리 — 등록/변경/충돌감지/저장/복원.
 *
 * 3가지 스코프:
 *   - Application : 앱 어디서든 동작 (예: Ctrl+N 새 쿼리)
 *   - Window      : 현재 활성 창에서 동작
 *   - Widget      : 특정 위젯과 자식 내에서만 동작 (기본값)
 *
 * 사용 예:
 *   auto& sm = DBExplorerShortcutManager::instance();
 *
 *   // 앱 전역 단축키
 *   sm.registerShortcut("app.newQuery", "Ctrl+N", "New Query",
 *                       mainWindow, callback, ShortcutScope::Application);
 *
 *   // 위젯 내부 단축키 (기본값)
 *   sm.registerShortcut("editor.execute", "F5", "Execute Query",
 *                       editorWidget, callback);  // scope 생략 = Widget
 *
 *   sm.setShortcut("editor.execute", "Ctrl+E");   // 사용자 커스터마이징
 *   sm.save();  // 다음 실행 시 자동 복원
 */

#include "DBExplorerUI_Global.h"
#include <QObject>
#include <QWidget>
#include <QShortcut>
#include <QKeySequence>
#include <QSettings>
#include <QString>
#include <QStringList>
#include <QMap>
#include <functional>

namespace DBExplorerUI {

/// 단축키 적용 범위
enum class ShortcutScope {
    Application,  ///< 앱 전체에서 동작 (어떤 위젯이 포커스여도)
    Window,       ///< 현재 활성 창(QMainWindow) 내에서 동작
    Widget        ///< context 위젯과 그 자식 내에서만 동작 (기본값)
};

class DBEXPLORERUI_EXPORT DBExplorerShortcutManager : public QObject {
    Q_OBJECT

public:
    static DBExplorerShortcutManager& instance();

    // ─── 등록 ────────────────────────────────────────────────────────
    /// 단축키 등록. scope로 적용 범위를 지정합니다.
    /// context 위젯이 소멸되면 자동 해제됩니다.
    void registerShortcut(const QString& id,
                          const QString& defaultKey,
                          const QString& description,
                          QWidget* context,
                          std::function<void()> callback,
                          ShortcutScope scope = ShortcutScope::Widget);

    /// 앱 전역 단축키 등록 편의 메서드
    void registerGlobalShortcut(const QString& id,
                                const QString& defaultKey,
                                const QString& description,
                                QWidget* context,
                                std::function<void()> callback);

    /// 단축키 등록 해제
    void unregisterShortcut(const QString& id);

    /// 등록된 모든 단축키 ID 해제
    void unregisterAll();

    // ─── 조회 ────────────────────────────────────────────────────────
    /// 현재 설정된 키
    QString shortcutKey(const QString& id) const;
    /// 기본 키
    QString defaultKey(const QString& id) const;
    /// 설명
    QString description(const QString& id) const;
    /// 모든 ID 목록
    QStringList allShortcutIds() const;
    /// 카테고리 접두사로 필터링 (예: "editor.", "grid.")
    QStringList shortcutsInCategory(const QString& prefix) const;

    // ─── 커스터마이징 ────────────────────────────────────────────────
    /// 단축키 변경
    void setShortcut(const QString& id, const QString& newKey);
    /// 기본값으로 복원
    void resetToDefault(const QString& id);
    /// 모든 단축키를 기본값으로 복원
    void resetAllToDefault();

    // ─── 충돌 감지 ───────────────────────────────────────────────────
    /// 주어진 키와 충돌하는 단축키 ID 반환. 없으면 빈 문자열.
    QString conflictsWith(const QString& key, const QString& excludeId = {}) const;

    // ─── 저장/로드 ───────────────────────────────────────────────────
    /// QSettings에 저장
    void save();
    /// QSettings에서 복원 (앱 시작 시 자동 호출 권장)
    void load();

signals:
    void shortcutChanged(const QString& id, const QString& oldKey, const QString& newKey);

private:
    DBExplorerShortcutManager() = default;
    ~DBExplorerShortcutManager() override = default;

    struct ShortcutEntry {
        QString defaultKey;
        QString currentKey;
        QString description;
        ShortcutScope scope = ShortcutScope::Widget;
        QWidget* context = nullptr;
        QShortcut* shortcut = nullptr;
        std::function<void()> callback;
    };

    void applyShortcut(ShortcutEntry& entry);

    QMap<QString, ShortcutEntry> m_shortcuts;
};

} // namespace DBExplorerUI
