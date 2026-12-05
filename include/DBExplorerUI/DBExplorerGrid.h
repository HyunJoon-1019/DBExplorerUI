#pragma once

/**
 * @file DBExplorerGrid.h
 * @brief 고성능 데이터 그리드 위젯.
 *
 * 가상화 모델 기반으로 100만건 이상의 대규모 데이터를 효율적으로 표시합니다.
 * 멀티탭, 정렬, 필터, Excel/CSV/JSON 내보내기, 편집 모드(변경 추적) 등
 * DBMS 도구에 필요한 모든 그리드 기능을 제공합니다.
 *
 * MFC 대응: CListCtrl (Report Mode)
 *
 * @code
 *   auto* grid = new DBExplorerGrid();
 *   grid->loadData({{"1","Alice"},{"2","Bob"}}, {"ID","Name"}, "Users");
 *   grid->setReadOnly(false);
 *   grid->setColumnReadOnly(0, true); // ID 컬럼은 수정 불가
 * @endcode
 */

#include "DBExplorerUI_Global.h"
#include <QWidget>
#include <QTableView>
#include <QStandardItemModel>
#include <QAbstractTableModel>
#include <QString>
#include <QStringList>
#include <QVariant>
#include <QList>
#include <QSet>
#include <QMap>
#include <QPair>
#include <functional>
#include <memory>

class QKeyEvent;

namespace DBExplorerUI {

    /// @brief 셀 데이터 타입 열거형.
    enum DBExplorerDataType {
        TypeString = 0,     ///< 문자열
        TypeInteger,        ///< 정수
        TypeDouble,         ///< 실수
        TypeBoolean,        ///< 논리값
        TypeNull,           ///< NULL
        // MongoDB-specific types — 1000+ to avoid collision with JDBC SQL type codes
        TypeDocument = 1001, ///< JSON object (MongoDB)
        TypeArray    = 1002, ///< JSON array (MongoDB)
        TypeObjectId = 1003, ///< MongoDB ObjectId
        TypeDateTime = 1004, ///< Date
        TypeBinary   = 1005  ///< Binary data
    };

/// @brief 그리드 셀 데이터 구조체 (값, 원본값, 타입, 수정 여부).
struct DBEXPLORERUI_EXPORT DBExplorerCellData {
    QVariant value;          ///< 현재 값
    QVariant originalValue;  ///< 원본 값 (변경 추적용)
    int dataType;            ///< DBExplorerDataType
    bool isModified;         ///< 수정 여부 플래그

    DBExplorerCellData() : dataType(0), isModified(false) {}
    DBExplorerCellData(const QVariant& v) : value(v), originalValue(v), dataType(0), isModified(false) {}
};

/**
 * @brief 고성능 데이터 그리드 위젯.
 *
 * 가상화 모델을 사용하여 100만건 이상의 데이터를 효율적으로 표시합니다.
 * 멀티탭 지원, 정렬/필터, 내보내기(CSV/TSV/JSON/Excel), DBMS 편집 모드를 제공합니다.
 *
 * @note 행 인덱스 규약: 모든 공개 API 의 row 인자/반환값과 시그널(cellClicked, cellDoubleClicked,
 *       cellEdited, rowInserted, rowRemoved)의 row 는 "뷰 행"(정렬/필터가 적용된 화면상의 행)입니다.
 *       selectedRows() 로 얻은 행을 cellValue(), markRowDeleted(), originalCellValue() 등에
 *       그대로 넘기면 됩니다. 변경 추적 조회(deletedRows/insertedRows/modifiedCells)도 뷰 행을
 *       반환하며, 미적용 변경이 있는 행은 필터와 무관하게 항상 표시되므로 누락되지 않습니다.
 *       뷰 행은 정렬/필터 변경 시 바뀌므로 행 번호를 장기간 보관하지 마세요.
 */
class DBEXPLORERUI_EXPORT DBExplorerGrid : public QWidget {
    Q_OBJECT
public:
    /// @brief 그리드를 생성합니다.
    /// @param parent 부모 위젯
    explicit DBExplorerGrid(QWidget* parent = nullptr);
    ~DBExplorerGrid() override;

    // ─── Data Loading (QStandardItemModel 기반) ──────────────────────

