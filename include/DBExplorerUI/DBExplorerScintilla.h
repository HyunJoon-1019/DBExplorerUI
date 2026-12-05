#pragma once

/**
 * @file DBExplorerScintilla.h
 * @brief Scintilla 5.6.9 + Lexilla 5.5.5 기반 코드 에디터 위젯.
 *
 * Scintilla 원본 Qt 포팅 레이어(ScintillaEditBase) 위에 DBExplorer에 필요한
 * 고수준 Qt API를 제공한다. (QScintilla(GPL)는 사용하지 않는다)
 *
 * - 라이선스: Scintilla / Lexilla 모두 HPND (MIT 호환, 상용 무제한)
 * - 공개 헤더에는 Scintilla 헤더를 노출하지 않는다 (Pimpl).
 * - 모든 행 번호는 1-based, 위치(position)는 QString(UTF-16) 인덱스 기준이다.
 */

#include "DBExplorerUI_Global.h"
#include "DBExplorerKeywordSet.h"
#include "DBExplorerSqlFormatter.h"
#include <QWidget>
#include <QString>
#include <QStringList>
#include <QSet>
#include <QList>
#include <cstdint>
#include <memory>

class QMenu;
class QContextMenuEvent;

namespace DBExplorerUI {

/*!
@fn     DBExplorerScintilla 클래스
@brief  Scintilla 5.6.9 에디터 엔진을 Qt Widget으로 감싸는 Wrapper.
        ScintillaEditBase(Qt 포팅 레이어) 위에
        DBExplorer에 필요한 고수준 API를 제공한다.
@date   2026-11-09 생성
*/
class DBEXPLORERUI_EXPORT DBExplorerScintilla : public QWidget {
    Q_OBJECT

public:
    // ── SyntaxMode (기존 DBExplorerEditor 호환) ──────────
    enum SyntaxMode { Plain = 0, SQL = 1, JSON = 2, XML = 3, CPP = 4, Python = 5 };

    // ── 리소스 번호 (Marker / Margin / Indicator) ─────
    enum MarkerId {
        MarkerBreakpoint         = 0,   ///< 활성 브레이크포인트 (빨간 원)
        MarkerBreakpointDisabled = 1,   ///< 비활성 브레이크포인트 (예약)
        MarkerDebugArrow         = 2,   ///< 현재 디버그 라인 (노란 화살표)
        MarkerBookmark           = 3,   ///< 북마크
        MarkerDebugLineBack      = 4    ///< 현재 디버그 라인 배경
        // 21-24 : Change History (Scintilla 예약 SC_MARKNUM_HISTORY_*)
        // 25-31 : 코드 접기 (Scintilla 예약 SC_MARKNUM_FOLDER*)
    };
    enum MarginId {
        MarginLineNumber    = 0,
        MarginSymbol        = 1,
        MarginFold          = 2,
        MarginChangeHistory = 3
    };
    enum IndicatorId {
        // Lexer가 0-7을 사용할 수 있으므로 컨테이너 영역(INDICATOR_CONTAINER=8)부터 사용
        IndicatorWordHighlight = 8,
        IndicatorSearchResult  = 9,
        IndicatorError         = 10
    };

    explicit DBExplorerScintilla(QWidget* parent = nullptr);
    ~DBExplorerScintilla() override;

    // ── 저수준 접근 (고급 사용자용) ──────────────────
    /// @brief Scintilla 메시지 직접 전송 (SCI_xxx 상수 사용, Scintilla.h 참고)
    intptr_t SendScintilla(unsigned int nMsg, uintptr_t wParam = 0, intptr_t lParam = 0) const;
    /// @brief 내부 ScintillaEditBase 위젯 (QAbstractScrollArea)
    QWidget* editorWidget() const;

    // ════════════════════════════════════════════════
    //  기존 DBExplorerEditor API 호환
    // ════════════════════════════════════════════════

    // ── Text / Cursor ───────────────────────────────
    QString text() const;
    void setText(const QString& strText);
    void appendText(const QString& strText);
    void insertText(const QString& strText);
    QString selectedText() const;
    QString selectedTextOrAll() const;
    void clear();
    bool isEmpty() const;
    int cursorLine() const;        ///< 1-based
    int cursorColumn() const;      ///< 0-based (행 시작부터의 문자 수)
    int cursorPosition() const;    ///< text() 기준 QString 인덱스
    void setCursorPosition(int nPosition);
    int lineCount() const;
    void goToLine(int nLine);      ///< 1-based
    bool isModified() const;
    void setSavePoint();           ///< 현재 상태를 저장 시점으로 표시 (isModified()=false)

    // ── Settings ────────────────────────────────────
    void setSyntaxMode(SyntaxMode mode);
    SyntaxMode syntaxMode() const;
    void setCompletionWords(const QStringList& listWords);
    void addCompletionWords(const QStringList& listWords);
    /// @brief 실제 자동완성 목록 (사용자 단어 + SQL 모드에서는 키워드 세트 단어)
    QStringList completionWords() const;
    void showCompletion();         ///< 현재 단어 기준 자동완성 목록 표시 (Ctrl+Space)
    /// @brief 자동완성이 트리거되기 위한 최소 접두사 길이 (기본 2). 0이면 빈 접두사도 허용.
    void setCompletionMinChars(int nChars);
    int completionMinChars() const;

