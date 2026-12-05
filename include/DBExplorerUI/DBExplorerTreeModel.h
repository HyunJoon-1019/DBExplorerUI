#pragma once

#include "DBExplorerUI_Global.h"
#include <QAbstractItemModel>
#include <QIcon>
#include <QVariant>
#include <QList>
#include <QMap>

namespace DBExplorerUI {

class DBExplorerTreeNode {
public:
    DBExplorerTreeNode(const QString& text, const QIcon& icon, DBExplorerTreeNode* parent = nullptr)
        : m_text(text), m_icon(icon), m_parent(parent) {}

    ~DBExplorerTreeNode() {
        qDeleteAll(m_children);
    }

    void appendChild(DBExplorerTreeNode* child) {
        m_children.append(child);
    }

    void removeChild(int row) {
        delete m_children.takeAt(row);
    }

    DBExplorerTreeNode* child(int row) {
        return m_children.value(row);
    }

    int childCount() const {
        return m_children.count();
    }

    int columnCount() const {
        return 1;
    }

    int row() const {
        if (m_parent)
            return m_parent->m_children.indexOf(const_cast<DBExplorerTreeNode*>(this));
        return 0;
    }

    DBExplorerTreeNode* parentItem() {
        return m_parent;
    }

    QString m_text;
    QIcon m_icon;
    QMap<int, QVariant> m_data;
    bool m_isLoaded = true;
    bool m_isExpandable = false;

private:
    DBExplorerTreeNode* m_parent;
    QList<DBExplorerTreeNode*> m_children;
};

class DBEXPLORERUI_EXPORT DBExplorerTreeModel : public QAbstractItemModel {
    Q_OBJECT

public:
    explicit DBExplorerTreeModel(QObject* parent = nullptr);
    ~DBExplorerTreeModel() override;

    QVariant data(const QModelIndex& index, int role) const override;
    Qt::ItemFlags flags(const QModelIndex& index) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;
    QModelIndex index(int row, int column,
                      const QModelIndex& parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex& index) const override;
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    bool hasChildren(const QModelIndex& parent = QModelIndex()) const override;
    bool canFetchMore(const QModelIndex& parent) const override;
    void fetchMore(const QModelIndex& parent) override;

    DBExplorerTreeNode* rootNode() const { return m_rootNode; }
    DBExplorerTreeNode* nodeFromIndex(const QModelIndex& index) const;
    QModelIndex indexFromNode(DBExplorerTreeNode* node) const;

    // API for modifying nodes
    DBExplorerTreeNode* addRootNode(const QString& text, const QIcon& icon = {});
    DBExplorerTreeNode* addChildNode(DBExplorerTreeNode* parent, const QString& text, const QIcon& icon = {});
    void removeNode(DBExplorerTreeNode* node);
    void clearChildren(DBExplorerTreeNode* node);
    void clear();
    
    // Batch operations
    void beginBatchAdd(DBExplorerTreeNode* parent, int count);
    void endBatchAdd();

signals:
    void lazyLoadRequested(DBExplorerTreeNode* node);

private:
    DBExplorerTreeNode* m_rootNode;
    DBExplorerTreeNode* m_batchParent = nullptr;
};

} // namespace DBExplorerUI
