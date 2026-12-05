# DBExplorerUI Quick Start Guide

> DBExplorerUI v1.1.0 — Qt6 기반 크로스플랫폼 UI 컴포넌트 라이브러리

## 빌드 요구사항

| 항목 | 최소 버전 |
|------|-----------|
| C++ | C++17 |
| CMake | 3.16 |
| Qt | 6.x (Widgets, Core, Gui, Svg) |
| 컴파일러 | MSVC 2019+ / GCC 11+ / Clang 14+ / Apple Clang |

## 빌드 방법

```bash
# 1. 빌드 디렉토리 생성
cd DBExplorerProject/DBExplorerUI
mkdir build && cd build

# 2. CMake 구성
cmake .. -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/gcc_64

# 3. 빌드
cmake --build . --config Release
```

### CMake 옵션

| 옵션 | 기본값 | 설명 |
|------|--------|------|
| `DBEXPLORERUI_BUILD_SHARED` | ON | 공유 라이브러리(DLL/dylib) 빌드 |
| `DBEXPLORERUI_BUILD_SAMPLES` | ON | 샘플 앱 빌드 |
| `DBEXPLORERUI_BUILD_TESTS` | OFF | 유닛 테스트 빌드 |
| `DBEXPLORERUI_DEPLOY_SDK` | OFF | SDK 디렉토리로 자동 배포 |

## 프로젝트에 통합하기

### CMake `find_package` 방식

```cmake
find_package(DBExplorerUI REQUIRED)
target_link_libraries(MyApp PRIVATE DBExplorerUI::DBExplorerUI)
```

### 서브디렉토리 방식

```cmake
add_subdirectory(DBExplorerUI)
target_link_libraries(MyApp PRIVATE DBExplorerUI)
```

## 첫 번째 프로그램

```cpp
#include <QApplication>
#include <DBExplorerUI/DBExplorerUI.h>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    // 테마 초기화 (다크 모드)
    DBExplorerUI::DBExplorerTheme::instance().setTheme(DBExplorerUI::DBExplorerTheme::Dark);
    DBExplorerUI::DBExplorerTheme::instance().applyToApplication();

    // 메인 윈도우
    DBExplorerUI::DBExplorerMainWindow window;
    window.setWindowTitle("My App");
    window.resize(1200, 800);
    window.show();

    return app.exec();
}
```

## 핵심 컴포넌트 사용법

### DBExplorerGrid — 고성능 데이터 그리드

```cpp
auto* grid = new DBExplorerUI::DBExplorerGrid();

// 데이터 로드 (가상화 모델 — 100만건 OK)
QList<QStringList> data = {{"1", "Alice"}, {"2", "Bob"}};
grid->loadData(data, {"ID", "Name"}, "Users");

// 편집 모드
grid->setReadOnly(false);
grid->setColumnReadOnly(0, true);  // ID 컬럼은 수정 불가

// 드롭다운 컬럼
grid->setColumnComboBoxItems(2, {"Admin", "User", "Guest"});

// 변경 추적
connect(grid, &DBExplorerUI::DBExplorerGrid::cellEdited,
    [](int row, int col, const QString& oldVal, const QString& newVal) {
        qDebug() << "Edited:" << row << col << oldVal << "->" << newVal;
    });

// 내보내기
grid->exportToExcel("output.xlsx");
grid->exportToCSV("output.csv");
```

### DBExplorerEditor — SQL/JSON 코드 에디터

```cpp
auto* editor = new DBExplorerUI::DBExplorerEditor();
editor->setSyntaxMode(DBExplorerUI::DBExplorerEditor::SQL);
editor->setCompletionWords({"SELECT", "FROM", "WHERE", "INSERT"});
editor->setEditorFont("Consolas", 11);

// 실행 시그널
connect(editor, &DBExplorerUI::DBExplorerEditor::executeRequested,
    [](const QString& query) { /* 쿼리 실행 */ });
```

### DBExplorerTreeBrowser — 트리 탐색기

