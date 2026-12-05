#pragma once

/**
 * @file DBExplorerERDiagram.h
 * @brief ER Diagram viewer — table relationship visualization with zoom/pan.
 */

#include "DBExplorerUI_Global.h"
#include <QWidget>
#include <QToolBar>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QMap>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerERDiagram : public QWidget {
    Q_OBJECT

public:
    struct Column {
        QString name;
        QString type;
        bool isPrimaryKey = false;
        bool isForeignKey = false;
        bool isNullable = true;
    };

    struct Table {
        QString name;
        QString schema;
        QVector<Column> columns;
        QPointF position;
    };

    struct Relationship {
        QString fromTable;
        QString fromColumn;
        QString toTable;
        QString toColumn;
        QString type;       // "1:N", "1:1", "N:M"
    };

    explicit DBExplorerERDiagram(QWidget* parent = nullptr);
    virtual ~DBExplorerERDiagram() = default;

    void addTable(const Table& table);
    void removeTable(const QString& name);
    void addRelationship(const Relationship& rel);
    void clear();

    void autoLayout();
    void sugiyamaLayout();
    void zoomIn();
    void zoomOut();
    void zoomFit();
    void resetZoom();

    /// Batch mode: defer rebuildScene() until endBatch()
    void beginBatch();
    void endBatch();

    void setShowToolbar(bool show);
    void setShowColumnTypes(bool show);
    void setShowNullable(bool show);
    void setGridVisible(bool show);
    void setShowMinimap(bool show);
    void setCrowsFootNotation(bool enable);

    void exportToImage(const QString& filePath, int width = 1920, int height = 1080);
    void exportToSVG(const QString& filePath);

    QToolBar* toolbar() const { return m_toolbar; }
    QGraphicsView* graphicsView() const { return m_view; }
    QGraphicsView* minimapView() const { return m_minimapView; }

signals:
    void tableClicked(const QString& tableName);
    void tableDoubleClicked(const QString& tableName);
    void relationshipClicked(const QString& from, const QString& to);

protected:
    void resizeEvent(QResizeEvent* event) override;
    virtual void setupUI();
    void rebuildScene();
    void updateRelationships();   // 관계선만 재계산 (테이블 이동 시)
    void updateMinimap();
    QGraphicsItem* createTableItem(const Table& table);

    QGraphicsView* m_view = nullptr;
    QGraphicsScene* m_scene = nullptr;
    QGraphicsView* m_minimapView = nullptr;
    QGraphicsRectItem* m_minimapRectItem = nullptr;
    QToolBar* m_toolbar = nullptr;

    QMap<QString, Table> m_tables;
    QVector<Relationship> m_relationships;
    bool m_showColumnTypes = true;
    bool m_showNullable = false;
    bool m_crowsFoot = true;
    bool m_showMinimap = true;

    // 동적 관계선 업데이트를 위한 매핑
    QMap<QString, QGraphicsItem*> m_tableItems;        // 테이블명 → 그래픽스 아이템
    QList<QGraphicsItem*> m_relItems;                  // 관계선/라벨/마커 아이템들
    bool m_updatingRels = false;                       // 무한 루프 방지 가드
    bool m_updatingMinimap = false;
    bool m_batchMode = false;                          // batch 모드 플래그
};

} // namespace DBExplorerUI
