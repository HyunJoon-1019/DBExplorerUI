# DBExplorerUI

[![Headers](https://github.com/HyunJoon-1019/DBExplorerUI/actions/workflows/headers.yml/badge.svg)](https://github.com/HyunJoon-1019/DBExplorerUI/actions/workflows/headers.yml)
[![Docs](https://github.com/HyunJoon-1019/DBExplorerUI/actions/workflows/docs.yml/badge.svg)](https://github.com/HyunJoon-1019/DBExplorerUI/actions/workflows/docs.yml)

> **포트폴리오 공개 저장소** — 공개 API 헤더, 문서, 테스트, 샘플만 포함합니다.
> 구현부(`src/`)는 공개하지 않으므로 이 저장소만으로는 빌드되지 않습니다.
> 코드 리뷰나 상세 내용이 필요하시면 연락 주세요.

Qt 기반 크로스플랫폼 DBMS 도구 UI 라이브러리.

Qt를 잘 모르는 개발자도 간단한 API로 데이터베이스 관리 도구를 만들 수 있습니다.

## 화면

저장소에 포함된 샘플 애플리케이션(`samples/DBExplorerUI_Sample`)을 빌드해 실행한 화면입니다.
스키마 트리 · 속성 그리드 · 도킹 패널 · 로그 · 터미널이 한 화면에 구성되어 있습니다.

```bash
cmake -S . -B build -DDBEXPLORERUI_BUILD_SAMPLES=ON \
      -DCMAKE_PREFIX_PATH="C:/Qt/6.11.1/msvc2022_64"
cmake --build build --config Release --target DBExplorerUI_Sample
```

![SQL 에디터](docs/images/01-sql-editor.png)

| | |
|:--|:--|
| ![데이터 그리드](docs/images/02-data-grid.png)<br>**데이터 그리드** — 정렬·필터, 가상화로 100만 건 처리 | ![차트](docs/images/03-chart.png)<br>**차트** — 7가지 타입, 이미지 내보내기 |
| ![ER 다이어그램](docs/images/07-er-diagram.png)<br>**ER 다이어그램** — PK/FK 표기, 자동 배치, 미니맵 | ![Hex 뷰어](docs/images/05-hex-viewer.png)<br>**Hex 뷰어** — 오프셋·헥스·ASCII 3단 구성 |

<details>
<summary>JSON 뷰어 · 스키마 비교 화면 보기</summary>

![JSON 뷰어](docs/images/04-json-viewer.png)

![스키마 비교](docs/images/06-schema-diff.png)

</details>

## 플랫폼 지원

| 플랫폼 | 컴파일러 | 상태 |
|--------|---------|------|
| Windows 10/11 | MSVC 2022 | ✅ |
| macOS (Apple Silicon) | Clang | ✅ |
| macOS (Intel) | Clang | ✅ |
| Linux (x64) | GCC 11+ | ✅ |

## 컴포넌트 (42개)

### Core / Layout
| 컴포넌트 | 설명 | MFC 대응 |
|---------|------|---------| 
| `DBExplorerMainWindow` | 메인 윈도우 + 도킹 패널 | CFrameWnd |
| `DBExplorerPanel` | 컨테이너 패널 | CWnd |
| `DBExplorerDockPanel` | 도킹 가능 패널 | CDockablePane |
| `DBExplorerTabWidget` | 탭 위젯 | CTabCtrl |
| `DBExplorerSplitter` | 분할 뷰 | CSplitterWnd |
| `DBExplorerLayout` | 레이아웃 유틸리티 | — |

### Data Display
| 컴포넌트 | 설명 | MFC 대응 |
|---------|------|---------| 
| `DBExplorerGrid` | 데이터 그리드 (가상화, 100만건) | CListCtrl (Report) |
| `DBExplorerTreeBrowser` | 스키마/파일 트리 | CTreeCtrl |
| `DBExplorerTreeModel` | 트리 데이터 모델 | — |
| `DBExplorerPropertyGrid` | 속성 편집기 | CMFCPropertyGridCtrl |
| `DBExplorerChart` | 차트 (7가지 타입) | 3rd party chart |
| `DBExplorerLogView` | 로그 뷰 | CListBox |

### Editor
| 컴포넌트 | 설명 | MFC 대응 |
|---------|------|---------| 
| `DBExplorerEditor` | SQL/JSON/코드 에디터 (구문 강조, 디버그) | CRichEditCtrl + Scintilla |
| `SyntaxHighlighter` | 구문 강조 엔진 | — |
| `DBExplorerCodeDiff` | 코드 비교 뷰어 | — |
| `DBExplorerSearchDialog` | 찾기/바꾸기 대화상자 | — |

### Viewer
| 컴포넌트 | 설명 | MFC 대응 |
|---------|------|---------| 
| `DBExplorerJsonViewer` | JSON 트리 뷰어 | — |
| `DBExplorerHexViewer` | 16진수 뷰어 | — |
| `DBExplorerImageViewer` | 이미지 뷰어 | — |
| `DBExplorerERDiagram` | ER 다이어그램 | — |
| `DBExplorerTerminal` | 터미널/콘솔 | — |

### Dialog
| 컴포넌트 | 설명 | MFC 대응 |
|---------|------|---------| 
| `DBExplorerDialog` | 테마 적용 대화상자 | CDialog |
| `DBExplorerCustomDialog` | 커스텀 아이콘 대화상자 | CDialog |
| `DBExplorerMessageBox` | 메시지 박스 | AfxMessageBox |
| `DBExplorerInputDialog` | 입력 대화상자 | — |
| `DBExplorerProgressDialog` | 진행 대화상자 | — |
| `DBExplorerFormWidget` | 폼 위젯 | — |

### Toolbar / Menu / StatusBar
| 컴포넌트 | 설명 | MFC 대응 |
|---------|------|---------| 
| `DBExplorerToolBar` | 테마 적용 툴바 | CToolBar |
| `DBExplorerMenuBar` | 메뉴바 + 메뉴 | CMenuBar |
| `DBExplorerStatusBar` | 상태바 | CStatusBar |

### Notification / Loading
| 컴포넌트 | 설명 |
|---------|------|
| `DBExplorerNotification` | 토스트 알림 |
| `DBExplorerLoadingOverlay` | 로딩 오버레이 |
| `DBExplorerProgressPanel` | 진행 패널 |

### Utility
| 컴포넌트 | 설명 |
|---------|------|
| `DBExplorerTheme` | 테마 관리 (Dark/Light/Custom) |
| `DBExplorerIcon` | QPainter 기반 동적 아이콘 |
| `DBExplorerThread` | 비동기 작업 유틸리티 |
| `DBExplorerExcel` | Excel 읽기/쓰기 (QXlsx 내장) |
| `DBExplorerQueryUtils` | SQL 쿼리 유틸리티 |
| `DBExplorerItemDelegate` | 테마 적용 셀 델리게이트 |
| `DBExplorerBuilder` | 메뉴/툴바 빌더 |
| `DBExplorerShortcutManager` | 단축키 관리 |
| `DBExplorerShortcutWidget` | 단축키 편집 위젯 |

## 빌드

### 요구사항
- CMake 3.16+
- Qt 6.x (Widgets, Core, Gui, Svg)
- C++17 컴파일러

### Windows
```bash
cmake -S . -B build -DDBEXPLORERUI_BUILD_SHARED=ON -DDBEXPLORERUI_BUILD_SAMPLES=ON
cmake --build build --config Release
```

### macOS / Linux
```bash
cmake -S . -B build
cmake --build build --config Release
```

### 빌드 옵션

| 옵션 | 기본값 | 설명 |
|------|--------|------|
| `DBEXPLORERUI_BUILD_SHARED` | `ON` | 공유 라이브러리(DLL) 빌드 |
| `DBEXPLORERUI_BUILD_SAMPLES` | `ON` | 샘플 앱 빌드 |
| `DBEXPLORERUI_BUILD_TESTS` | `OFF` | 유닛 테스트 빌드 |
| `DBEXPLORERUI_DEPLOY_SDK` | `OFF` | 헤더+바이너리 자동 배포 |

## 사용법

```cpp
#include <DBExplorerUI/DBExplorerUI.h>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    
    // 테마 설정
    auto& theme = DBExplorerUI::DBExplorerTheme::instance();
    theme.setTheme(DBExplorerUI::DBExplorerTheme::Dark);
    theme.applyTo(&app);
    
    // 메인 윈도우
    DBExplorerUI::DBExplorerMainWindow window("My DBMS Tool");
    
    // SQL 에디터
    auto* editor = new DBExplorerUI::DBExplorerEditor();
    editor->setSyntaxMode(DBExplorerUI::DBExplorerEditor::SQL);
    window.addCenterTab("SQL", editor);
    
    // 데이터 그리드
    auto* grid = new DBExplorerUI::DBExplorerGrid();
    grid->loadData({{"1", "Alice"}, {"2", "Bob"}}, {"ID", "Name"});
    window.addCenterTab("Results", grid);
    
    window.show();
    return app.exec();
}
```

## CMake 통합

### 방법 1: add_subdirectory

```cmake
add_subdirectory(libs/DBExplorerUI)
target_link_libraries(MyApp PRIVATE DBExplorerUI)
```

### 방법 2: find_package (설치 후)

```cmake
find_package(DBExplorerUI REQUIRED)
target_link_libraries(MyApp PRIVATE DBExplorerUI::DBExplorerUI)
```

## 라이선스

DBExplorerUI는 [MIT 라이선스](LICENSE)로 배포됩니다.

이 소프트웨어는 Qt Framework를 사용하며, Qt는 [LGPLv3](https://www.gnu.org/licenses/lgpl-3.0.html) 라이선스로 동적 링크됩니다.
Qt 소스코드: https://code.qt.io/
