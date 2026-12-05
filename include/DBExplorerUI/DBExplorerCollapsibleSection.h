#pragma once

/**
 * @file DBExplorerCollapsibleSection.h
 * @brief 확장/축소 가능한 섹션 위젯 (애니메이션 토글, 화살표 아이콘 + 제목).
 *
 * 화살표 아이콘(▶ 축소 / ▼ 확장)과 제목 텍스트, 선택적 헤더 위젯 영역을 제공하며
 * QPropertyAnimation 으로 maximumHeight 를 부드럽게 전환합니다 (300ms).
 * 색상/폰트는 DBExplorerTheme 을 따르며 테마 변경 시 자동 갱신됩니다.
 *
 * @code
 *   auto* section = new DBExplorerUI::DBExplorerCollapsibleSection(tr("Details"), this);
 *   section->setContentWidget(detailWidget);
 *   section->setExpanded(false);
 *   connect(section, &DBExplorerUI::DBExplorerCollapsibleSection::expandedChanged,
 *           this, &MyWnd::onSectionToggled);
 * @endcode
 */

#include "DBExplorerUI_Global.h"
#include <QWidget>
#include <QString>
#include <memory>

class QLabel;
class QPushButton;
class QVBoxLayout;
class QPropertyAnimation;

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerCollapsibleSection : public QWidget {
    Q_OBJECT
    Q_PROPERTY(bool expanded READ isExpanded WRITE setExpanded NOTIFY expandedChanged)
public:
    /// @brief DBExplorerCollapsibleSection 위젯을 생성합니다.
    /// @param parent 부모 위젯
    explicit DBExplorerCollapsibleSection(QWidget* parent = nullptr);

    /// @brief 제목을 지정하여 DBExplorerCollapsibleSection 위젯을 생성합니다.
    /// @param title 섹션 제목
    /// @param parent 부모 위젯
    explicit DBExplorerCollapsibleSection(const QString& title, QWidget* parent = nullptr);

    ~DBExplorerCollapsibleSection() override;

    /// @brief 섹션 제목을 설정합니다.
    /// @param title 제목 텍스트
    void setTitle(const QString& title);

    /// @brief 현재 섹션 제목을 반환합니다.
    QString title() const;

    /// @brief 콘텐츠 위젯을 설정합니다 (소유권은 섹션이 가짐).
    /// @param widget 콘텐츠 위젯
    void setContentWidget(QWidget* widget);

    /// @brief 헤더 영역에 추가 위젯을 설정합니다.
    /// @param widget 헤더 위젯 (제목 우측에 표시)
    void setHeaderWidget(QWidget* widget);

    /// @brief 확장 상태를 설정합니다 (애니메이션 적용).
    /// @param expanded true이면 확장, false이면 축소
    void setExpanded(bool expanded);

    /// @brief 현재 확장 상태를 반환합니다.
    bool isExpanded() const;

    /// @brief 확장/축소를 토글합니다.
    void toggle();

signals:
    /// @brief 확장 상태가 변경되었을 때 발생합니다.
    /// @param expanded 새 확장 상태
    void expandedChanged(bool expanded);

private:
    void init();
    void updateTheme();
    void updateArrow();
    void startAnimation(bool expanding);

    class Impl;
    std::unique_ptr<Impl> m_impl;
};

} // namespace DBExplorerUI
