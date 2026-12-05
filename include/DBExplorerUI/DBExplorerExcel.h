#pragma once

#include "DBExplorerUI_Global.h"
#include <QString>
#include <QStringList>
#include <QVariant>
#include <memory>

// QXlsx forward declarations
namespace QXlsx {
    class Document;
}

namespace DBExplorerUI {

class DBExplorerGrid;

/**
 * @class DBExplorerExcel
 * @brief Excel 파일 읽기/쓰기를 위한 사용자 친화적 래퍼
 *
 * QXlsx를 기반으로 DBExplorerUI 스타일의 직관적 API 제공.
 * DBExplorerGrid와의 연동을 통해 그리드 데이터를 엑셀로 내보내거나
 * 엑셀 데이터를 그리드로 불러올 수 있습니다.
 *
 * 사용 예:
 * @code
 *   // 엑셀 생성 & 저장
 *   auto excel = DBExplorerExcel::create();
 *   excel.writeHeaders({"Name", "Age", "City"});
 *   excel.writeRow({"Alice", "30", "Seoul"});
 *   excel.saveAs("output.xlsx");
 *
 *   // 그리드 → 엑셀
 *   auto excel = DBExplorerExcel::fromGrid(grid);
 *   excel.saveAs("export.xlsx");
 *
 *   // 엑셀 → 그리드
 *   auto excel = DBExplorerExcel::open("data.xlsx");
 *   excel.toGrid(grid);
 * @endcode
 */
class DBEXPLORERUI_EXPORT DBExplorerExcel {
public:
    DBExplorerExcel();
    ~DBExplorerExcel();

    // Move semantics
    DBExplorerExcel(DBExplorerExcel&& other) noexcept;
    DBExplorerExcel& operator=(DBExplorerExcel&& other) noexcept;

    // No copy
    DBExplorerExcel(const DBExplorerExcel&) = delete;
    DBExplorerExcel& operator=(const DBExplorerExcel&) = delete;

    // ─── 팩토리 ─────────────────────────────────────
    /// 새 빈 엑셀 문서 생성
    static DBExplorerExcel create();
    /// 기존 엑셀 파일 열기
    static DBExplorerExcel open(const QString& filePath);

    // ─── 시트 관리 ──────────────────────────────────
    /// 새 시트 추가 (Builder 패턴)
    DBExplorerExcel& addSheet(const QString& name);
    /// 시트 선택
    DBExplorerExcel& selectSheet(const QString& name);
    /// 시트 목록
    QStringList sheetNames() const;

    // ─── 데이터 쓰기 ────────────────────────────────
    /// 헤더 행 쓰기 (첫 번째 행에 작성)
    DBExplorerExcel& writeHeaders(const QStringList& headers);
    /// 현재 행 위치에 데이터 행 추가 (자동 증가)
    DBExplorerExcel& writeRow(const QStringList& values);
    /// 특정 행에 데이터 쓰기 (1-based)
    DBExplorerExcel& writeRow(int row, const QStringList& values);
    /// 특정 셀에 값 쓰기 (1-based row, col)
    DBExplorerExcel& writeCell(int row, int col, const QVariant& value);

    // ─── 데이터 읽기 ────────────────────────────────
    /// 특정 셀 값 읽기 (1-based)
    QVariant readCell(int row, int col) const;
    /// 특정 행 데이터 읽기 (1-based)
    QStringList readRow(int row) const;
    /// 사용 영역의 총 행 수
    int rowCount() const;
    /// 사용 영역의 총 열 수
    int columnCount() const;

    // ─── DBExplorerGrid 연동 ────────────────────────────
    /// DBExplorerGrid의 현재 데이터를 엑셀로 변환
    static DBExplorerExcel fromGrid(DBExplorerGrid* grid);
    /// 엑셀 데이터를 DBExplorerGrid에 로드
    void toGrid(DBExplorerGrid* grid) const;

    // ─── 저장 ───────────────────────────────────────
    /// 파일로 저장
    bool saveAs(const QString& filePath);

    // ─── 고급 (원본 QXlsx 접근) ─────────────────────
    /// 내부 QXlsx::Document에 직접 접근 (고급 사용자용)
    QXlsx::Document* document();
    const QXlsx::Document* document() const;

    /// 유효한 문서가 열려 있는지 확인
    bool isValid() const;

private:
    std::unique_ptr<QXlsx::Document> m_doc;
    int m_currentRow = 1; // 자동 증가 행 위치 (writeRow에서 사용)
};

} // namespace DBExplorerUI
