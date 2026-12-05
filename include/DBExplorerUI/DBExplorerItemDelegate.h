#pragma once

#include "DBExplorerUI_Global.h"
#include <QStyledItemDelegate>
#include <QPainter>

namespace DBExplorerUI {

/**
 * @class DBExplorerItemDelegate
 * @brief DBExplorerGrid의 셀 렌더링을 담당하는 델리게이트
 * 
 * 셀 데이터의 타입(DBExplorerDataType)에 따라 뱃지(Badge)나 아이콘 등을 추가 렌더링합니다.
 * 예를 들어 Document나 Array의 경우 {}, [] 같은 시각적 힌트를 줍니다.
 */
class DBEXPLORERUI_EXPORT DBExplorerItemDelegate : public QStyledItemDelegate {
    Q_OBJECT
public:
    explicit DBExplorerItemDelegate(QObject* parent = nullptr);
    ~DBExplorerItemDelegate() override = default;

    void paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const override;
    
    QWidget* createEditor(QWidget* parent, const QStyleOptionViewItem& option, const QModelIndex& index) const override;
    void setEditorData(QWidget* editor, const QModelIndex& index) const override;
    void setModelData(QWidget* editor, QAbstractItemModel* model, const QModelIndex& index) const override;
    void updateEditorGeometry(QWidget* editor, const QStyleOptionViewItem& option, const QModelIndex& index) const override;
};

} // namespace DBExplorerUI