    /// @brief QStandardItemModel로부터 데이터를 로드합니다.
    /// @param model 데이터 소스 모델
    /// @param title 탭 제목 (비어있으면 "Result N" 자동 생성)
    void loadFromModel(QStandardItemModel* model, const QString& title = QString());
    
    // ─── Data Loading (가상화 모델 기반 - 100만건 초고속 로딩) ───────

    /// @brief 문자열 데이터를 가상화 모델로 로드합니다 (새 탭 추가).
    /// @param data 행×열 문자열 데이터
    /// @param headers 컬럼 헤더
    /// @param title 탭 제목
    void loadData(const QList<QStringList>& data, const QStringList& headers, const QString& title = QString());

    /// @brief 현재 활성 탭에 행을 증분 추가합니다 (스트리밍 로드).
    /// @param rows 추가할 행 데이터
    void appendData(const QList<QStringList>& rows);
    
    /// @brief DBExplorerCellData 기반으로 데이터를 로드합니다 (변경 추적 지원).
    /// @param data 셀 데이터
    /// @param headers 컬럼 헤더
    /// @param title 탭 제목
    void loadCellData(const QList<QList<DBExplorerCellData>>& data, const QStringList& headers, const QString& title = QString());

    /// @brief DBExplorerCellData 행을 증분 추가합니다.
    /// @param rows 추가할 셀 데이터
    void appendCellData(const QList<QList<DBExplorerCellData>>& rows);

    /// @brief 행 수를 설정합니다 (QStandardItemModel 전용).
    void setRowCount(int rows);
    /// @brief 열 수를 설정합니다 (QStandardItemModel 전용).
    void setColumnCount(int cols);
    /// @brief 모든 탭과 데이터를 초기화합니다.
    void clear();

    /// @brief 특정 인덱스의 탭을 제거합니다.
    void removeTab(int index);
    /// @brief 탭 수를 반환합니다.
    int tabCount() const;
    /// @brief 모든 탭을 닫습니다.
    void closeAllTabs();

    /// @brief 컬럼 헤더를 설정합니다.
    void setColumnHeaders(const QStringList& headers);
    /// @brief 컬럼 헤더 목록을 반환합니다.
    QStringList headers() const;
    /// @brief 특정 컬럼의 너비를 설정합니다 (px).
    void setColumnWidth(int col, int width);
    /// @brief 모든 컬럼을 내용에 맞게 자동 조정합니다 (최대 300px).
    void autoResizeColumns();
    /// @brief 컬럼을 숨깁니다.
    void hideColumn(int col);
    /// @brief 숨긴 컬럼을 표시합니다.
    void showColumn(int col);

    /// @brief 현재 활성 탭의 행 수를 반환합니다.
    int rowCount() const;
    /// @brief 현재 활성 탭의 열 수를 반환합니다.
    int columnCount() const;
    /// @brief 현재 선택된 행 인덱스를 반환합니다 (-1: 없음).
    int selectedRow() const;
    /// @brief 선택된 모든 행 인덱스를 반환합니다.
    QList<int> selectedRows() const;
    
    /// @brief 셀 값을 읽습니다.
    /// @param row 행 인덱스
    /// @param col 열 인덱스
    /// @return 셀 문자열 값
    QString cellValue(int row, int col) const;

    /// @brief 셀 값을 설정합니다. cellEdited 시그널을 발생시킵니다.
    void setCellValue(int row, int col, const QString& value);

    /// @brief 셀이 NULL인지 확인합니다.
    bool isCellNull(int row, int col) const;

    /// @brief 셀 표시 포맷터를 설정합니다.
    /// @param formatter (row, col, rawValue) → 표시 문자열
    void setCellFormatter(std::function<QString(int, int, const QString&)> formatter);

    /// @brief 모든 셀을 선택합니다.
    void selectAll();
    /// @brief 선택을 해제합니다.
    void clearSelection();
    /// @brief 특정 행을 선택합니다.
    void selectRow(int row);

    // ─── Export ─────────────────────────────────────────────────────

