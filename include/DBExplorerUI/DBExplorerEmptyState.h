#pragma once

/**
 * @file DBExplorerEmptyState.h
 * @brief 빈 화면 안내 위젯 (아이콘 + 제목 + 설명 + 선택적 액션 버튼, 중앙 정렬).
 *
 * 연결 전 메인 화면, 카테고리 미선택 상태, 비어 있는 캔버스 등
 * "아무것도 없는" 영역에 사용자가 다음에 무엇을 해야 하는지 안내합니다.
 * 색상/폰트는 DBExplorerTheme 을 따르며 테마 변경 시 자동 갱신됩니다.
 *
 * @code
 *   auto* empty = new DBExplorerUI::DBExplorerEmptyState(this);
 *   empty->setIconName(":/toolbar/light/ic_connect.svg"); // 또는 "ic_connect"
 *   empty->setTitle(tr("Not connected"));
 *   empty->setMessage(tr("Connect to a database to start."));
 *   empty->setActionText(tr("Connect..."));
 *   connect(empty, &DBExplorerUI::DBExplorerEmptyState::actionTriggered, this, &MyWnd::connectDb);
 * @endcode
 */

#include "DBExplorerUI_Global.h"
#include <QWidget>
#include <QString>
#include <memory>

class QLabel;
class QPushButton;

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerEmptyState : public QWidget {
    Q_OBJECT
public:
    explicit DBExplorerEmptyState(QWidget* parent = nullptr);
    ~DBExplorerEmptyState() override;

    /// @brief 아이콘을 설정합니다 (DBExplorerIcon 으로 테마 색 렌더링).
    /// @param dbeIconName SVG 리소스/파일 경로(예: ":/toolbar/light/ic_connect.svg")
    ///        또는 아이콘 이름(예: "ic_connect" → ":/toolbar/light/ic_connect.svg").
    ///        빈 문자열이면 아이콘을 숨깁니다.
    void setIconName(const QString& dbeIconName);
    /// @brief 제목(굵게)을 설정합니다. 빈 문자열이면 숨깁니다.
    void setTitle(const QString& title);
    /// @brief 설명 문구(muted 색, 줄바꿈 허용)를 설정합니다. 빈 문자열이면 숨깁니다.
    void setMessage(const QString& message);
    /// @brief 액션 버튼 텍스트를 설정합니다. 빈 문자열이면 버튼을 숨깁니다.
    void setActionText(const QString& text);

    QString iconName() const;
    QString title() const;
    QString message() const;
    QString actionText() const;

    QSize minimumSizeHint() const override;

signals:
    /// @brief 액션 버튼이 클릭되었을 때 발생합니다.
    void actionTriggered();

private:
    void updateTheme();
    void updateIcon();

    class Impl;
    std::unique_ptr<Impl> m_impl;
};

} // namespace DBExplorerUI
