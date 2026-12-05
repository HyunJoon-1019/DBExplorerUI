#pragma once

/**
 * @file DBExplorerTreeBrowser.h
 * @brief Tree browser widget with filtering, lazy loading, and context menu.
 *
 * MFC equivalent: CTreeCtrl
 */

#include "DBExplorerUI_Global.h"
#include <QFrame>
#include <QTreeView>
#include "DBExplorerTreeModel.h"
#include <QToolBar>
#include <QLineEdit>
#include <QMenu>
#include <QIcon>
#include <functional>

namespace DBExplorerUI {

using TreeNodeHandle = DBExplorerTreeNode*;

class DBEXPLORERUI_EXPORT DBExplorerTreeBrowser : public QFrame {
    Q_OBJECT

public:
    explicit DBExplorerTreeBrowser(QWidget* parent = nullptr);
    virtual ~DBExplorerTreeBrowser() = default;

    // ─── Node Management ────────────────────────────────────────────
    TreeNodeHandle addRootNode(const QString& text, const QIcon& icon = {});
    TreeNodeHandle addChildNode(TreeNodeHandle parent, const QString& text, const QIcon& icon = {});
    void removeNode(TreeNodeHandle node);
    void clearChildren(TreeNodeHandle node);
    void clear();

    void setNodeData(TreeNodeHandle node, int role, const QVariant& data);
    QVariant nodeData(TreeNodeHandle node, int role) const;
    QString nodeText(TreeNodeHandle node) const;
    void setNodeText(TreeNodeHandle node, const QString& text);
    void setNodeIcon(TreeNodeHandle node, const QIcon& icon);
    void setNodeExpandable(TreeNodeHandle node, bool expandable);
    void setNodeLoaded(TreeNodeHandle node, bool loaded);
    bool isNodeLoaded(TreeNodeHandle node) const;

    int topLevelCount() const;
    TreeNodeHandle topLevelNode(int index) const;

    // ─── Tree Operations ────────────────────────────────────────────
    void expandNode(TreeNodeHandle node);
    void collapseNode(TreeNodeHandle node);
    void expandAll();
    void collapseAll();
    TreeNodeHandle selectedNode() const;
    QList<TreeNodeHandle> selectedNodes() const;

    // ─── Filter ─────────────────────────────────────────────────────
    void setFilterEnabled(bool enabled);
    void setFilterPlaceholder(const QString& text);
    void setFilterText(const QString& text);
    QString filterText() const;

    // ─── Context Menu ───────────────────────────────────────────
    // contextMenuRequested 시그널을 사용하세요.

    // ─── Drag & Drop ────────────────────────────────────────────
    /// 드래그 활성화 (노드를 외부 위젯으로 드래그 가능)
    void setDragEnabled(bool enabled);
    // (커스텀 MIME 데이터가 필요하다면 QTreeView를 상속하거나 모델에서 drag/drop 기능을 구현하세요)

    // ─── Appearance ─────────────────────────────────────────────────
    void setShowToolbar(bool visible);
    void setShowFilter(bool visible);
    void setHeaderVisible(bool visible);
    void setAnimated(bool animated);
    void setMultiSelection(bool enabled);

    // ─── Border ─────────────────────────────────────────────────────
    /// 테두리 표시 여부 (기본: true). 테마 색상 자동 사용.
    void setBorder(bool visible);

    QToolBar* toolbar() const { return m_toolbar; }
    QTreeView* internalTree() const { return m_treeView; }
    DBExplorerTreeModel* model() const { return m_model; }
    
    // Batch Operations
    void beginBatchAdd(TreeNodeHandle parent, int count);
    void endBatchAdd();

    static QIcon iconForType(const QString& type);

signals:
    void nodeClicked(DBExplorerTreeNode* node);
    void nodeDoubleClicked(DBExplorerTreeNode* node);
    void nodeExpanded(DBExplorerTreeNode* node);
    void nodeCollapsed(DBExplorerTreeNode* node);
    
    /// 트리 노드 우클릭 시 메뉴 요청
    void contextMenuRequested(DBExplorerTreeNode* node, const QPoint& globalPos);
    /// 트리 노드 확장 시 지연 로딩 요청
    void lazyLoadRequested(DBExplorerTreeNode* node);
    
    void filterChanged(const QString& text);
    /// 노드가 드래그 시작됨
    void nodeDragStarted(DBExplorerTreeNode* node);

protected:
    virtual void setupUI();
    void applyFilter(const QString& filter);

    QTreeView* m_treeView = nullptr;
    DBExplorerTreeModel* m_model = nullptr;
    QToolBar* m_toolbar = nullptr;
    QLineEdit* m_filterEdit = nullptr;


};

} // namespace DBExplorerUI