    /// @brief Export 시 사용할 인코딩을 설정합니다 (기본: "UTF-8"). "EUC-KR", "Shift_JIS" 등 가능.
    void setExportEncoding(const QString& encoding);
    /// @brief Export 시 UTF-8 BOM 포함 여부를 설정합니다 (기본: true, Excel 호환).
    void setExportBOM(bool bom);
    /// @brief Export 시 헤더 행 포함 여부를 설정합니다 (기본: true).
    void setExportIncludeHeader(bool include);

    /// @brief CSV 파일로 내보냅니다. 경로가 비어있으면 파일 대화상자를 표시합니다.
    void exportToCSV(const QString& filePath = QString());
    /// @brief TSV 파일로 내보냅니다.
    void exportToTSV(const QString& filePath = QString());
    /// @brief JSON 파일로 내보냅니다.
    void exportToJSON(const QString& filePath = QString());
    /// @brief Excel(.xlsx) 파일로 내보냅니다.
    void exportToExcel(const QString& filePath = QString());
    /// @brief Markdown Table(.md) 파일로 내보냅니다. 경로가 비어있으면 파일 대화상자를 표시합니다.
    void exportToMarkdown(const QString& filePath = QString());
    /// @brief Excel(.xlsx) 파일에서 가져옵니다.
    void importFromExcel(const QString& filePath = QString());
    /// @brief 선택된 셀을 클립보드에 복사합니다 (탭 구분).
    void copySelectionToClipboard();
    /// @brief 전체 데이터를 CSV 형식으로 클립보드에 복사합니다.
    void copyAllAsCSV();
    /// @brief 선택된 셀을 Markdown Table 형식(| col1 | col2 |)으로 클립보드에 복사합니다.
    void copySelectionAsMarkdown();
    /// @brief 선택된 셀을 HTML Table 형식(<table>...</table>)으로 클립보드에 복사합니다.
    void copySelectionAsHtml();
    /// @brief 선택된 행을 INSERT INTO 구문으로 클립보드에 복사합니다.
    void copySelectionAsInsertStatements(const QString& tableName = QString());
    /// @brief 선택된 행을 JSON Lines (.jsonl) 형식으로 클립보드에 복사합니다.
    void copySelectionAsJsonLines();
    /// @brief 선택된 셀들의 실시간 요약 통계(Count, Sum, Avg, Min, Max, Distinct)를 상태바에 갱신합니다.
    void updateSelectionAggregate();

    // ─── Read-Only / Edit Mode ─────────────────────────────────────

    /// @brief 그리드 전체의 읽기 전용 상태를 설정합니다 (기본: true).
    void setReadOnly(bool readOnly);
    /// @brief 읽기 전용 컬럼의 빨간색 텍스트 표시 여부를 설정합니다.
    void setReadOnlyTextColorEnabled(bool enabled);
    /// @brief 특정 컬럼의 읽기/쓰기 상태를 설정합니다.
    /// @param col 컬럼 인덱스
    /// @param readOnly true이면 읽기 전용, false이면 편집 가능
    void setColumnReadOnly(int col, bool readOnly);
    /// @brief 컬럼 헤더 클릭 정렬 사용 여부를 설정합니다 (기본: true).
    void setSortingEnabled(bool enabled);
    /// @brief 컬럼 헤더 클릭 정렬 사용 여부를 반환합니다.
    bool isSortingEnabled() const;

    // ─── Column Filter (Excel-Style 필터) ───────────────────────────

    /// @brief 특정 컬럼의 필터 대화상자를 표시합니다.
    void showColumnFilterDialog(int col);
    /// @brief 현재 선택된 행(Record)을 세로 Key-Value 형태의 Card / Transpose View 다이얼로그로 엽니다.
    void showRecordCardDialog(int row = -1);
    /// @brief 컬럼 표시/숨김 선택 대화상자(Column Chooser)를 엽니다.
    void showColumnChooserDialog();
    /// @brief 특정 컬럼을 좌측 맨 앞으로 고정 이동(Pin to Left)합니다.
    void pinColumnToLeft(int col);
    /// @brief 컬럼 표시 순서를 기본 순서로 복원합니다.
    void resetColumnOrder();

    /// @brief 특정 컬럼의 필터를 해제합니다.
    void clearColumnFilter(int col);
    /// @brief 모든 컬럼 필터를 해제합니다.
    void clearAllColumnFilters();
    /// @brief 특정 컬럼에 필터가 적용되어 있는지 여부를 반환합니다.
    bool isColumnFiltered(int col) const;
    /// @brief 하나 이상의 컬럼 필터가 적용되어 있는지 여부를 반환합니다.
    bool hasAnyColumnFilter() const;

