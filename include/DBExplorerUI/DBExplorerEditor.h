#pragma once

/**
 * @file DBExplorerEditor.h
 * @brief SQL, JSON 및 일반 텍스트 편집을 위한 강력한 코드 에디터입니다.
 *        구문 강조, 라인 번호, 자동 완성, 찾기/치환 기능을 지원합니다.
 *
 * MFC 대응: CRichEditCtrl 기반 자체 제작 에디터
 *
 * 내부 엔진: Scintilla 5.6.9 + Lexilla 5.5.5 (DBExplorerScintilla, HPND 라이선스)
 */

#include "DBExplorerUI_Global.h"
#include "DBExplorerKeywordSet.h"
#include <QWidget>
#include <QString>
#include <QStringList>
#include <QSet>
#include <memory>

class QMenu;

namespace DBExplorerUI {

class DBExplorerScintilla;

class DBEXPLORERUI_EXPORT DBExplorerEditor : public QWidget {
    Q_OBJECT
public:
    /// @brief 코드 에디터를 생성합니다.
    /// @param parent 부모 위젯
    explicit DBExplorerEditor(QWidget* parent = nullptr);
    ~DBExplorerEditor() override;

    /// @brief 구문 강조 모드 열거형.
    enum SyntaxMode {
        Plain = 0,   ///< 구문 강조 없음
        SQL = 1,     ///< SQL 키워드 강조
        JSON = 2,    ///< JSON 구조 강조
        XML = 3,     ///< XML 태그 강조
        CPP = 4,     ///< C/C++ 강조
        Python = 5   ///< Python 강조
    };

    // ─── Text / Cursor ──────────────────────────────────────────────

    /// @brief 에디터의 전체 텍스트를 반환합니다.
    QString text() const;
    /// @brief 에디터의 전체 텍스트를 설정합니다.
    /// @param text 설정할 텍스트
    void setText(const QString& text);
    /// @brief 현재 커서 위치 뒤에 텍스트를 추가합니다.
    void appendText(const QString& text);
    /// @brief 현재 커서 위치에 텍스트를 삽입합니다.
    void insertText(const QString& text);

    /// @brief 현재 선택된 텍스트를 반환합니다.
    QString selectedText() const;
    /// @brief 선택된 텍스트를 반환합니다. 선택이 없으면 전체 텍스트를 반환합니다.
    QString selectedTextOrAll() const;

    /// @brief 에디터의 내용을 모두 지웁니다.
    void clear();
    /// @brief 에디터가 비어있는지 확인합니다.
    bool isEmpty() const;

    /// @brief 현재 커서의 행 번호를 반환합니다 (1-based).
    int cursorLine() const;
    /// @brief 현재 커서의 열 번호를 반환합니다 (1-based).
    int cursorColumn() const;
    /// @brief 현재 커서의 절대 위치를 반환합니다.
    int cursorPosition() const;
    /// @brief 전체 행 수를 반환합니다.
    int lineCount() const;
    /// @brief 지정된 행으로 커서를 이동합니다.
    /// @param line 이동할 행 번호 (1-based)
    void goToLine(int line);

    // ─── Settings ───────────────────────────────────────────────────

    /// @brief 구문 강조 모드를 설정합니다.
    /// @param mode SQL, JSON, XML, CPP, Python, Plain 중 하나
    void setSyntaxMode(SyntaxMode mode);
    /// @brief 현재 구문 강조 모드를 반환합니다.
    SyntaxMode syntaxMode() const;

    /// @brief 자동완성 단어 목록을 설정합니다 (기존 목록 대체).
    /// @param words 자동완성 후보 단어들
    void setCompletionWords(const QStringList& words);
    /// @brief 자동완성 단어를 추가합니다 (기존 목록 유지).
    /// @param words 추가할 단어들
    void addCompletionWords(const QStringList& words);

