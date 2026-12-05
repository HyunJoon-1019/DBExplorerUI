#pragma once

/**
 * @file DBExplorerImageViewer.h
 * @brief Image viewer for BLOB image preview with zoom/pan.
 */

#include "DBExplorerUI_Global.h"
#include <QWidget>
#include <QLabel>
#include <QScrollArea>
#include <QToolBar>
#include <QImage>
#include <QPixmap>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerImageViewer : public QWidget {
    Q_OBJECT

public:
    explicit DBExplorerImageViewer(QWidget* parent = nullptr);
    virtual ~DBExplorerImageViewer() = default;

    void setImage(const QImage& image);
    void setImage(const QPixmap& pixmap);
    void setImageFromData(const QByteArray& data);
    void setImageFromFile(const QString& filePath);
    void clear();

    QImage image() const { return m_image; }
    bool hasImage() const { return !m_image.isNull(); }

    void zoomIn();
    void zoomOut();
    void zoomFit();
    void zoomActualSize();
    void setZoomFactor(double factor);
    double zoomFactor() const { return m_zoomFactor; }

    // ─── Transform ──────────────────────────────────────────────────
    void rotateLeft();          // 반시계 90도
    void rotateRight();         // 시계 90도
    void flipHorizontal();      // 좌우 반전
    void flipVertical();        // 상하 반전

    void setShowToolbar(bool show);
    void setShowInfo(bool show);
    void setBackgroundColor(const QColor& color);

    void saveToFile(const QString& filePath = {});
    void copyToClipboard();

    QString imageInfo() const;

    QToolBar* toolbar() const { return m_toolbar; }

signals:
    void imageLoaded(int width, int height);
    void zoomChanged(double factor);

protected:
    virtual void setupUI();
    void updateDisplay();
    void wheelEvent(QWheelEvent* event) override;

    QScrollArea* m_scrollArea = nullptr;
    QLabel* m_imageLabel = nullptr;
    QLabel* m_infoLabel = nullptr;
    QToolBar* m_toolbar = nullptr;
    QImage m_image;
    double m_zoomFactor = 1.0;
};

} // namespace DBExplorerUI