    // ─── Find in Grid (Ctrl+F 셀 검색) ──────────────────────────────

    /// @brief 그리드 하단에 Find Bar를 표시합니다.
    void showFindBar();
    /// @brief Find Bar를 숨깁니다.
    void hideFindBar();
    /// @brief 현재 검색어로 다음 매칭 셀로 이동합니다.
    void findNext();
    /// @brief 현재 검색어로 이전 매칭 셀로 이동합니다.
    void findPrev();

    // ─── Column Statistics ──────────────────────────────────────────

    /// @brief 특정 컬럼의 통계(NULL 비율, 고유값 수, Min/Max/Avg 등)를 팝업으로 표시합니다.
    void showColumnStatistics(int col);

    /// @brief 교차 행 색상을 설정합니다.
    void setAlternatingRowColors(bool enabled);
    /// @brief 상단 툴바(필터 포함)의 표시 여부를 설정합니다.
    void setShowToolbar(bool visible);
    /// @brief 하단 상태바의 표시 여부를 설정합니다.
    void setShowStatusBar(bool visible);
    /// @brief 우클릭 컨텍스트 메뉴 활성화 여부를 설정합니다.
    void setContextMenuEnabled(bool enabled);
    /// @brief 행 번호 표시 여부를 설정합니다.
    void setShowRowNumbers(bool visible);
    /// @brief 탭 바 표시 여부를 설정합니다.
    void setShowTabBar(bool visible);

    /// @brief 특정 컬럼에 콤보박스(드롭다운) 아이템 설정.
    /// 해당 컬럼의 셀 편집 시 텍스트 입력 대신 드롭다운 선택 UI 표시.
    /// @param col 컬럼 인덱스
    /// @param items 드롭다운 항목 목록
    void setColumnComboBoxItems(int col, const QStringList& items);

    // ─── Appearance ─────────────────────────────────────────

    /// @brief 테두리 표시 여부를 설정합니다 (테마 색상 자동 사용).
    void setBorder(bool visible);

    /// @brief 행 단위 선택 여부를 설정합니다 (모든 탭 + 이후 생성되는 탭에 적용).
    /// @param rows true = QAbstractItemView::SelectRows (모니터/목록형 화면 권장),
    ///             false = SelectItems (셀 단위, 기본값)
    void setRowSelection(bool rows);

    /// @brief 마지막 컬럼을 남은 폭만큼 늘릴지 설정합니다 (모든 탭 + 이후 탭에 적용).
    /// 기본값 false: 컬럼은 내용 폭(최대치 제한)으로 맞춰지고 남는 공간은 비워 둡니다.
    void setStretchLastColumn(bool stretch);

    /// @brief 현재 탭의 모든 컬럼을 내용(헤더 포함) 폭에 맞춥니다.
    /// @param maxWidth 컬럼 최대 폭 (px). 0 이하이면 제한 없음.
    void autoFitColumns(int maxWidth = 360);

    /// @brief 활성 탭에 행이 0개일 때 뷰포트 중앙에 표시할 안내 문구를 설정합니다.
    /// 빈 문자열이면 표시하지 않습니다. 테마(textMuted) 색을 따릅니다.
    void setEmptyText(const QString& text);

    // ─── Row Editing ────────────────────────────────────────────────

    /// @brief 마지막에 빈 행을 추가합니다 (QStandardItemModel 전용).
    /// @return 추가된 행 인덱스 (-1: 실패)
    int addRow();
    /// @brief 지정 위치에 빈 행을 삽입합니다 (QStandardItemModel 전용).
    int insertRow(int position);
    /// @brief 행을 제거합니다.
    void removeRow(int row);
    /// @brief 선택된 모든 행을 제거합니다.
    void removeSelectedRows();
    /// @brief 수정된 행 인덱스 목록을 반환합니다.
    QList<int> modifiedRows() const;
    /// @brief 수정 추적을 초기화합니다.
    void clearModified();

    // ─── Change Tracking (Edit Mode) ────────────────────

