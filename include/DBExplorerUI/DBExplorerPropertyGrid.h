#pragma once

/**
 * @file DBExplorerPropertyGrid.h
 * @brief Property editor grid — name/value pairs with category grouping.
 *
 * Usage:
 *   auto* props = new DBExplorerPropertyGrid(this);
 *   props->addCategory("General");
 *   props->addProperty("General", "Name", "users", PropertyType::String);
 *   props->addProperty("General", "Schema", "public", PropertyType::String, true); // read-only
 */

#include "DBExplorerUI_Global.h"
#include <QWidget>
#include <QTreeWidget>
#include <QVariant>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerPropertyGrid : public QWidget {
    Q_OBJECT

public:
    enum PropertyType {
        String = 0,
        Integer,
        Double,
        Boolean,
        Enum,
        Color,
        Font,
        FilePath,
        DateTime,
        Password,
        MultiLine
    };
    Q_ENUM(PropertyType)

    explicit DBExplorerPropertyGrid(QWidget* parent = nullptr);
    virtual ~DBExplorerPropertyGrid() = default;

    // ─── Category Management ────────────────────────────────────────
    void addCategory(const QString& category);
    void removeCategory(const QString& category);
    void setCategoryExpanded(const QString& category, bool expanded);
    void clearAll();

    // ─── Property Management ────────────────────────────────────────
    void addProperty(const QString& category, const QString& name,
                     const QVariant& value, PropertyType type = String,
                     bool readOnly = false);

    void setPropertyValue(const QString& category, const QString& name,
                          const QVariant& value);
    QVariant propertyValue(const QString& category, const QString& name) const;
    void removeProperty(const QString& category, const QString& name);

    /** Set enum options for an Enum property */
    void setPropertyOptions(const QString& category, const QString& name,
                            const QStringList& options);

    void setPropertyTooltip(const QString& category, const QString& name,
                            const QString& tooltip);

    void setPropertyReadOnly(const QString& category, const QString& name, bool readOnly);

    // ─── Appearance ─────────────────────────────────────────────────
    void setShowCategories(bool show);
    void setAlternatingRowColors(bool enabled);
    void setNameColumnWidth(int width);

    // ─── Bulk Operations ────────────────────────────────────────────
    /** Get all properties as key-value map */
    QMap<QString, QVariant> allProperties() const;

    /** Set multiple properties at once using QVariantMap */
    void setProperties(const QMap<QString, QVariant>& properties);

    /** Load properties from JSON Object, automatically inferring types and categories */
    void setPropertiesFromJson(const class QJsonObject& json);

signals:
    void propertyChanged(const QString& category, const QString& name,
                         const QVariant& oldValue, const QVariant& newValue);

protected:
    virtual void setupUI();

    QTreeWidget* m_treeWidget = nullptr;
    QMap<QString, QTreeWidgetItem*> m_categories;
};

} // namespace DBExplorerUI
