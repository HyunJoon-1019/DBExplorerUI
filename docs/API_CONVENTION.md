# DBExplorerUI API 네이밍 규칙

> DBExplorerUI 라이브러리의 모든 공개 API는 아래 규칙을 따릅니다.  
> 소비 프로젝트(DBExplorer 등)에서 API를 호출할 때 이 문서를 참조하세요.

---

## 클래스 네이밍

| 규칙 | 예시 |
|------|------|
| `DBExplorer` 접두사 + PascalCase | `DBExplorerGrid`, `DBExplorerEditor`, `DBExplorerChart` |
| 네임스페이스 `DBExplorerUI::` 사용 | `DBExplorerUI::DBExplorerGrid grid;` |
| 위젯은 `QWidget` 상속 | `class DBExplorerGrid : public QWidget` |
| 유틸리티는 static-only | `DBExplorerLayout::horizontal(...)` |

## Getter 네이밍

| 패턴 | 예시 | ❌ 사용하지 않는 형태 |
|------|------|---------------------|
| 명사형 | `rowCount()`, `headers()`, `text()` | ~~getRowCount()~~, ~~getHeaders()~~ |
| Boolean: `is` / `has` 접두사 | `isEmpty()`, `hasChanges()` | ~~empty()~~ (STL 스타일 사용 안 함) |
| 현재 선택: `selected` 접두사 | `selectedRow()`, `selectedRows()` | ~~currentRow()~~ (deprecated) |

## Setter 네이밍

| 패턴 | 예시 |
|------|------|
| `set` + PascalCase 속성명 | `setText()`, `setTheme()`, `setReadOnly()` |
| Boolean 토글 | `setShowToolbar(bool)`, `setBorder(bool)` |
| 데이터 로드 | `loadData(data, headers)` — `set`이 아닌 `load` |

## 셀/데이터 접근

| 용도 | 정규 API | ❌ 사용하지 않는 형태 |
|------|---------|---------------------|
| 셀 값 읽기 | `cellValue(row, col)` | ~~cellText()~~, ~~cell()~~ |
| 셀 값 쓰기 | `setCellValue(row, col, value)` | ~~setCellText()~~ |
| 셀 null 체크 | `isCellNull(row, col)` | |
| 원본 값 (변경 추적) | `originalCellValue(row, col)` | |

## 내보내기

| 형식 | API |
|------|-----|
| CSV | `exportToCSV(filePath)` |
| TSV | `exportToTSV(filePath)` |
| JSON | `exportToJSON(filePath)` |
| Excel | `exportToExcel(filePath)` |
| 클립보드 | `copySelectionToClipboard()` |

## 시그널 네이밍

| 패턴 | 예시 |
|------|------|
| 과거 분사 / 동사 | `clicked()`, `cellEdited()`, `themeChanged()` |
| 상태 변경 | `selectionChanged()`, `rowCountChanged(int)` |
| 요청 | `fetchMoreRequested()` |

## Deprecated API 전환 표

다음 API는 하위 호환성을 위해 유지되지만, **DBExplorerUI 2.0에서 제거 예정**입니다.

| Deprecated API | 정규 API | 대상 클래스 |
|---------------|---------|------------|
| `currentRow()` | `selectedRow()` | `DBExplorerGrid` |
| `cellText(r, c)` | `cellValue(r, c)` | `DBExplorerGrid` |
| `setPlainText(text)` | `setText(text)` | `DBExplorerEditor` |

## 네임스페이스

```cpp
// 권장: 네임스페이스 명시
DBExplorerUI::DBExplorerGrid* grid = new DBExplorerUI::DBExplorerGrid();

// 허용: using 선언
using namespace DBExplorerUI;
DBExplorerGrid* grid = new DBExplorerGrid();
```

## 스레드 안전성

| 클래스 | 스레드 안전 | 비고 |
|--------|-----------|------|
| `DBExplorerTheme` | ⚠️ GUI 스레드만 | 싱글톤, GUI 스레드에서만 접근 |
| `DBExplorerThread` | ✅ | 별도 스레드에서 작업 실행 |
| 모든 위젯 | ⚠️ GUI 스레드만 | Qt 표준 규칙 준수 |
