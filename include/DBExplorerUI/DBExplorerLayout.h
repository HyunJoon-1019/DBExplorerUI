#pragma once

/**
 * @file DBExplorerLayout.h
 * @brief 레이아웃 조합을 간소화하는 유틸리티.
 *        QHBoxLayout/QVBoxLayout/QFormLayout을 래핑하여 MFC 개발자에게
 *        친숙한 인터페이스를 제공합니다.
 *
 * 사용 예시:
 * @code
 *   // 수평 배치
 *   auto* row = DBExplorerLayout::horizontal({label, edit, button});
 *
 *   // 수직 배치 (간격 포함)
 *   auto* col = DBExplorerLayout::vertical({toolbar, editor, statusBar}, 0);
 *
 *   // 폼 레이아웃
 *   auto* form = DBExplorerLayout::form({
 *       {"Name:", nameEdit},
 *       {"Host:", hostEdit},
 *       {"Port:", portSpin}
 *   });
 *
 *   // 스트레치 삽입
 *   auto* row = DBExplorerLayout::horizontal({label, DBExplorerLayout::stretch(), button});
 * @endcode
 */

#include "DBExplorerUI_Global.h"
#include <QWidget>
#include <QString>
#include <QPair>
#include <initializer_list>

class QHBoxLayout;
class QVBoxLayout;
class QFormLayout;

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerLayout {
public:
    /// 수평 배치된 위젯 컨테이너 생성
    static QWidget* horizontal(std::initializer_list<QWidget*> widgets,
                                int spacing = -1, int margin = 0);

    /// 수직 배치된 위젯 컨테이너 생성
    static QWidget* vertical(std::initializer_list<QWidget*> widgets,
                              int spacing = -1, int margin = 0);

    /// 폼(라벨-위젯 쌍) 레이아웃 컨테이너 생성
    static QWidget* form(std::initializer_list<QPair<QString, QWidget*>> rows,
                          int margin = 6);

    /// 스트레치를 나타내는 플레이스홀더 위젯 반환
    /// horizontal() / vertical()에서 사용
    static QWidget* stretch();

    // ─── 기존 레이아웃에 직접 적용하는 헬퍼 ──────────────────────

    /// QWidget에 수평 레이아웃을 설정
    static QHBoxLayout* setHorizontal(QWidget* container, int spacing = -1, int margin = 0);

    /// QWidget에 수직 레이아웃을 설정
    static QVBoxLayout* setVertical(QWidget* container, int spacing = -1, int margin = 0);

    /// QWidget에 폼 레이아웃을 설정
    static QFormLayout* setForm(QWidget* container, int margin = 6);

private:
    DBExplorerLayout() = delete; // static only
};

} // namespace DBExplorerUI
