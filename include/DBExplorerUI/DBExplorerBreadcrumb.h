#pragma once

/**
 * @file DBExplorerBreadcrumb.h
 * @brief 경로/탐색 표시줄 위젯 (DB > Schema > Table > Column 등 계층 구조 표시).
 *
 * 클릭 가능한 세그먼트와 구분자(▶)를 표시하며, 긴 경로는 말줄임표로
 * 축약하고 툴팁으로 전체 텍스트를 보여줍니다.
 * 색상/폰트는 DBExplorerTheme 을 따르며 테마 변경 시 자동 갱신됩니다.
 *
 * @code
 *   auto* bc = new DBExplorerUI::DBExplorerBreadcrumb(this);
 *   bc->addSegment(tr("mydb"), QVariant("mydb"));
 *   bc->addSegment(tr("public"), QVariant("public"));
 *   bc->addSegment(tr("users"), QVariant("users"));
 *   connect(bc, &DBExplorerUI::DBExplorerBreadcrumb::segmentClicked,
 *           this, &MyWnd::onBreadcrumbClicked);
 * @endcode
 */

#include "DBExplorerUI_Global.h"
#include <QWidget>
#include <QString>
#include <QVariant>
#include <QList>
#include <memory>

class QHBoxLayout;
class QLabel;

namespace DBExplorerUI {

/// @brief 하나의 브레드크럼 세그먼트 정보를 나타냅니다.
struct BreadcrumbSegment {
    QString text;    ///< @brief 세그먼트에 표시할 텍스트.
    QVariant data;   ///< @brief 세그먼트에 연결된 사용자 데이터.
};

class DBEXPLORERUI_EXPORT DBExplorerBreadcrumb : public QWidget {
    Q_OBJECT
public:
    /// @brief DBExplorerBreadcrumb 위젯을 생성합니다.
    /// @param parent 부모 위젯
    explicit DBExplorerBreadcrumb(QWidget* parent = nullptr);
    ~DBExplorerBreadcrumb() override;

    /// @brief 경로 끝에 세그먼트를 추가합니다.
    /// @param text 세그먼트 표시 텍스트
    /// @param data 세그먼트에 연결할 사용자 데이터
    void addSegment(const QString& text, const QVariant& data = QVariant());

    /// @brief 세그먼트 목록을 일괄 설정합니다 (기존 세그먼트를 모두 교체).
    /// @param segments 세그먼트 목록
    void setSegments(const QList<BreadcrumbSegment>& segments);

    /// @brief 모든 세그먼트를 제거합니다.
    void clear();

    /// @brief 현재 세그먼트 수를 반환합니다.
    int segmentCount() const;

signals:
    /// @brief 세그먼트가 클릭되었을 때 발생합니다.
    /// @param index 클릭된 세그먼트 인덱스 (0-based)
    /// @param data 세그먼트에 연결된 사용자 데이터
    void segmentClicked(int index, const QVariant& data);

private:
    void updateTheme();
    void rebuildLayout();

    class Impl;
    std::unique_ptr<Impl> m_impl;
};

} // namespace DBExplorerUI