```cpp
auto* tree = new DBExplorerUI::DBExplorerTreeBrowser();

// 아이콘 프로바이더 설정
tree->setIconProvider([](const QVariant& data) -> QIcon {
    // data에 따라 적절한 아이콘 반환
    return DBExplorerUI::DBExplorerIcon::database();
});

// 노드 추가
auto* root = tree->addTopLevelItem("Database", QVariant("db1"));
tree->addChildItem(root, "Tables", QVariant("tables"));

// 선택 이벤트
connect(tree, &DBExplorerUI::DBExplorerTreeBrowser::itemSelected,
    [](const QModelIndex& index) { /* 노드 선택 처리 */ });
```

### DBExplorerDialog — 테마 적용 대화상자

```cpp
DBExplorerUI::DBExplorerDialog dlg("Settings", parentWidget, 500, 400);

auto* form = new DBExplorerUI::DBExplorerFormWidget();
form->setTitle("Connection Settings");
form->addLineEdit("host", "Host", "localhost");
form->addLineEdit("port", "Port", "3306");
form->addComboBox("type", "Type", {"MySQL", "PostgreSQL", "SQLite"});

dlg.setContentWidget(form);
dlg.addOkCancelButtons();

if (dlg.exec() == QDialog::Accepted) {
    QString host = form->value("host");
    // ...
}
```

### DBExplorerChart — 차트 위젯

```cpp
auto* chart = new DBExplorerUI::DBExplorerChart();
chart->setChartType(DBExplorerUI::DBExplorerChart::Bar);
chart->setData({10, 25, 15, 30}, {"Q1", "Q2", "Q3", "Q4"});
chart->setTitle("Quarterly Revenue");
```

## 테마 시스템

DBExplorerUI는 다크/라이트 테마를 런타임에 전환할 수 있습니다:

```cpp
auto& theme = DBExplorerUI::DBExplorerTheme::instance();

// 테마 전환
theme.setTheme(DBExplorerUI::DBExplorerTheme::Light);
theme.applyToApplication();

// 테마 색상 사용
auto colors = theme.colors();
widget->setStyleSheet(
    QString("background: %1; color: %2;")
    .arg(colors.background.name(), colors.foreground.name()));

// 테마 변경 감지
connect(&theme, &DBExplorerUI::DBExplorerTheme::themeChanged, [&]() {
    // UI 갱신
});
```

### 아이콘 가이드라인

> ⚠️ SVG 파일을 사용하지 마세요. `QPainter`로 아이콘을 동적 렌더링합니다.

```cpp
// DBExplorerIcon 사용
auto icon = DBExplorerUI::DBExplorerIcon::database();

// 또는 직접 QPainter로 그리기
QPixmap px(16, 16);
px.fill(Qt::transparent);
QPainter p(&px);
p.setPen(theme.colors().foreground);
// ... 그리기 로직 ...
```

## 전체 컴포넌트 목록 (42개)

| 카테고리 | 컴포넌트 |
|----------|----------|
| **레이아웃** | DBExplorerMainWindow, DBExplorerPanel, DBExplorerSplitter, DBExplorerDockPanel, DBExplorerLayout |
| **데이터** | DBExplorerGrid, DBExplorerPropertyGrid, DBExplorerTreeBrowser, DBExplorerTreeModel, DBExplorerExcel |
| **에디터** | DBExplorerEditor, SyntaxHighlighter, DBExplorerQueryUtils |
| **시각화** | DBExplorerChart, DBExplorerERDiagram, DBExplorerJsonViewer, DBExplorerHexViewer, DBExplorerImageViewer, DBExplorerCodeDiff |
| **네비게이션** | DBExplorerTabWidget, DBExplorerToolBar, DBExplorerMenuBar, DBExplorerStatusBar |
| **대화상자** | DBExplorerDialog, DBExplorerCustomDialog, DBExplorerFormWidget, DBExplorerSearchDialog, DBExplorerMessageBox, DBExplorerInputDialog |
| **피드백** | DBExplorerNotification, DBExplorerProgressDialog, DBExplorerProgressPanel, DBExplorerLoadingOverlay, DBExplorerLogView |
| **유틸리티** | DBExplorerTheme, DBExplorerIcon, DBExplorerBuilder, DBExplorerItemDelegate, DBExplorerShortcutManager, DBExplorerShortcutWidget, DBExplorerThread, DBExplorerTerminal |

## 라이선스

내부 전용 라이브러리입니다.
