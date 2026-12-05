#pragma once

/**
 * @file DBExplorerSplitter.h
 * @brief Simplified splitter with easy horizontal/vertical layout.
 *
 * MFC equivalent: CSplitterWnd
 */

#include "DBExplorerUI_Global.h"
#include <QSplitter>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerSplitter : public QSplitter {
    Q_OBJECT

public:
    explicit DBExplorerSplitter(Qt::Orientation orientation = Qt::Vertical,
                            QWidget* parent = nullptr);
    virtual ~DBExplorerSplitter() = default;

    void setFirst(QWidget* widget);
    void setSecond(QWidget* widget);
    QWidget* first() const;
    QWidget* second() const;

    void setSizePercent(int firstPercent, int secondPercent);
    void setSizePixels(int firstSize, int secondSize);
    void collapseFirst();
    void collapseSecond();
    void resetSizes();

    void setHandleSize(int width);
    void setCollapsible(bool firstCollapsible, bool secondCollapsible);

    // ─── 상태 저장/복원 ─────────────────────────────────────────────
    /// QSettings를 이용해 현재 크기를 저장합니다. key는 고유 식별자.
    void saveSizes(const QString& key);
    /// 저장된 크기를 복원합니다.
    void restoreSizes(const QString& key);

    // ─── 최소 크기 ──────────────────────────────────────────────────
    void setMinimumSizes(int firstMin, int secondMin);
};

} // namespace DBExplorerUI