    /// @brief 자동완성 아이콘용 타입 구분자 설정 (entries: "word\x19typeNum")
    void setAutoCompleteTypeSeparator(int sepChar);
    /// @brief SQL 키워드에 자동으로 붙일 타입 태그 번호 (-1이면 비활성)
    void setKeywordTypeTag(int tag);
    /// @brief 자동완성 목록에서 SQL 키워드 병합 억제 (dot-triggered 모드용)
    void setSuppressKeywords(bool suppress);

    // ── SQL 키워드 세트 (구문 강조 + 자동완성) ───────
    /// @brief SQL 모드의 키워드 세트를 교체한다. 미설정 시 내장 rdbms-common 사용.
    void setKeywordSet(const DBExplorerKeywordSet& keywordSet);
    DBExplorerKeywordSet keywordSet() const;
    /// @brief 자동완성에 넣을 키워드 대소문자 (기본 Upper, packages 는 항상 원문)
    void setCompletionCase(DBExplorerKeywordSet::CompletionCase eCase);
    DBExplorerKeywordSet::CompletionCase completionCase() const;
    void setEditorFont(const QString& strFamily, int nPointSize = 10);
    void setLineNumbers(bool bEnable);
    void setReadOnly(bool bReadOnly);
    bool isReadOnly() const;
    void setWordWrap(bool bEnable);
    void setTabSize(int nSpaces);
    void setCurrentLineHighlight(bool bEnable);
    bool isLineNumbersEnabled() const;
    bool isWordWrapEnabled() const;
    bool isCurrentLineHighlightEnabled() const;

    // ── Find / Replace ──────────────────────────────
    void showFindBar();
    void showFindReplaceBar();
    void hideFindBar();
    bool findText(const QString& strText, bool bForward = true, bool bCaseSensitive = false);
    bool replaceText(const QString& strFrom, const QString& strTo, bool bCaseSensitive = false);
    int replaceAllText(const QString& strFrom, const QString& strTo, bool bCaseSensitive = false);
    int matchCount(const QString& strText, bool bCaseSensitive = false) const;
    void highlightAllMatches(const QString& strText, bool bCaseSensitive = false);
    void clearMatchHighlight();

    // ── Undo / Redo ─────────────────────────────────
    void undo();
    void redo();
    bool canUndo() const;
    bool canRedo() const;

    // ── Execution Shortcuts ─────────────────────────
    void setExecuteShortcutsEnabled(bool bEnable);

    // ── Debug (Breakpoint / Debug Line) ─────────────
    void setBreakpoint(int nLine, bool bEnabled = true);
    void removeBreakpoint(int nLine);
    void clearAllBreakpoints();
    QSet<int> breakpoints() const;
    void setCurrentDebugLine(int nLine);
    void clearCurrentDebugLine();
    int currentDebugLine() const;

    // ════════════════════════════════════════════════
    //  Scintilla 5.6.9 신규 기능
    // ════════════════════════════════════════════════

    // ── 코드 접기 (Code Folding) ────────────────────
    void setCodeFolding(bool bEnable);
    bool isCodeFoldingEnabled() const;
    void foldAll();
    void unfoldAll();
    void toggleFoldAtLine(int nLine);

    // ── 북마크 (Bookmark) ───────────────────────────
    void addBookmark(int nLine);
    void removeBookmark(int nLine);
    void toggleBookmark(int nLine);
    void clearAllBookmarks();
    bool hasBookmark(int nLine) const;
    void goToNextBookmark();
    void goToPrevBookmark();
    QList<int> bookmarkLines() const;

    // ── 줌 (Zoom) ──────────────────────────────────
    void zoomIn();
    void zoomOut();
    void zoomReset();
    void setZoomLevel(int nLevel);
    int zoomLevel() const;

    // ── 다중 커서 / 다중 선택 (Multi-Cursor) ────────
    void setMultipleSelection(bool bEnable);
    bool isMultipleSelectionEnabled() const;
    void setAdditionalSelectionTyping(bool bEnable);
    void setMultiPaste(bool bEnable);
    void setColumnSelection(bool bEnable);
    int selectionCount() const;
    /// @brief 현재 선택 단어(또는 커서 위치 단어)의 다음 출현을 추가 선택한다 (Ctrl+Alt+D).
    void addNextOccurrence();

    // ── 괄호 매칭 (Brace Matching) ──────────────────
    void setBraceMatching(bool bEnable);
    bool isBraceMatchingEnabled() const;

    // ── 들여쓰기 (Indentation) ──────────────────────
    void setAutoIndent(bool bEnable);
    bool isAutoIndentEnabled() const;
    void setIndentGuides(bool bEnable);
    bool isIndentGuidesEnabled() const;
    void setUseTabs(bool bUseTabs);
    bool isUsingTabs() const;

