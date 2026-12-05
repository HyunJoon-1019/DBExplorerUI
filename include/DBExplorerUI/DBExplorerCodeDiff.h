#pragma once

/**
 * @file DBExplorerCodeDiff.h
 * @brief Side-by-side code/schema diff viewer with highlighting.
 *
 * 내부 엔진: 좌/우 DBExplorerScintilla (Scintilla 5.6.9 + Lexilla 5.5.5)
 *  - 구문 강조 (기본 SQL)
 *  - 원본 기준 줄 번호 (정렬용 빈 줄에는 번호 없음)
 *  - 줄 배경 마커(추가/삭제/수정/빈 줄) + 마진 기호(+ - ~)
 *  - 수정된 줄 안의 변경 문자 범위를 인디케이터로 강조
 *  - 세로/가로 스크롤, 줌 동기화
 */

#include "DBExplorerUI_Global.h"
#include "DBExplorerScintilla.h"
#include <QWidget>
#include <QToolBar>
#include <QLabel>
#include <QVector>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerCodeDiff : public QWidget {
    Q_OBJECT

public:
    enum DiffLineType { Unchanged, Added, Removed, Modified };

    /// @brief 정렬된 diff 결과 한 행. 행 번호는 1-based, 해당 쪽에 없으면 -1.
    struct DiffLine {
        DiffLineType type;
        QString leftText;
        QString rightText;
        int leftLineNo;
        int rightLineNo;
    };

    explicit DBExplorerCodeDiff(QWidget* parent = nullptr);
    ~DBExplorerCodeDiff() override;

    void setLeftText(const QString& text, const QString& title = "Original");
    void setRightText(const QString& text, const QString& title = "Modified");
    /// @brief 좌/우 원본 텍스트를 비교하여 결과를 표시합니다. 여러 번 호출해도 원본 기준으로 다시 계산합니다.
    void computeDiff();
    void clear();

    void setLeftTitle(const QString& title);
    void setRightTitle(const QString& title);

    int addedCount() const;
    int removedCount() const;
    int modifiedCount() const;
    /// @brief 변경 블록(연속된 변경 행 묶음) 수
    int differenceCount() const;
    /// @brief 정렬된 diff 결과 (computeDiff 이후 유효)
    const QVector<DiffLine>& diffLines() const { return m_diffLines; }

    /// @brief 다음/이전 변경 블록으로 이동합니다.
    void nextDifference();
    void previousDifference();

    void setShowLineNumbers(bool show);
    void setShowToolbar(bool show);
    void setSynchronizedScroll(bool enabled);
    void setFont(const QFont& font);
    /// @brief 구문 강조 모드 (기본 SQL)
    void setSyntaxMode(DBExplorerScintilla::SyntaxMode mode);
    DBExplorerScintilla::SyntaxMode syntaxMode() const;

    void exportDiffToFile(const QString& filePath = {});

    QToolBar* toolbar() const { return m_toolbar; }
    DBExplorerScintilla* leftEditor() const { return m_leftEditor; }
    DBExplorerScintilla* rightEditor() const { return m_rightEditor; }

signals:
    /// @brief 변경 블록으로 이동했을 때 발생합니다. index는 diffLines() 행 인덱스(0-based).
    void differenceSelected(int index);

protected:
    virtual void setupUI();
    void highlightDifferences();
    void syncScrollBars();

    DBExplorerScintilla* m_leftEditor = nullptr;
    DBExplorerScintilla* m_rightEditor = nullptr;
    QLabel* m_leftTitle = nullptr;
    QLabel* m_rightTitle = nullptr;
    QLabel* m_statsLabel = nullptr;
    QToolBar* m_toolbar = nullptr;

    QVector<DiffLine> m_diffLines;
    int m_currentDiffIndex = -1;
    bool m_syncScroll = true;

private:
    void configureEditor(DBExplorerScintilla* pEditor);
    void applyDiffColors();
    void applyTitleStyle();
    void connectSync(DBExplorerScintilla* pFrom, DBExplorerScintilla* pTo);
    void selectDifference(int nRow);
    QVector<int> differenceStarts() const;

    QString m_strLeftSource;
    QString m_strRightSource;
    bool m_bSyncing = false;
};

} // namespace DBExplorerUI
