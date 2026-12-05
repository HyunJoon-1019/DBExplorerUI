#pragma once

/**
 * @file DBExplorerFilterBuilder.h
 * @brief SQL WHERE 절 시각적 빌더 위젯.
 *
 * 각 조건 행은 Column(QComboBox) + Operator(QComboBox) + Value(QLineEdit) +
 * Remove(QPushButton) 로 구성되며, AND/OR 그룹 선택기와 "Add Condition" 버튼을
 * 제공합니다. toWhereClause() 로 SQL 문자열을 생성할 수 있습니다.
 * 색상/폰트는 DBExplorerTheme 을 따르며 테마 변경 시 자동 갱신됩니다.
 *
 * @code
 *   auto* fb = new DBExplorerUI::DBExplorerFilterBuilder(this);
 *   fb->setColumns({"id", "name", "age", "email"});
 *   fb->addCondition();
 *   connect(fb, &DBExplorerUI::DBExplorerFilterBuilder::filterChanged,
 *           this, &MyWnd::onFilterChanged);
 *   QString sql = fb->toWhereClause();
 * @endcode
 */

#include "DBExplorerUI_Global.h"
#include <QWidget>
#include <QString>
#include <QStringList>
#include <memory>

class QComboBox;
class QLineEdit;
class QPushButton;
class QVBoxLayout;

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerFilterBuilder : public QWidget {
    Q_OBJECT
public:
    /// @brief DBExplorerFilterBuilder 위젯을 생성합니다.
    /// @param parent 부모 위젯
    explicit DBExplorerFilterBuilder(QWidget* parent = nullptr);
    ~DBExplorerFilterBuilder() override;

    /// @brief 컬럼 드롭다운에 표시할 컬럼 목록을 설정합니다.
    /// @param columns 컬럼 이름 목록
    void setColumns(const QStringList& columns);

    /// @brief 현재 설정된 컬럼 목록을 반환합니다.
    QStringList columns() const;

    /// @brief 새 조건 행을 추가합니다.
    void addCondition();

    /// @brief 특정 인덱스의 조건 행을 제거합니다.
    /// @param index 제거할 조건 행 인덱스 (0-based)
    void removeCondition(int index);

    /// @brief 모든 조건 행을 제거합니다.
    void clear();

    /// @brief 현재 조건 행 수를 반환합니다.
    int conditionCount() const;

    /// @brief 현재 조건들을 SQL WHERE 절 문자열로 변환합니다.
    /// @return WHERE 절 문자열 (예: "column1 = 'value1' AND column2 > 100")
    QString toWhereClause() const;

signals:
    /// @brief 필터 조건이 변경되었을 때 발생합니다 (추가/제거/편집).
    void filterChanged();

private:
    void updateTheme();
    void rebuildConditions();

    class Impl;
    std::unique_ptr<Impl> m_impl;
};

} // namespace DBExplorerUI