    // ── 공백/EOL 표시 (Whitespace/EOL) ──────────────
    void setWhitespaceVisible(bool bVisible);
    bool isWhitespaceVisible() const;
    void setEOLVisible(bool bVisible);
    bool isEOLVisible() const;
    void setEOLMode(int nMode);  ///< SC_EOL_CRLF=0, SC_EOL_CR=1, SC_EOL_LF=2
    int eolMode() const;

    // ── 변경 이력 (Change History, Scintilla 5.x) ───
    /// @note Scintilla 제약상 Undo 이력이 비어 있을 때만 켜진다.
    ///       (setText() 직후 또는 생성 직후 호출 권장)
    void setChangeHistory(bool bEnable);
    bool isChangeHistoryEnabled() const;

    // ── 단어 하이라이트 (Word Highlight) ─────────────
    void highlightWord(const QString& strWord);
    void clearWordHighlight();
    /// @brief 단어 선택 시 동일 단어 자동 강조 (기본 on)
    void setAutoWordHighlight(bool bEnable);
    bool isAutoWordHighlightEnabled() const;

    // ── 편집 명령 (컨텍스트 메뉴 / 단축키) ───────────
    /// @brief 선택 행(또는 현재 행) 주석 토글. SQL "--", CPP/JSON "//", Python "#"
    void toggleComment();
    void duplicateSelection();     ///< 선택 영역(없으면 현재 행) 복제 (Ctrl+D)
    void deleteLines();            ///< 선택된 행 전체 삭제 (Ctrl+Shift+L)
    void moveLinesUp();            ///< 선택 행 위로 이동 (Alt+Up)
    void moveLinesDown();          ///< 선택 행 아래로 이동 (Alt+Down)
    void indentSelection();        ///< 들여쓰기 (Tab)
    void unindentSelection();      ///< 내어쓰기 (Shift+Tab)
    void toUpperCase();            ///< 선택 영역 대문자 (Ctrl+Shift+U)
    void toLowerCase();            ///< 선택 영역 소문자 (Ctrl+U)
    /// @brief SQL 포맷 (Ctrl+Shift+F). 선택 영역만 포맷한다. 선택이 없으면 아무 동작도 하지 않는다.
    ///        Undo 한 번으로 되돌릴 수 있다. 읽기 전용이거나 SQL 모드가 아니면 무시.
    void formatSql();
    /// @brief 이 에디터에서만 쓸 포맷 옵션. 지정하지 않으면 DBExplorerSqlFormatter::defaultOptions() 를 쓴다.
    void setSqlFormatOptions(const SqlFormatOptions& options);
    SqlFormatOptions sqlFormatOptions() const;
    /// @brief 개별 지정을 해제하고 전역 기본 옵션을 따르게 한다.
    void resetSqlFormatOptions();
    void showGoToLineDialog();     ///< 행 이동 대화상자 (Ctrl+G)
    /// @brief 선택 텍스트(없으면 커서 위치 단어)의 모든 출현 위치 강조
    void highlightCurrentWord();

    // ── 컨텍스트 메뉴 ───────────────────────────────
    /// @brief 표준 우클릭 메뉴(편집/찾기/북마크/접기/보기)를 생성한다. 호출자가 소유.
    QMenu* createStandardContextMenu(QWidget* pParent = nullptr);
    /// @brief 우클릭 메뉴 사용 여부 (기본 true). false면 이벤트를 부모로 전달.
    void setContextMenuEnabled(bool bEnable);
    bool isContextMenuEnabled() const;

    // ── High-DPI / 스케일링 ─────────────────────────
    void setPixelAlignedScaling(bool bEnable);

    // ── 유니코드 최적화 ─────────────────────────────
    void setCharacterCategoryOptimization(int nCountCharacters);

    // ── EOL 어노테이션 (인라인 힌트) ─────────────────
    void setEOLAnnotation(int nLine, const QString& strText);
    void clearEOLAnnotation(int nLine);
    void clearAllEOLAnnotations();

    // ── 테마 적용 ───────────────────────────────────
    void applyTheme(bool bIsDark);

signals:
    // ── 기존 호환 ───────────────────────────────────
    void textChanged();
    void cursorPositionChanged(int nLine, int nCol);
    void modificationChanged(bool bModified);
    void executeRequested(const QString& strQuery);
    void executeAllRequested(const QStringList& listQueries);
    void executePlanRequested(const QString& strQuery);
    void breakpointToggled(int nLine, bool bEnabled);

    // ── 신규 ────────────────────────────────────────
    void zoomChanged(int nLevel);
    void bookmarkToggled(int nLine, bool bEnabled);
    void foldStateChanged(int nLine, bool bFolded);
    void savePointReached();      ///< 저장 시점 도달 (수정 없음 상태)
    void savePointLeft();         ///< 저장 시점 이탈 (수정됨 상태)
    /// @brief 우클릭 메뉴 표시 직전. 사용처에서 항목을 추가/삭제할 수 있다.
    void contextMenuAboutToShow(QMenu* pMenu);

protected:
    void contextMenuEvent(QContextMenuEvent* pEvent) override;
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    class Impl;
    std::unique_ptr<Impl> m_pImpl;
};

} // namespace DBExplorerUI
