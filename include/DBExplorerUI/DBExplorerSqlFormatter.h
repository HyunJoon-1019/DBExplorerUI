#pragma once
/*!
@file   DBExplorerSqlFormatter.h
@brief  SQL 문자열을 옵션에 맞게 정렬(Format SQL)하는 포매터.
        DBExplorerScintilla::formatSql() 에서 사용하며, 단독으로도 호출할 수 있다.
*/

#include "DBExplorerUI_Global.h"

#include <QString>

#include <functional>

class QWidget;

namespace DBExplorerUI {

/// JOIN 키워드의 개행 위치 스타일
enum class SqlJoinStyle {
    NewlineBefore = 0,  ///< JOIN 앞에서 개행 (기본)
    NewlineAfter = 1,   ///< JOIN 뒤에서 개행, 조인 테이블은 다음 줄
};

/// DB 방언 종류
enum class SqlDialect {
    Generic = 0,
    Oracle,
    MySQL,
    PostgreSQL,
    SQLServer,
    SQLite,
    BigQuery
};

/// SQL 포맷 옵션
struct SqlFormatOptions {
    bool keywordRightAlign = false;       ///< 키워드 우측 정렬
    bool leadingComma = false;            ///< 콤마를 줄 맨 앞에 배치
    int keywordCase = 1;                  ///< 1: 대문자, 2: 소문자, 그 외: 원본 유지
    // 아래 3개는 원본 SQLFormatter 에서도 결과에 영향을 주지 않는다 (예약, 현재 미사용).
    bool multiLine = true;                ///< (미사용) 멀티라인
    bool indent = true;                   ///< (미사용) 들여쓰기
    int width = 80;                       ///< (미사용) 최대 라인 너비. 원본의 줄 접기(WrapLine)가 비어 있었음
    int indentSize = 4;                   ///< 들여쓰기 공백 수
    bool spaceAroundOperators = true;     ///< 연산자 주변 공백
    bool newlinePerColumn = true;         ///< SELECT 컬럼 개행
    bool leadingOperator = true;          ///< AND/OR 를 줄 맨 앞에 배치
    bool upperCaseBuiltinFuncs = true;    ///< 내장 함수명 대문자 변환
    bool alignColumnAliases = false;      ///< SELECT 절 별칭(AS) 세로 정렬
    SqlJoinStyle joinStyle = SqlJoinStyle::NewlineBefore;
    bool orderGroupByMultiLine = true;    ///< ORDER BY / GROUP BY 항목 개행
    SqlDialect dialect = SqlDialect::Generic; ///< DB 방언 설정
};

class DBEXPLORERUI_EXPORT DBExplorerSqlFormatter {
public:
    /// SQL 을 포맷해서 반환한다. 줄바꿈은 항상 "\n" 으로 정규화된다.
    static QString format(const QString& sql, const SqlFormatOptions& options);
    /// 전역 기본 옵션(defaultOptions())으로 포맷한다.
    static QString format(const QString& sql);

    /// 전역 기본 옵션. 에디터의 Format SQL(Ctrl+Shift+F)은 개별 지정이 없으면 이 값을 쓴다.
    /// 애플리케이션이 설정을 로드/저장할 때 갱신한다. (GUI 스레드 전용)
    static SqlFormatOptions defaultOptions();
    static void setDefaultOptions(const SqlFormatOptions& options);

    /// 옵션 설정창을 여는 핸들러. 등록되어 있으면 에디터 우클릭 메뉴에
    /// "SQL Format Options..." 항목이 나타나고, 선택 시 호출된다. (nullptr 이면 해제)
    using OptionsDialogHandler = std::function<void(QWidget* parent)>;
    static void setOptionsDialogHandler(OptionsDialogHandler handler);
    static bool hasOptionsDialogHandler();
    static void openOptionsDialog(QWidget* parent);
};

}  // namespace DBExplorerUI