    /// @brief SQL 구문 강조/자동완성용 키워드 세트를 교체합니다 (기본: 내장 rdbms-common).
    void setKeywordSet(const DBExplorerKeywordSet& keywordSet);
    /// @brief 현재 SQL 키워드 세트를 반환합니다.
    DBExplorerKeywordSet keywordSet() const;
    /// @brief 자동완성 키워드 대소문자 (기본 Upper, packages 는 원문 유지)
    void setCompletionCase(DBExplorerKeywordSet::CompletionCase completionCase);

    /// @brief 에디터 폰트를 설정합니다.
    /// @param family 폰트 패밀리 (예: "Consolas", "D2Coding")
    /// @param size 폰트 크기 (pt)
    void setEditorFont(const QString& family, int size = 10);
    /// @brief 행 번호 표시 여부를 설정합니다.
    void setLineNumbers(bool show);
    
    /// @brief 읽기 전용 모드를 설정합니다.
    void setReadOnly(bool readOnly);
    /// @brief 읽기 전용 상태를 반환합니다.
    bool isReadOnly() const;

    /// @brief 자동 줄 바꿈 여부를 설정합니다.
    void setWordWrap(bool enabled);
    /// @brief 탭 크기를 공백 수로 설정합니다.
    /// @param spaces 탭 하나를 대체할 공백 수
    void setTabSize(int spaces);
    /// @brief 현재 행 강조 표시 여부를 설정합니다.
    void setCurrentLineHighlight(bool enabled);

    // ─── Find & Replace ─────────────────────────────────────────────

    /// @brief 찾기 바를 표시합니다.
    void showFindBar();
    /// @brief 찾기/바꾸기 바를 표시합니다.
    void showFindReplaceBar();
    /// @brief 텍스트를 검색합니다.
    /// @param text 검색할 텍스트
    /// @param forward true이면 정방향, false이면 역방향 검색
    /// @param caseSensitive 대소문자 구분 여부
    /// @return 찾으면 true
    bool findText(const QString& text, bool forward = true, bool caseSensitive = false);
    /// @brief 텍스트를 바꿉니다 (현재 선택된 항목 하나만).
    void replaceText(const QString& from, const QString& to, bool caseSensitive = false);
    /// @brief 모든 일치 항목을 바꿉니다.
    void replaceAllText(const QString& from, const QString& to, bool caseSensitive = false);
    /// @brief 일치하는 항목 수를 반환합니다.
    int matchCount(const QString& text, bool caseSensitive = false) const;

    // ─── Undo / Redo ────────────────────────────────────────────────

    /// @brief 마지막 편집을 되돌립니다.
    void undo();
    /// @brief 되돌린 편집을 다시 적용합니다.
    void redo();
    /// @brief 되돌리기가 가능한지 반환합니다.
    bool canUndo() const;
    /// @brief 다시 적용이 가능한지 반환합니다.
    bool canRedo() const;

    // ─── Execution & Query Parsing ──────────────────────────────────
    // Note: Use DBExplorerQueryUtils for splitting queries.

    /// @brief 에디터 내에서 실행 단축키(F5, Ctrl+Enter 등) 사용을 활성화합니다.
    void setExecuteShortcutsEnabled(bool enabled);

    // ─── Debug Support ──────────────────────────────────────────────

    /// @brief 브레이크포인트를 설정/해제합니다.
    /// @param line 행 번호 (1-based)
    /// @param enabled true이면 설정, false이면 해제
    void setBreakpoint(int line, bool enabled = true);
    /// @brief 브레이크포인트를 제거합니다.
    /// @param line 행 번호 (1-based)
    void removeBreakpoint(int line);
    /// @brief 모든 브레이크포인트를 제거합니다.
    void clearAllBreakpoints();
    /// @brief 설정된 모든 브레이크포인트 행 번호를 반환합니다.
    QSet<int> breakpoints() const;

    /// @brief 현재 디버그 실행 위치를 표시합니다 (노란 화살표).
    /// @param line 행 번호 (1-based)
    void setCurrentDebugLine(int line);
    /// @brief 디버그 실행 위치 표시를 제거합니다.
    void clearCurrentDebugLine();
    /// @brief 현재 디버그 실행 행 번호를 반환합니다 (-1: 없음).
    int currentDebugLine() const;

