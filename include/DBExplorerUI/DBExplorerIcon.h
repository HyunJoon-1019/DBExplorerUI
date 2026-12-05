#pragma once

#include "DBExplorerUI_Global.h"
#include <QIconEngine>
#include <QString>
#include <QColor>
#include <QIcon>
#include <QByteArray>

namespace DBExplorerUI {

/**
 * @class DBExplorerIconEngine
 * @brief 동적으로 테마 색상을 반영하는 SVG 아이콘 엔진.
 */
class DBEXPLORERUI_EXPORT DBExplorerIconEngine : public QIconEngine {
public:
    explicit DBExplorerIconEngine(const QString& svgPath, const QColor& customColor = QColor());
    ~DBExplorerIconEngine() override = default;

    void paint(QPainter* painter, const QRect& rect, QIcon::Mode mode, QIcon::State state) override;
    QIconEngine* clone() const override;
    QPixmap pixmap(const QSize& size, QIcon::Mode mode, QIcon::State state) override;

private:
    QString m_svgPath;
    QColor m_customColor;
    QByteArray m_svgData;
    
    void loadSvg();
};

class DBEXPLORERUI_EXPORT DBExplorerIcon {
public:
    static QIcon create(const QString& svgPath, const QColor& customColor = QColor());
};

} // namespace DBExplorerUI