    /// @brief 행을 삭제 예정으로 표시합니다 (취소선 + 배경색). row: 뷰 행.
    void markRowDeleted(int row);
    /// @brief 삭제 예정 표시를 해제합니다. row: 뷰 행.
    void unmarkRowDeleted(int row);
    /// @brief 빈 행을 추가하고 삽입 상태로 표시합니다.
    /// @return 추가된 행의 뷰 행 인덱스
    int addRowAsInserted();
    /// @brief 삭제 예정 행 집합을 반환합니다 (뷰 행).
    QSet<int> deletedRows() const;
    /// @brief 삽입된 행 집합을 반환합니다 (뷰 행).
    QSet<int> insertedRows() const;
    /// @brief 수정된 셀 정보를 반환합니다. 뷰 행 → { col → (oldValue, newValue) }
    QMap<int, QMap<int, QPair<QString,QString>>> modifiedCells() const;
    /// @brief 변경 추적을 리셋합니다 (현재 값을 원본으로 확정).
    void resetChangeTracking();
    /// @brief 모든 변경을 원본 값으로 되돌립니다.
    void revertAllChanges();
    /// @brief 원본 셀 값을 반환합니다. row: 뷰 행.
    QString originalCellValue(int row, int col) const;
    /// @brief 변경 사항이 있는지 확인합니다.
    bool hasChanges() const;
    /// @brief 삭제 예정 행 수를 반환합니다.
    int deletedRowCount() const;
    /// @brief 삽입된 행 수를 반환합니다.
    int insertedRowCount() const;
    /// @brief 수정된 행 수를 반환합니다.
    int modifiedRowCount() const;

    // ─── Streaming Load ─────────────────────────────────────

    /// @brief 페이지 크기를 설정합니다 (최소 100).
    void setPageSize(int rows);
    /// @brief 현재 페이지 크기를 반환합니다.
    int pageSize() const;
    /// @brief 전체 행 수를 설정합니다 (상태바에 "N / Total rows loaded" 표시).
    void setTotalRowCount(int total);

    /// @brief 상태바 텍스트를 반환합니다.
    QString statusText() const;
    /// @brief 상태바 텍스트를 설정합니다.
    void setStatusText(const QString& text);
    /// @brief 로드된 행 수를 반환합니다.
    int loadedRowCount() const;

    // ─── Deprecated Aliases (하위 호환) ─────────────────────
    // 아래 API는 DBExplorerUI 2.0에서 제거 예정입니다.

    /// @deprecated Use selectedRow() instead.
    [[deprecated("Use selectedRow() instead")]]
    int currentRow() const { return selectedRow(); }

    /// @deprecated Use cellValue(row, col) instead.
    [[deprecated("Use cellValue(row, col) instead")]]
    QString cellText(int row, int col) const { return cellValue(row, col); }

signals:
    /// @brief 셀이 더블클릭되었을 때 발생합니다.
    void cellDoubleClicked(int row, int col);
    /// @brief 셀이 클릭되었을 때 발생합니다.
    void cellClicked(int row, int col);
    /// @brief 선택이 변경되었을 때 발생합니다.
    void selectionChanged();
    /// @brief 행 수가 변경되었을 때 발생합니다.
    void rowCountChanged(int count);
    /// @brief 셀이 편집되었을 때 발생합니다.
    void cellEdited(int row, int col, const QString& oldValue, const QString& newValue);
    /// @brief 행이 삽입되었을 때 발생합니다.
    void rowInserted(int row);
    /// @brief 행이 제거되었을 때 발생합니다.
    void rowRemoved(int row);
    /// @brief 스크롤이 끝에 도달하여 추가 데이터가 필요할 때 발생합니다.
    void fetchMoreRequested();

protected:
    void keyPressEvent(QKeyEvent* event) override;

private:
    void setupUI();
    QTableView* createTableView();
    void showContextMenu(const QPoint& pos);
    void exportDelimited(const QString& delimiter, const QString& path);
    QTableView* activeTableView() const;
    QAbstractItemModel* activeModel() const;
    QStandardItemModel* activeStandardModel() const;
    void performFindAll(const QString& text);
    void navigateToFindMatch();

    class Impl;
    std::unique_ptr<Impl> m_impl;
};

} // namespace DBExplorerUI