    // ─── Bookmarks ──────────────────────────────────────────────────

    /// @brief 지정 행에 북마크를 토글합니다 (1-based).
    void toggleBookmark(int line);
    /// @brief 다음 북마크로 이동합니다.
    void nextBookmark();
    /// @brief 이전 북마크로 이동합니다.
    void prevBookmark();
    /// @brief 모든 북마크를 제거합니다.
    void clearAllBookmarks();
    /// @brief 북마크가 설정된 모든 행 번호를 반환합니다.
    QList<int> bookmarkLines() const;

    // ─── Change History Gutter ───────────────────────────────────────

    /// @brief 변경 이력 거터(수정/저장 행 표시) 활성화 여부를 설정합니다.
    void setChangeHistoryEnabled(bool enabled);

    // ─── Code Folding ────────────────────────────────────────────────

    /// @brief 코드 접기(폴딩 마진 및 기능) 활성화 여부를 설정합니다.
    void setCodeFoldingEnabled(bool enabled);
    /// @brief 코드 접기 활성화 여부를 반환합니다.
    bool isCodeFoldingEnabled() const;
    /// @brief 모든 코드 블록을 접습니다.
    void foldAll();
    /// @brief 모든 코드 블록을 펼칩니다.
    void unfoldAll();
    /// @brief 지정 행(1-based)의 코드 블록을 접거나 펼칩니다.
    void toggleFoldAtLine(int line);

    // ─── Scintilla 엔진 접근 ────────────────────────────────────────

    /// @brief 내부 Scintilla 에디터(DBExplorerScintilla)를 반환합니다.
    ///        코드 접기, 북마크, 줌, 다중 커서, 변경 이력 등 신규 기능은
    ///        이 객체를 통해 사용합니다. (#include <DBExplorerUI/DBExplorerScintilla.h>)
    DBExplorerScintilla* scintilla() const;

    // ─── Deprecated Aliases (하위 호환) ─────────────────────
    // 아래 API는 DBExplorerUI 2.0에서 제거 예정입니다.

    /// @deprecated Use setText() instead.
    [[deprecated("Use setText() instead")]]
    void setPlainText(const QString& text) { setText(text); }

signals:
    // ─── Qt Signals ─────────────────────────────────────────────────

    /// @brief 텍스트가 변경되었을 때 발생합니다.
    void textChanged();
    /// @brief 커서 위치가 변경되었을 때 발생합니다.
    /// @param line 행 번호
    /// @param col 열 번호
    void cursorPositionChanged(int line, int col);
    /// @brief 수정 상태가 변경되었을 때 발생합니다.
    void modificationChanged(bool modified);
    
    /// @brief 실행 단축키가 눌렸을 때 발생합니다 (선택/현재 쿼리).
    void executeRequested(const QString& query);
    /// @brief 전체 실행이 요청되었을 때 발생합니다.
    void executeAllRequested(const QStringList& queries);
    /// @brief 실행 계획 요청이 발생했을 때 발생합니다.
    void executePlanRequested(const QString& query);
    /// @brief 브레이크포인트가 토글되었을 때 발생합니다.
    void breakpointToggled(int line, bool enabled);
    /// @brief 북마크가 토글되었을 때 발생합니다.
    void bookmarkToggled(int line, bool enabled);
    /// @brief 코드 블록 접기/펼치기 상태가 변경되었을 때 발생합니다.
    void foldStateChanged(int line, bool folded);
    /// @brief 우클릭 메뉴 표시 직전에 발생합니다. 도구별 항목(실행 등)을 추가할 수 있습니다.
    void contextMenuAboutToShow(QMenu* menu);

private:
    void setupUI();
    
    class Impl;
    std::unique_ptr<Impl> m_impl;
};

} // namespace DBExplorerUI
