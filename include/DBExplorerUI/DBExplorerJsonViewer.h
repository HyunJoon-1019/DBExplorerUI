#pragma once

/**
 * @file DBExplorerJsonViewer.h
 * @brief JSON tree viewer with expand/collapse, search, and value editing.
 */

#include "DBExplorerUI_Global.h"
#include <QWidget>
#include <QTreeWidget>
#include <QToolBar>
#include <QLineEdit>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerJsonViewer : public QWidget {
    Q_OBJECT

public:
    explicit DBExplorerJsonViewer(QWidget* parent = nullptr);
    virtual ~DBExplorerJsonViewer() = default;

    // ─── Data ───────────────────────────────────────────────────────
    void setJson(const QString& jsonString);
    void setJson(const QJsonDocument& doc);
    void setJson(const QJsonObject& obj);
    void setJson(const QJsonArray& arr);
    void clear();

    QString toJson(bool indented = true) const;

    // ─── Navigation ─────────────────────────────────────────────────
    void expandAll();
    void collapseAll();
    void expandToDepth(int depth);

    // ─── Search ─────────────────────────────────────────────────────
    void setFilterEnabled(bool enabled);
    void setFilterText(const QString& text);

    // ─── Appearance ─────────────────────────────────────────────────
    void setShowToolbar(bool show);
    void setShowTypes(bool show);
    void setShowArrayIndices(bool show);
    void setEditable(bool editable);
    void setMaxArrayDisplay(int maxItems);

    QToolBar* toolbar() const { return m_toolbar; }

signals:
    void nodeClicked(const QString& path, const QVariant& value);
    void valueChanged(const QString& path, const QVariant& newValue);

protected:
    virtual void setupUI();
    void buildTree(const QJsonValue& value, QTreeWidgetItem* parent, const QString& key);
    void applyFilter(const QString& text);

    QTreeWidget* m_treeWidget = nullptr;
    QToolBar* m_toolbar = nullptr;
    QLineEdit* m_filterEdit = nullptr;
    QJsonDocument m_document;
    bool m_showTypes = true;
    bool m_showArrayIndices = true;
    bool m_editable = false;
    int m_maxArrayDisplay = 1000;
};

} // namespace DBExplorerUI
