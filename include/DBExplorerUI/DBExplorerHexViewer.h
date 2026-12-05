#pragma once

/**
 * @file DBExplorerHexViewer.h
 * @brief Hex viewer/editor for BLOB and binary data display.
 */

#include "DBExplorerUI_Global.h"
#include <QWidget>
#include <QScrollBar>
#include <QByteArray>
#include <QToolBar>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerHexViewer : public QWidget {
    Q_OBJECT

public:
    explicit DBExplorerHexViewer(QWidget* parent = nullptr);
    virtual ~DBExplorerHexViewer() = default;

    void setData(const QByteArray& data);
    QByteArray data() const { return m_data; }
    void clear();

    int dataSize() const { return m_data.size(); }
    void setReadOnly(bool readOnly);
    bool isReadOnly() const { return m_readOnly; }

    void setBytesPerLine(int count);
    int bytesPerLine() const { return m_bytesPerLine; }

    void setShowAddress(bool show);
    void setShowAscii(bool show);
    void setShowToolbar(bool show);

    void goToOffset(int offset);
    int selectedOffset() const { return m_selectedOffset; }
    int selectionLength() const { return m_selectionLength; }

    void exportToFile(const QString& filePath = {});
    void copyAsHex();
    void copyAsText();

    QToolBar* toolbar() const { return m_toolbar; }

signals:
    void offsetChanged(int offset);
    void dataModified();

protected:
    void paintEvent(QPaintEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

    virtual void setupUI();
    int offsetAtPosition(const QPoint& pos) const;

    QByteArray m_data;
    QToolBar* m_toolbar = nullptr;
    QScrollBar* m_scrollBar = nullptr;
    int m_bytesPerLine = 16;
    int m_scrollOffset = 0;
    int m_selectedOffset = -1;
    int m_selectionLength = 0;
    bool m_readOnly = true;
    bool m_showAddress = true;
    bool m_showAscii = true;
    int m_editNibble = -1;  // -1: 미편집, 1: 상위 니블 편집 완료(하위 대기)
};

} // namespace DBExplorerUI
