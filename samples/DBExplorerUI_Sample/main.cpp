/**
 * ╔═════════════════════════════════════════════════════════════════════╗
 * ║              DBExplorerUI Sample Application                          ║
 * ║                                                                   ║
 * ║  이 파일은 DBExplorerUI 라이브러리의 전체 컴포넌트(49개)를 사용하는   ║
 * ║  예제 코드입니다. Qt를 잘 모르는 개발자도 이 코드를 참고하여      ║
 * ║  DBMS 도구를 개발할 수 있습니다.                                  ║
 * ║                                                                   ║
 * ║  DB 연결이나 JDBCHelper 없이 DBExplorerUI 자체만으로             ║
 * ║  모든 UI 기능을 시연합니다.                                       ║
 * ╚═════════════════════════════════════════════════════════════════════╝
 *
 * ┌─────────────────────────────────────────────────────────────────────┐
 * │                        빌드 방법 (Windows)                         │
 * ├─────────────────────────────────────────────────────────────────────┤
 * │  사전 요구사항:                                                    │
 * │   - Qt 6.x (msvc2022_64)                                          │
 * │   - CMake 3.16 이상                                                │
 * │   - Visual Studio 2022 (빌드 도구)                                │
 * │                                                                   │
 * │  1. DBExplorerUI 루트 디렉토리로 이동:                                │
 * │     cd C:\...\DBExplorerUI                                            │
 * │                                                                   │
 * │  2. 빌드 디렉토리 생성 및 CMake 구성:                             │
 * │     mkdir build && cd build                                        │
 * │     cmake -G "Visual Studio 17 2022" -A x64                       │
 * │       -DCMAKE_PREFIX_PATH=C:/Qt/6.11.1/msvc2022_64 ..             │
 * │                                                                   │
 * │  3. Release 빌드 (DBExplorerUI.dll + 샘플 앱):                        │
 * │     cmake --build . --config Release --target DBExplorerUI_Sample     │
 * │                                                                   │
 * │  4. 실행:                                                          │
 * │     cd Bin\Release                                                │
 * │     DBExplorerUI_Sample.exe                                            │
 * │                                                                   │
 * │  CMake가 windeployqt를 자동 실행하여 Qt DLL을 복사합니다.         │
 * │  DBExplorerUI.dll도 자동으로 샘플 출력 디렉토리에 복사됩니다.         │
 * ├─────────────────────────────────────────────────────────────────────┤
 * │                        빌드 방법 (macOS)                           │
 * ├─────────────────────────────────────────────────────────────────────┤
 * │  cd DBExplorerUI && mkdir build && cd build                            │
 * │  cmake -DCMAKE_PREFIX_PATH=~/Qt/6.x/macos ..                      │
 * │  cmake --build . --config Release --target DBExplorerUI_Sample        │
 * │  open Bin/Release/DBExplorerUI_Sample                                  │
 * ├─────────────────────────────────────────────────────────────────────┤
 * │                        빌드 방법 (Linux)                           │
 * ├─────────────────────────────────────────────────────────────────────┤
 * │  cd DBExplorerUI && mkdir build && cd build                            │
 * │  cmake ..                                                          │
 * │  cmake --build . --config Release --target DBExplorerUI_Sample        │
 * │  ./Bin/Release/DBExplorerUI_Sample                                     │
 * └─────────────────────────────────────────────────────────────────────┘
 *
 * ┌─────────────────────────────────────────────────────────────────────┐
 * │  사용되는 DBExplorerUI 컴포넌트 전체 목록 (44개):                     │
 * ├─────────────────────────────────────────────────────────────────────┤
 * │  [UI 위젯]                                                        │
 * │   01. DBExplorerMainWindow   - 메인 윈도우 (QMainWindow 래퍼)         │
 * │   02. DBExplorerEditor       - SQL/JSON/코드 에디터                   │
 * │   03. DBExplorerGrid         - 데이터 그리드 (100만건 가상화)         │
 * │   04. DBExplorerTreeBrowser  - 스키마 트리 (필터/Lazy Loading)         │
 * │   05. DBExplorerChart        - 차트 (7종: Bar/Line/Pie/Donut 등)      │
 * │   06. DBExplorerLogView      - 로그 뷰 (레벨별 색상)                  │
 * │   07. DBExplorerPropertyGrid - 속성 편집기 (카테고리/타입별)          │
 * │   08. DBExplorerJsonViewer   - JSON 트리 뷰어                         │
 * │   09. DBExplorerHexViewer    - 16진수 바이너리 뷰어                   │
 * │   10. DBExplorerCodeDiff     - 코드 비교 (LCS diff)                   │
 * │   11. DBExplorerERDiagram    - ER 다이어그램 (관계도)                  │
 * │   12. DBExplorerTerminal     - 터미널 (ANSI 색상)                     │
 * │   13. DBExplorerImageViewer  - 이미지 뷰어 (줌/팬/회전)               │
 * │   14. DBExplorerToolBar      - 도구 모음                               │
 * │   15. DBExplorerTabWidget    - 탭 위젯                                 │
 * │   16. DBExplorerSplitter     - 분할 패널                               │
 * │   17. DBExplorerStatusBar    - 상태 바                                 │
 * │   18. DBExplorerPanel        - 패널 컨테이너                           │
 * │   19. DBExplorerProgressPanel- 진행률 패널 (인라인)                    │
 * │                                                                   │
 * │  [대화상자]                                                        │
 * │   20. DBExplorerDialog       - 테마 호환 대화상자 베이스              │
 * │   21. DBExplorerFormWidget   - 폼 입력 위젯 세트                      │
 * │   22. DBExplorerMessageBox   - 메시지 대화상자 (테마 100% 준수)       │
 * │   23. DBExplorerInputDialog  - 텍스트 입력 대화상자                   │
 * │   24. DBExplorerSearchDialog - 검색/치환 대화상자                     │
 * │   25. DBExplorerProgressDialog - 진행률 대화상자 (모달)               │
 * │                                                                   │
 * │  [알림/토스트]                                                     │
 * │   26. DBExplorerNotification - 토스트 알림 (Success/Info/Warn/Error)   │
 * │                                                                   │
 * │  [테마/스타일]                                                     │
 * │   27. DBExplorerTheme        - 테마 엔진 (Dark/Light/Custom)          │
 * │   28. DBExplorerIcon         - SVG 아이콘 관리                         │
 * │                                                                   │
 * │  [비동기/유틸리티]                                                 │
 * │   29. DBExplorerThread       - 백그라운드 Worker + Timer               │
 * │   30. DBExplorerQueryUtils   - SQL 쿼리 파싱 유틸                     │
 * │   31. SyntaxHighlighter  - 구문 강조 엔진                         │
 * │                                                                   │
 * │  [빌더/관리자]                                                     │
 * │   32. DBExplorerBuilder      - 메뉴/툴바 Fluent 빌더                  │
 * │   33. DBExplorerShortcutManager - 중앙 단축키 관리                     │
 * │   34. DBExplorerShortcutWidget  - 단축키 설정 UI                       │
 * └─────────────────────────────────────────────────────────────────────┘
 */

// ──────────────────────────────────────────────────────────────────────
// [포인트 1] #include <DBExplorerUI/DBExplorerUI.h> 하나만 포함하면 됩니다.
//  개별 헤더를 포함할 필요가 없습니다.
//  이 마스터 헤더가 44개 컴포넌트를 전부 include합니다.
// ──────────────────────────────────────────────────────────────────────
#include <DBExplorerUI/DBExplorerUI.h>

// Qt 기본 (데이터 모델/이벤트 용도 — 이것만 직접 사용합니다)
#include <QApplication>
#include <QStandardItemModel>
#include <QTime>
#include <QRandomGenerator>
#include <QIcon>
#include <QShortcut>
#include <QKeySequence>
#include <QMenuBar>
#include <QMenu>
#include <QLabel>
#include <QCheckBox>
#include <QComboBox>
#include <QVBoxLayout>
#include <QHBoxLayout>

using namespace DBExplorerUI;

// ══════════════════════════════════════════════════════════════════════
// 내부 데이터 — 샘플 DB를 시뮬레이션하는 정적 데이터
// ══════════════════════════════════════════════════════════════════════

struct EmployeeRow { int id; QString name, email, dept; int salary; QString date; };
struct OrderRow { int id; int custId; int empId; double amount; QString date; };
struct ProductRow { int id; QString name; double price; QString category; };

static QList<EmployeeRow> g_employees = {
    {1, "김철수", "kim@test.com",   "개발팀",   5200, "2020-03-15"},
    {2, "이영희", "lee@test.com",   "디자인팀", 4800, "2019-07-22"},
    {3, "박민수", "park@test.com",  "개발팀",   6100, "2018-01-10"},
    {4, "정수진", "jung@test.com",  "기획팀",   4500, "2021-05-03"},
    {5, "최동현", "choi@test.com",  "개발팀",   5800, "2019-11-28"},
    {6, "강지은", "kang@test.com",  "인사팀",   4200, "2022-02-14"},
    {7, "윤서연", "yun@test.com",   "개발팀",   7200, "2017-06-01"},
    {8, "한지훈", "han@test.com",   "마케팅팀", 4900, "2020-09-07"},
    {9, "오민지", "oh@test.com",    "개발팀",   5500, "2021-01-20"},
    {10,"임준혁", "lim@test.com",   "기획팀",   5000, "2018-08-15"},
};

static QList<OrderRow> g_orders = {
    {101, 1, 1, 15000.00, "2024-01-15"},
    {102, 2, 3, 23500.50, "2024-01-18"},
    {103, 1, 5, 8900.00,  "2024-02-01"},
    {104, 3, 2, 45000.00, "2024-02-14"},
    {105, 4, 7, 12300.75, "2024-03-01"},
    {106, 2, 1, 67800.00, "2024-03-15"},
    {107, 5, 4, 9100.25,  "2024-04-01"},
    {108, 3, 6, 31000.00, "2024-04-20"},
};

static QList<ProductRow> g_products = {
    {1, "노트북 Pro",     1500000, "전자기기"},
    {2, "무선 마우스",      35000, "주변기기"},
    {3, "모니터 27인치",   450000, "전자기기"},
    {4, "키보드 기계식",    89000, "주변기기"},
    {5, "USB-C 허브",       45000, "주변기기"},
    {6, "웹캠 HD",          65000, "주변기기"},
    {7, "데스크 매트",      25000, "사무용품"},
};

// ── 헬퍼: 테이블 데이터를 QStandardItemModel로 변환 ──

static QStandardItemModel* createEmployeeModel(QObject* parent) {
    auto* model = new QStandardItemModel(parent);
    model->setHorizontalHeaderLabels({"ID", "이름", "이메일", "부서", "급여", "입사일"});
    for (auto& r : g_employees) {
        QList<QStandardItem*> items;
        items << new QStandardItem(QString::number(r.id))
              << new QStandardItem(r.name)
              << new QStandardItem(r.email)
              << new QStandardItem(r.dept)
              << new QStandardItem(QString::number(r.salary))
              << new QStandardItem(r.date);
        items[0]->setData(r.id, Qt::UserRole);
        items[4]->setData(r.salary, Qt::UserRole);
        model->appendRow(items);
    }
    return model;
}

static QStandardItemModel* createOrderModel(QObject* parent) {
    auto* model = new QStandardItemModel(parent);
    model->setHorizontalHeaderLabels({"주문ID", "고객ID", "직원ID", "금액", "주문일"});
    for (auto& r : g_orders) {
        QList<QStandardItem*> items;
        items << new QStandardItem(QString::number(r.id))
              << new QStandardItem(QString::number(r.custId))
              << new QStandardItem(QString::number(r.empId))
              << new QStandardItem(QString::number(r.amount, 'f', 2))
              << new QStandardItem(r.date);
        model->appendRow(items);
    }
    return model;
}

static QStandardItemModel* createProductModel(QObject* parent) {
    auto* model = new QStandardItemModel(parent);
    model->setHorizontalHeaderLabels({"상품ID", "상품명", "가격", "카테고리"});
    for (auto& r : g_products) {
        QList<QStandardItem*> items;
        items << new QStandardItem(QString::number(r.id))
              << new QStandardItem(r.name)
              << new QStandardItem(QString::number(r.price, 'f', 0))
              << new QStandardItem(r.category);
        model->appendRow(items);
    }
    return model;
}

// ── 헬퍼: 간단한 SQL 시뮬레이션 ──
// 실제 DB 없이 SELECT 쿼리를 내부 데이터로 시뮬레이션합니다.
static QStandardItemModel* simulateQuery(const QString& sql, QObject* parent, int& rowCount) {
    QString lower = sql.toLower().simplified();

    // employees 테이블
    if (lower.contains("from employees") || lower.contains("from e ") || lower.contains("from e\n")) {
        auto* model = new QStandardItemModel(parent);
        model->setHorizontalHeaderLabels({"ID", "이름", "이메일", "부서", "급여", "입사일"});

        for (auto& r : g_employees) {
            // WHERE 절 간단 시뮬레이션
            if (lower.contains("salary > 5000") && r.salary <= 5000) continue;
            if (lower.contains("salary > 4500") && r.salary <= 4500) continue;
            if (lower.contains("dept = '개발팀'") && r.dept != "개발팀") continue;
            if (lower.contains("dept = '기획팀'") && r.dept != "기획팀") continue;

            QList<QStandardItem*> items;
            items << new QStandardItem(QString::number(r.id))
                  << new QStandardItem(r.name)
                  << new QStandardItem(r.email)
                  << new QStandardItem(r.dept)
                  << new QStandardItem(QString::number(r.salary))
                  << new QStandardItem(r.date);
            model->appendRow(items);
        }
        rowCount = model->rowCount();
        return model;
    }

    // orders 테이블
    if (lower.contains("from orders")) {
        rowCount = g_orders.size();
        return createOrderModel(parent);
    }

    // products 테이블
    if (lower.contains("from products")) {
        rowCount = g_products.size();
        return createProductModel(parent);
    }

    // 기본: employees 전체
    rowCount = g_employees.size();
    return createEmployeeModel(parent);
}

// ══════════════════════════════════════════════════════════════════════
// 메인 함수
// ══════════════════════════════════════════════════════════════════════
int main(int argc, char *argv[])
{
    // ──────────────────────────────────────────────────────────────
    // [포인트 2] QApplication 생성 — 모든 Qt 앱의 시작점입니다.
    //  이 한 줄은 반드시 필요합니다.
    // ──────────────────────────────────────────────────────────────
    QApplication app(argc, argv);
    app.setApplicationName("DBExplorerUI Sample");
    app.setOrganizationName("DBExplorer");

    // 앱 아이콘 설정 (작업 표시줄 + 타이틀바)
    app.setWindowIcon(QIcon(":/app_icon.png"));

    // ──────────────────────────────────────────────────────────────
    // [포인트 3] DBExplorerMainWindow — 메인 윈도우를 생성합니다.
    //  QMainWindow를 직접 다룰 필요 없이 간단한 API를 제공합니다.
    //  addLeftPanel(), addBottomPanel(), addCenterTab() 등으로
    //  레이아웃을 구성합니다.
    // ──────────────────────────────────────────────────────────────
    DBExplorerMainWindow window("DBExplorerUI Sample — DBMS Tool Demo");

    // ──────────────────────────────────────────────────────────────
    // [포인트 4] 테마 설정 — Dark 또는 Light 테마를 적용합니다.
    //  setTheme() 하나로 앱 전체의 색상이 바뀝니다.
    // ──────────────────────────────────────────────────────────────
    window.setTheme(DBExplorerTheme::Dark);

    // ══════════════════════════════════════════════════════════════
    //  [A] 왼쪽 패널: 스키마 트리 브라우저
    // ══════════════════════════════════════════════════════════════

    // ──────────────────────────────────────────────────────────────
    // [포인트 5] DBExplorerTreeBrowser — 데이터베이스 스키마를 트리로 표시합니다.
    //  addRootNode()로 루트를 추가하고, addChildNode()로 자식을 추가합니다.
    //  와일드카드 필터(*,%) 지원, Lazy Loading 지원.
    // ──────────────────────────────────────────────────────────────
    auto* treeBrowser = new DBExplorerTreeBrowser();
    treeBrowser->setFilterPlaceholder("스키마 검색... (*, % 지원)");

    // 아이콘은 DBExplorerTreeBrowser::iconForType()으로 가져옵니다.
    auto dbIcon = DBExplorerTreeBrowser::iconForType("DATABASE");
    auto tableIcon = DBExplorerTreeBrowser::iconForType("TABLE");
    auto colIcon = DBExplorerTreeBrowser::iconForType("COLUMN");
    auto viewIcon = DBExplorerTreeBrowser::iconForType("VIEW");

    // 트리 구조 생성: Database → Tables/Views → Columns
    auto* db1 = treeBrowser->addRootNode("SampleDB", dbIcon);
    treeBrowser->setNodeData(db1, Qt::UserRole, "DATABASE");

    auto* tables = treeBrowser->addChildNode(db1, "Tables");
    auto* t1 = treeBrowser->addChildNode(tables, "employees", tableIcon);
    treeBrowser->addChildNode(t1, "id (INT, PK)", colIcon);
    treeBrowser->addChildNode(t1, "name (VARCHAR)", colIcon);
    treeBrowser->addChildNode(t1, "email (VARCHAR)", colIcon);
    treeBrowser->addChildNode(t1, "dept (VARCHAR)", colIcon);
    treeBrowser->addChildNode(t1, "salary (INT)", colIcon);

    auto* t2 = treeBrowser->addChildNode(tables, "orders", tableIcon);
    treeBrowser->addChildNode(t2, "order_id (INT, PK)", colIcon);
    treeBrowser->addChildNode(t2, "customer_id (INT, FK)", colIcon);
    treeBrowser->addChildNode(t2, "amount (DECIMAL)", colIcon);
    treeBrowser->addChildNode(t2, "order_date (DATE)", colIcon);

    auto* t3 = treeBrowser->addChildNode(tables, "products", tableIcon);
    treeBrowser->addChildNode(t3, "product_id (INT, PK)", colIcon);
    treeBrowser->addChildNode(t3, "name (VARCHAR)", colIcon);
    treeBrowser->addChildNode(t3, "price (DECIMAL)", colIcon);

    auto* views = treeBrowser->addChildNode(db1, "Views");

    // ──────────────────────────────────────────────────────────────
    // [포인트 5-1] Lazy Loading — Views 노드를 펼칠 때 동적으로 자식 로딩
    //  실제 앱에서는 DB에서 뷰 목록을 쿼리합니다.
    //  lazyLoadRequested 시그널을 connect하여 처리합니다.
    // ──────────────────────────────────────────────────────────────
    treeBrowser->setNodeExpandable(views, true);
    QObject::connect(treeBrowser, &DBExplorerTreeBrowser::lazyLoadRequested,
        [treeBrowser, viewIcon](DBExplorerTreeNode* node) {
            if (treeBrowser->nodeText(node) == "Views" && node->childCount() == 0) {
                // 실제로는 여기서 DB 쿼리: SELECT view_name FROM information_schema.views
                treeBrowser->addChildNode(node, "v_employee_summary", viewIcon);
                treeBrowser->addChildNode(node, "v_order_details", viewIcon);
                treeBrowser->addChildNode(node, "v_dept_salary_avg", viewIcon);
                treeBrowser->setNodeLoaded(node, true);
            }
        });

    // ──────────────────────────────────────────────────────────────
    // [포인트 5-2] 컨텍스트 메뉴 — 테이블 우클릭 시 액션 메뉴
    //  contextMenuRequested 시그널을 connect하여 처리합니다.
    //  실제 앱에서는 SELECT *, ALTER TABLE, DROP TABLE 등을 실행합니다.
    // ──────────────────────────────────────────────────────────────
    QObject::connect(treeBrowser, &DBExplorerTreeBrowser::contextMenuRequested,
        [&window, treeBrowser](DBExplorerTreeNode* node, const QPoint& globalPos) {
            if (!node) return;
            QString nodeName = treeBrowser->nodeText(node);
            // 테이블 노드에만 컨텍스트 메뉴 표시
            if (node->parentItem() && treeBrowser->nodeText(node->parentItem()) == "Tables") {
                QMenu menu;
                menu.addAction(QString("SELECT * FROM %1").arg(nodeName), [&window, nodeName]() {
                    DBExplorerNotification::info(&window,
                        QString("SELECT * FROM %1 실행됨").arg(nodeName));
                });
                menu.addSeparator();
                menu.addAction(QString("Describe %1").arg(nodeName), [&window, nodeName]() {
                    DBExplorerNotification::info(&window,
                        QString("DESCRIBE %1 — 구조 조회").arg(nodeName));
                });
                menu.addAction(QString("DROP TABLE %1").arg(nodeName), [&window, nodeName]() {
                    DBExplorerNotification::warning(&window,
                        QString("DROP TABLE %1 — 위험한 작업입니다!").arg(nodeName));
                });
                menu.exec(globalPos);
            }
        });

    treeBrowser->expandNode(db1);
    treeBrowser->expandNode(tables);

    // 왼쪽 패널로 추가 (DBExplorerMainWindow가 QDockWidget으로 래핑)
    window.addLeftPanel("Schema Browser", treeBrowser);

    // ══════════════════════════════════════════════════════════════
    //  [A-2] 왼쪽 아래: PropertyGrid (자동으로 세로 분할됨)
    // ══════════════════════════════════════════════════════════════

    // ──────────────────────────────────────────────────────────────
    // [포인트 6] DBExplorerPropertyGrid — 속성 편집기입니다.
    //  addCategory()로 카테고리를 만들고, addProperty()로 속성을 추가합니다.
    //  다양한 에디터 타입: String, Integer, Boolean, Color, Enum
    // ──────────────────────────────────────────────────────────────
    auto* propGrid = new DBExplorerPropertyGrid();
    propGrid->addCategory("연결 정보");
    propGrid->addProperty("연결 정보", "호스트",     "localhost");
    propGrid->addProperty("연결 정보", "포트",       5432,       DBExplorerPropertyGrid::Integer);
    propGrid->addProperty("연결 정보", "비밀번호",   "password123", DBExplorerPropertyGrid::Password);
    propGrid->addProperty("연결 정보", "인증서 경로", "C:/keys/cert.pem", DBExplorerPropertyGrid::FilePath);
    propGrid->addProperty("연결 정보", "SSL",        true,       DBExplorerPropertyGrid::Boolean);
    propGrid->addProperty("연결 정보", "인코딩",     "UTF-8",    DBExplorerPropertyGrid::String);

    propGrid->addCategory("테이블 정보");
    propGrid->addProperty("테이블 정보", "테이블명",  "employees");
    propGrid->addProperty("테이블 정보", "레코드 수", 10,         DBExplorerPropertyGrid::Integer);
    propGrid->addProperty("테이블 정보", "읽기 전용", false,      DBExplorerPropertyGrid::Boolean);

    // 속성 변경 시그널 처리
    QObject::connect(propGrid, &DBExplorerPropertyGrid::propertyChanged,
        [](const QString& cat, const QString& name, const QVariant& val) {
            qDebug() << "[Property Changed]" << cat << name << "=" << val;
        });

    window.addLeftPanel("Properties", propGrid);

    // ══════════════════════════════════════════════════════════════
    //  [B] 중앙 영역: 탭으로 구성된 여러 뷰
    // ══════════════════════════════════════════════════════════════

    // ── 탭 1: SQL Editor ─────────────────────────────────────────

    // ──────────────────────────────────────────────────────────────
    // [포인트 7] DBExplorerEditor — SQL 에디터입니다.
    //  setSyntaxMode()로 구문 강조 언어를 설정합니다.
    //  setCompletionWords()로 자동완성 단어를 등록합니다.
    //  DBExplorerPanel에 넣어서 툴바와 함께 사용합니다.
    // ──────────────────────────────────────────────────────────────
    auto* editorPanel = new DBExplorerPanel();
    editorPanel->setTitle("SQL Editor");

    auto* editor = new DBExplorerEditor();
    editor->setSyntaxMode(DBExplorerEditor::SQL);
    editor->setCompletionWords({"SELECT", "FROM", "WHERE", "INSERT", "UPDATE", "DELETE",
                                 "CREATE", "TABLE", "ALTER", "DROP", "JOIN", "LEFT",
                                 "RIGHT", "INNER", "ON", "GROUP", "BY", "ORDER",
                                 "employees", "orders", "products", "id", "name",
                                 "email", "salary", "dept", "order_date", "amount"});
    editor->setText(
        "-- DBExplorerUI SQL Editor 예제\n"
        "-- Ctrl+Space로 자동완성, Ctrl+F로 검색, F5로 실행\n\n"
        "SELECT e.name, e.email, e.dept, e.salary\n"
        "FROM employees e\n"
        "WHERE e.salary > 5000\n"
        "ORDER BY e.salary DESC;\n\n"
        "-- 부서별 평균 급여\n"
        "SELECT dept, AVG(salary) as avg_salary\n"
        "FROM employees\n"
        "GROUP BY dept\n"
        "ORDER BY avg_salary DESC;"
    );

    editorPanel->setCentralWidget(editor);
    int sqlTabIndex = window.addCenterTab("SQL Query", editorPanel);

    // ──────────────────────────────────────────────────────────────
    // [포인트 7-1] 수정 표시 — 에디터 내용이 변경되면 탭 제목에 * 추가
    //  modificationChanged 시그널로 탭 제목을 업데이트합니다.
    // ──────────────────────────────────────────────────────────────
    QObject::connect(editor, &DBExplorerEditor::modificationChanged,
        [&window, sqlTabIndex](bool modified) {
            QString title = modified ? "SQL Query *" : "SQL Query";
            window.centerTabs()->setTabLabel(sqlTabIndex, title);
        });

    // ──────────────────────────────────────────────────────────────
    // [포인트 7-2] 커서 위치 → 상태바 실시간 업데이트
    //  cursorPositionChanged 시그널로 Ln X, Col Y를 업데이트합니다.
    // ──────────────────────────────────────────────────────────────
    QObject::connect(editor, &DBExplorerEditor::cursorPositionChanged,
        [&window](int line, int col) {
            window.statusBar()->setCursorPosition(line, col);
        });

    // ── 탭 2: Data Grid ──────────────────────────────────────────

    // ──────────────────────────────────────────────────────────────
    // [포인트 8] DBExplorerGrid — 데이터를 표 형태로 보여줍니다.
    //  loadFromModel()로 데이터를 로드합니다.
    //  정렬, 필터, CSV/Excel 내보내기 기능이 내장되어 있습니다.
    //  MFC의 CListCtrl 또는 그리드 컨트롤을 대체합니다.
    // ──────────────────────────────────────────────────────────────
    auto* gridPanel = new DBExplorerPanel();
    gridPanel->setTitle("Query Results");

    auto* grid = new DBExplorerGrid();
    auto* model = createEmployeeModel(grid);
    grid->loadFromModel(model, "employees 조회 결과");
    grid->setShowToolbar(true);

    // ──────────────────────────────────────────────────────────────
    // [포인트 8-1] 그리드 행 클릭 → 속성 패널 업데이트
    //  cellClicked 시그널로 PropertyGrid를 동적으로 업데이트합니다.
    // ──────────────────────────────────────────────────────────────
    QObject::connect(grid, &DBExplorerGrid::cellClicked,
        [propGrid, grid](int row, int col) {
            Q_UNUSED(col);
            propGrid->setPropertyValue("테이블 정보", "테이블명",
                QString("employees (row %1)").arg(row + 1));
            // 선택된 행의 이름을 표시
            QString name = grid->cellValue(row, 1);
            if (!name.isEmpty())
                propGrid->setPropertyValue("테이블 정보", "레코드 수", row + 1);
        });

    // ──────────────────────────────────────────────────────────────
    // [포인트 8-2] 셀 더블클릭 → JSON/Hex 뷰어에서 상세 보기
    //  cellDoubleClicked 시그널로 셀 데이터를 다른 뷰어에 표시합니다.
    // ──────────────────────────────────────────────────────────────
    // (아래에서 jsonViewer, hexViewer 생성 후 연결)

    gridPanel->setCentralWidget(grid);
    window.addCenterTab("Grid", gridPanel);

    // ── 탭 3: Chart ──────────────────────────────────────────────

    // ──────────────────────────────────────────────────────────────
    // [포인트 9] DBExplorerChart — 데이터를 차트로 시각화합니다.
    //  setData()로 데이터를 넣고, setChartType()으로 종류를 바꿉니다.
    //  Bar, HorizontalBar, Line, Area, Pie, Donut, Scatter 7가지 타입.
    // ──────────────────────────────────────────────────────────────
    auto* chart = new DBExplorerChart();
    chart->setTitle("부서별 평균 급여");
    chart->setChartType(DBExplorerChart::Bar);
    chart->setData({
        {"개발팀", 5960}, {"디자인팀", 4800}, {"기획팀", 4750},
        {"인사팀", 4200}, {"마케팅팀", 4900}
    });
    chart->setShowValues(true);
    chart->setShowGrid(true);
    chart->setShowLegend(true);
    chart->setAnimated(true);  // 차트 전환 시 애니메이션 효과
    chart->setShowToolbar(false);  // Panel 툴바를 사용하므로 내장 툴바 숨김

    // 차트를 DBExplorerPanel로 감싸고, 차트 타입 콤보박스를 패널 툴바에 배치
    auto* chartPanel = new DBExplorerPanel();
    chartPanel->setTitle("Chart");
    chartPanel->setCentralWidget(chart);
    auto* chartCombo = chartPanel->toolbar()->addComboBox(
        {"Bar Chart", "H-Bar Chart", "Line Chart", "Area Chart",
         "Pie Chart", "Donut Chart", "Scatter"}, 0);
    QObject::connect(chartCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
        [chart](int idx) {
            DBExplorerChart::ChartType types[] = {
                DBExplorerChart::Bar, DBExplorerChart::HorizontalBar,
                DBExplorerChart::Line, DBExplorerChart::Area,
                DBExplorerChart::Pie, DBExplorerChart::Donut,
                DBExplorerChart::Scatter
            };
            if (idx >= 0 && idx < 7) chart->setChartType(types[idx]);
        });
    chartPanel->toolbar()->addAction("Copy", [chart]() { chart->copyToClipboard(); });
    chartPanel->toolbar()->addAction("Save", [chart]() { chart->exportToImage({}); });
    window.addCenterTab("Chart", chartPanel);

    // ── 탭 4: JSON Viewer ────────────────────────────────────────

    // ──────────────────────────────────────────────────────────────
    // [포인트 10] DBExplorerJsonViewer — JSON 데이터를 트리 형태로 표시합니다.
    //  setJson()으로 JSON 문자열이나 QJsonDocument를 넣으면 됩니다.
    //  타입별 색상 구분, 검색 필터 지원.
    // ──────────────────────────────────────────────────────────────
    auto* jsonViewer = new DBExplorerJsonViewer();
    jsonViewer->setShowTypes(true);
    jsonViewer->setJson(R"({
        "database": {
            "host": "localhost",
            "port": 5432,
            "name": "SampleDB",
            "ssl": true,
            "encoding": "UTF-8",
            "tables": [
                {
                    "name": "employees",
                    "columns": ["id", "name", "email", "dept", "salary"],
                    "rows": 10,
                    "schema": "public"
                },
                {
                    "name": "orders",
                    "columns": ["order_id", "customer_id", "amount"],
                    "rows": 1250,
                    "schema": "public"
                }
            ],
            "tables_count": 5,
            "version": "14.2"
        }
    })");
    window.addCenterTab("JSON", jsonViewer);

    // ── 탭 5: Hex Viewer ─────────────────────────────────────────

    // ──────────────────────────────────────────────────────────────
    // [포인트 11] DBExplorerHexViewer — 바이너리 데이터를 16진수로 표시합니다.
    //  BLOB 데이터 미리보기에 사용합니다.
    //  방향키로 이동, 0-9/A-F 키로 인라인 편집 가능.
    // ──────────────────────────────────────────────────────────────
    auto* hexViewer = new DBExplorerHexViewer();
    QByteArray sampleBytes;
    for (int i = 0; i < 256; ++i)
        sampleBytes.append(static_cast<char>(i % 256));
    hexViewer->setData(sampleBytes);
    hexViewer->setReadOnly(false);  // 인라인 편집 활성화
    hexViewer->setShowToolbar(true);  // Copy Hex / Copy Text / Save 버튼 표시
    window.addCenterTab("Hex", hexViewer);

    // ──────────────────────────────────────────────────────────────
    // [포인트 8-2 연결] 그리드 셀 더블클릭 → JSON Viewer에 행 데이터 표시
    // ──────────────────────────────────────────────────────────────
    QObject::connect(grid, &DBExplorerGrid::cellDoubleClicked,
        [grid, jsonViewer, &window](int row, int col) {
            Q_UNUSED(col);
            // 선택된 행을 JSON 오브젝트로 변환
            QJsonObject rowObj;
            for (int c = 0; c < grid->columnCount(); ++c) {
                // 헤더 이름을 키로 사용
                QString header = grid->cellValue(-1, c); // 대체: 고정 헤더
                QString value = grid->cellValue(row, c);
                rowObj[QString("col_%1").arg(c)] = value;
            }
            rowObj["ID"] = grid->cellValue(row, 0);
            rowObj["이름"] = grid->cellValue(row, 1);
            rowObj["이메일"] = grid->cellValue(row, 2);
            rowObj["부서"] = grid->cellValue(row, 3);
            rowObj["급여"] = grid->cellValue(row, 4);
            rowObj["입사일"] = grid->cellValue(row, 5);
            jsonViewer->setJson(QJsonDocument(rowObj));
            DBExplorerNotification::info(&window,
                QString("Row %1 데이터를 JSON 뷰어에 표시했습니다").arg(row + 1));
        });

    // ── 탭 6: Schema Diff ────────────────────────────────────────

    // ──────────────────────────────────────────────────────────────
    // [포인트 12] DBExplorerCodeDiff — 두 텍스트를 비교합니다.
    //  LCS(Longest Common Subsequence) 알고리즘으로 정확한 diff를 계산합니다.
    //  삭제/추가/동일 라인을 색상으로 구분합니다.
    // ──────────────────────────────────────────────────────────────
    auto* codeDiff = new DBExplorerCodeDiff();
    codeDiff->setLeftText(
        "CREATE TABLE employees (\n"
        "    id INT PRIMARY KEY,\n"
        "    name VARCHAR(100),\n"
        "    email VARCHAR(200),\n"
        "    salary INT,\n"
        "    created_at TIMESTAMP\n"
        ");",
        "v1.0 (Before)"
    );
    codeDiff->setRightText(
        "CREATE TABLE employees (\n"
        "    id BIGINT PRIMARY KEY,\n"
        "    name VARCHAR(200),\n"
        "    email VARCHAR(200) UNIQUE,\n"
        "    department VARCHAR(50),\n"
        "    salary DECIMAL(10,2),\n"
        "    created_at TIMESTAMP DEFAULT NOW(),\n"
        "    updated_at TIMESTAMP\n"
        ");",
        "v2.0 (After)"
    );
    codeDiff->computeDiff();
    window.addCenterTab("Schema Diff", codeDiff);

    // ── 탭 7: ER Diagram ─────────────────────────────────────────

    // ──────────────────────────────────────────────────────────────
    // [포인트 13] DBExplorerERDiagram — 테이블 관계를 시각적으로 표시합니다.
    //  addTable()로 테이블을 추가하고, addRelationship()으로 관계를 설정합니다.
    //  관계선에 1:N 라벨과 화살표 마커가 자동으로 표시됩니다.
    // ──────────────────────────────────────────────────────────────
    auto* erDiagram = new DBExplorerERDiagram();

    // ERDiagram은 Table 구조체를 사용합니다.
    DBExplorerERDiagram::Table empTable;
    empTable.name = "employees";
    empTable.columns = {
        {"id",    "INT",     true,  false, false},
        {"name",  "VARCHAR", false, false, true},
        {"email", "VARCHAR", false, false, true},
        {"dept",  "VARCHAR", false, false, true},
        {"salary","INT",     false, false, true}
    };
    erDiagram->addTable(empTable);

    DBExplorerERDiagram::Table orderTable;
    orderTable.name = "orders";
    orderTable.columns = {
        {"order_id",    "INT",     true,  false, false},
        {"customer_id", "INT",     false, true,  false},
        {"employee_id", "INT",     false, true,  false},
        {"amount",      "DECIMAL", false, false, true},
        {"order_date",  "DATE",    false, false, true}
    };
    erDiagram->addTable(orderTable);

    DBExplorerERDiagram::Table prodTable;
    prodTable.name = "products";
    prodTable.columns = {
        {"product_id", "INT",     true,  false, false},
        {"name",       "VARCHAR", false, false, true},
        {"price",      "DECIMAL", false, false, true},
        {"category",   "VARCHAR", false, false, true}
    };
    erDiagram->addTable(prodTable);

    // 관계 추가 — Relationship 구조체 사용
    DBExplorerERDiagram::Relationship rel1;
    rel1.fromTable = "employees"; rel1.toTable = "orders"; rel1.type = "1:N";
    erDiagram->addRelationship(rel1);

    DBExplorerERDiagram::Relationship rel2;
    rel2.fromTable = "orders"; rel2.toTable = "products"; rel2.type = "N:M";
    erDiagram->addRelationship(rel2);

    erDiagram->autoLayout();
    window.addCenterTab("ER Diagram", erDiagram);

    // ── 탭 8: Image Viewer ───────────────────────────────────────

    // ──────────────────────────────────────────────────────────────
    // [포인트 14] DBExplorerImageViewer — 이미지 미리보기입니다.
    //  BLOB 이미지 데이터를 표시할 때 사용합니다.
    //  줌/팬, 회전, 반전, 1:1 보기, 클립보드 복사 지원.
    // ──────────────────────────────────────────────────────────────
    auto* imageViewer = new DBExplorerImageViewer();
    // 앱 아이콘을 실제 이미지로 표시 (Qt 리소스에서 로드)
    QImage appIconImg(":/app_icon.png");
    if (!appIconImg.isNull()) {
        imageViewer->setImage(appIconImg);
    } else {
        // 폴백: 그라데이션 이미지 생성
        QImage sampleImg(400, 300, QImage::Format_RGB32);
        for (int y = 0; y < 300; ++y)
            for (int x = 0; x < 400; ++x)
                sampleImg.setPixel(x, y, qRgb(x * 255 / 400, y * 255 / 300, 128));
        imageViewer->setImage(sampleImg);
    }
    window.addCenterTab("Image", imageViewer);

    // ── 탭 9: Breadcrumb ──────────────────────────────────────────

    // ──────────────────────────────────────────────────────────────
    // [포인트 24] DBExplorerBreadcrumb — 경로 탐색 표시줄입니다.
    //  addSegment()로 계층 경로를 추가합니다.
    //  segmentClicked 시그널로 클릭된 세그먼트를 알 수 있습니다.
    //  DB > Schema > Table > Column 등의 계층 구조를 표시합니다.
    // ──────────────────────────────────────────────────────────────
    auto* breadcrumbPanel = new DBExplorerPanel();
    breadcrumbPanel->setTitle("Breadcrumb Navigation");

    auto* breadcrumb = new DBExplorerBreadcrumb();
    breadcrumb->addSegment("SampleDB", QVariant("SampleDB"));
    breadcrumb->addSegment("public", QVariant("public"));
    breadcrumb->addSegment("employees", QVariant("employees"));
    breadcrumb->addSegment("salary", QVariant("salary"));

    QObject::connect(breadcrumb, &DBExplorerBreadcrumb::segmentClicked,
        [&window](int index, const QVariant& data) {
            DBExplorerNotification::info(&window,
                QString("세그먼트 클릭: [%1] %2").arg(index).arg(data.toString()));
        });

    breadcrumbPanel->setCentralWidget(breadcrumb);
    window.addCenterTab("Breadcrumb", breadcrumbPanel);

    // ── 탭 10: Badges ─────────────────────────────────────────────

    // ──────────────────────────────────────────────────────────────
    // [포인트 25] DBExplorerBadge — 인라인 태그/배지 위젯입니다.
    //  setText()로 텍스트를 설정하고, setType()으로 색상 타입을 지정합니다.
    //  Success, Warning, Error, Info, Primary 5가지 사전 정의 타입.
    //  커스텀 색상은 setCustomColor(bg, fg)로 설정합니다.
    // ──────────────────────────────────────────────────────────────
    auto* badgePanel = new DBExplorerPanel();
    badgePanel->setTitle("배지 컬렉션");

    auto* badgeContainer = new QWidget();
    auto* badgeMainLayout = new QVBoxLayout(badgeContainer);

    // 배지 행 1: 기본 타입들
    auto* badgeRow1 = new QWidget();
    auto* badgeLayout1 = new QHBoxLayout(badgeRow1);
    badgeLayout1->setContentsMargins(8, 4, 8, 4);
    badgeLayout1->setSpacing(12);

    auto* badgeSuccess = new DBExplorerBadge();
    badgeSuccess->setText("연결됨");
    badgeSuccess->setType(DBExplorerBadge::Success);

    auto* badgeWarning = new DBExplorerBadge();
    badgeWarning->setText("대기 중");
    badgeWarning->setType(DBExplorerBadge::Warning);

    auto* badgeError = new DBExplorerBadge();
    badgeError->setText("실패");
    badgeError->setType(DBExplorerBadge::Error);

    auto* badgeInfo = new DBExplorerBadge();
    badgeInfo->setText("v14.2");
    badgeInfo->setType(DBExplorerBadge::Info);

    auto* badgePrimary = new DBExplorerBadge();
    badgePrimary->setText("Oracle");
    badgePrimary->setType(DBExplorerBadge::Primary);

    badgeLayout1->addWidget(badgeSuccess);
    badgeLayout1->addWidget(badgeWarning);
    badgeLayout1->addWidget(badgeError);
    badgeLayout1->addWidget(badgeInfo);
    badgeLayout1->addWidget(badgePrimary);
    badgeLayout1->addStretch();

    badgeMainLayout->addWidget(badgeRow1);
    badgeMainLayout->addStretch();

    badgePanel->setCentralWidget(badgeContainer);
    window.addCenterTab("Badges", badgePanel);

    // ── 탭 11: Collapsible ────────────────────────────────────────

    // ──────────────────────────────────────────────────────────────
    // [포인트 26] DBExplorerCollapsibleSection — 확장/축소 가능한 섹션입니다.
    //  setTitle()로 제목을 설정하고, setContentWidget()로 내용을 넣습니다.
    //  setExpanded()/toggle()로 상태를 제어합니다.
    //  300ms QPropertyAnimation으로 부드러운 애니메이션 효과.
    // ──────────────────────────────────────────────────────────────
    auto* collapsibleContainer = new QWidget();
    auto* collapsibleLayout = new QVBoxLayout(collapsibleContainer);
    collapsibleLayout->setContentsMargins(0, 0, 0, 0);
    collapsibleLayout->setSpacing(2);

    // 섹션 1: 연결 정보 — DBExplorerFormWidget 사용
    auto* section1 = new DBExplorerCollapsibleSection("연결 정보");
    auto* connForm = new DBExplorerFormWidget();
    connForm->addLineEdit("host", "호스트:", "호스트명 또는 IP", "localhost");
    connForm->addSpinBox("port", "포트:", 1, 65535, 5432);
    connForm->addLineEdit("user", "사용자:", "사용자명", "admin");
    section1->setContentWidget(connForm);
    section1->setExpanded(true);

    // 섹션 2: 쿼리 옵션 — 체크박스 사용
    auto* section2 = new DBExplorerCollapsibleSection("쿼리 옵션");
    auto* optWidget = new QWidget();
    auto* optLayout = new QVBoxLayout(optWidget);
    optLayout->setContentsMargins(12, 8, 12, 8);
    auto* chkAutoCommit = new QCheckBox("Auto-commit");
    chkAutoCommit->setChecked(true);
    auto* chkFetchLimit = new QCheckBox("Fetch limit (1000 rows)");
    chkFetchLimit->setChecked(false);
    optLayout->addWidget(chkAutoCommit);
    optLayout->addWidget(chkFetchLimit);
    section2->setContentWidget(optWidget);
    section2->setExpanded(true);

    // 섹션 3: 통계 — QLabel 사용
    auto* section3 = new DBExplorerCollapsibleSection("통계");
    auto* statsLabel = new QLabel(
        "총 쿼리 수: 1,284\n"
        "평균 실행 시간: 42ms\n"
        "최대 실행 시간: 1,203ms\n"
        "캐시 히트율: 87.3%\n"
        "활성 연결 수: 5 / 20");
    statsLabel->setContentsMargins(12, 8, 12, 8);
    section3->setContentWidget(statsLabel);
    section3->setExpanded(false);

    collapsibleLayout->addWidget(section1);
    collapsibleLayout->addWidget(section2);
    collapsibleLayout->addWidget(section3);
    collapsibleLayout->addStretch();

    window.addCenterTab("Collapsible", collapsibleContainer);

    // ── 탭 12: Filter Builder ─────────────────────────────────────

    // ──────────────────────────────────────────────────────────────
    // [포인트 27] DBExplorerFilterBuilder — SQL WHERE 절 시각적 빌더입니다.
    //  setColumns()로 컬럼 목록을 설정합니다.
    //  addCondition()으로 조건 행을 추가합니다.
    //  toWhereClause()로 SQL WHERE 절 문자열을 생성합니다.
    //  filterChanged() 시그널로 조건 변경을 감지합니다.
    // ──────────────────────────────────────────────────────────────
    auto* filterBuilder = new DBExplorerFilterBuilder();
    filterBuilder->setColumns({"id", "name", "email", "dept", "salary", "hire_date"});
    filterBuilder->addCondition();
    filterBuilder->addCondition();

    auto* whereLabel = new QLabel("WHERE 절이 여기에 표시됩니다...");
    whereLabel->setWordWrap(true);
    whereLabel->setContentsMargins(12, 8, 12, 8);
    whereLabel->setStyleSheet("font-family: 'Consolas', monospace; font-size: 13px;");

    QObject::connect(filterBuilder, &DBExplorerFilterBuilder::filterChanged,
        [filterBuilder, whereLabel]() {
            QString clause = filterBuilder->toWhereClause();
            if (clause.isEmpty()) {
                whereLabel->setText("(조건 없음)");
            } else {
                whereLabel->setText(QString("WHERE %1").arg(clause));
            }
        });

    auto* filterSplitter = new DBExplorerSplitter(Qt::Vertical);
    filterSplitter->addWidget(filterBuilder);
    filterSplitter->addWidget(whereLabel);
    filterSplitter->setSizes({300, 100});

    window.addCenterTab("Filter Builder", filterSplitter);

    // ══════════════════════════════════════════════════════════════
    //  [C] 하단 패널: 로그, 터미널
    // ══════════════════════════════════════════════════════════════

    // ── 로그 뷰 ──────────────────────────────────────────────────

    // ──────────────────────────────────────────────────────────────
    // [포인트 15] DBExplorerLogView — 로그를 레벨별로 표시합니다.
    //  info(), warning(), error(), sql() 등으로 로그를 추가합니다.
    //  레벨별 색상 코딩, 필터, 파일 저장 기능.
    // ──────────────────────────────────────────────────────────────
    auto* logView = new DBExplorerLogView();
    logView->info("DBExplorerUI Sample 시작됨");
    logView->info("테마: Dark Mode 적용");
    logView->sql("SELECT * FROM employees WHERE salary > 5000");
    logView->info("쿼리 실행 완료: 10 rows, 15ms");
    logView->warning("인덱스가 없는 컬럼에 WHERE 조건 사용됨");
    logView->sql("CREATE INDEX idx_salary ON employees(salary)");
    logView->info("인덱스 생성 완료");
    logView->error("연결 시간 초과: 재시도 중...");
    logView->info("재연결 성공");
    window.addBottomPanel("Log", logView);

    // ── 터미널 ───────────────────────────────────────────────────

    // ──────────────────────────────────────────────────────────────
    // [포인트 16] DBExplorerTerminal — 명령어 입력/출력 콘솔입니다.
    //  inputSubmitted 시그널로 사용자 입력을 받습니다.
    //  appendAnsi()로 ANSI 색상이 적용된 출력을 표시합니다.
    //  (예: \x1B[32m 은 녹색, \x1B[31m 은 빨간색)
    // ──────────────────────────────────────────────────────────────
    auto* terminal = new DBExplorerTerminal();
    terminal->setPrompt("sql> ");
    terminal->appendLine("DBExplorerUI Terminal v1.0");
    terminal->appendLine("Type SQL commands or 'help' for available commands.");
    terminal->appendAnsi("\x1B[32m[OK]\x1B[0m 연결 성공: localhost:5432/SampleDB");
    terminal->appendLine("");

    // ──────────────────────────────────────────────────────────────
    // [포인트 16-1] 터미널 명령어 처리 확장
    //  help, \dt, \d TABLE, \timing, SELECT 등을 처리합니다.
    // ──────────────────────────────────────────────────────────────
    QObject::connect(terminal, &DBExplorerTerminal::inputSubmitted,
        [terminal, logView, grid, &window](const QString& cmd) {
            logView->sql(cmd);
            QString lower = cmd.toLower().trimmed();

            if (lower == "help") {
                terminal->appendAnsi("\x1B[33m사용 가능한 명령:\x1B[0m");
                terminal->appendAnsi("  \x1B[36m\\dt\x1B[0m         - 테이블 목록");
                terminal->appendAnsi("  \x1B[36m\\d TABLE\x1B[0m    - 테이블 구조");
                terminal->appendAnsi("  \x1B[36m\\timing\x1B[0m     - 실행 시간 표시 토글");
                terminal->appendAnsi("  \x1B[36mSELECT ...\x1B[0m  - SQL 쿼리 실행");
                terminal->appendAnsi("  \x1B[36mclear\x1B[0m        - 화면 지우기");
                terminal->appendAnsi("  \x1B[36m\\q\x1B[0m          - 종료");
            } else if (lower == "\\dt") {
                terminal->appendLine(" Schema |    Name      | Type  | Rows");
                terminal->appendLine("--------+--------------+-------+------");
                terminal->appendLine(" public | employees    | table |   10");
                terminal->appendLine(" public | orders       | table |    8");
                terminal->appendLine(" public | products     | table |    7");
                terminal->appendAnsi(QString("\x1B[32m(3 rows)\x1B[0m"));
            } else if (lower.startsWith("\\d ")) {
                QString tableName = cmd.mid(3).trimmed();
                if (tableName.toLower() == "employees") {
                    terminal->appendLine(QString(" Table \"%1\"").arg(tableName));
                    terminal->appendLine(" Column  |   Type    | Nullable | Key");
                    terminal->appendLine("---------+-----------+----------+-----");
                    terminal->appendLine(" id      | INT       | NOT NULL | PK");
                    terminal->appendLine(" name    | VARCHAR   | NOT NULL |");
                    terminal->appendLine(" email   | VARCHAR   | NOT NULL |");
                    terminal->appendLine(" dept    | VARCHAR   | NULL     |");
                    terminal->appendLine(" salary  | INT       | NULL     |");
                } else {
                    terminal->appendAnsi(QString("\x1B[31m[ERROR]\x1B[0m 테이블 '%1' 을(를) 찾을 수 없습니다").arg(tableName));
                }
            } else if (lower == "clear") {
                terminal->clear();
            } else if (lower == "\\q") {
                terminal->appendAnsi("\x1B[33m종료하려면 File > Exit (Ctrl+Q)를 사용하세요\x1B[0m");
            } else if (lower.startsWith("select")) {
                int elapsed = QRandomGenerator::global()->bounded(5, 105);
                int rows = 0;
                auto* resultModel = simulateQuery(cmd, grid, rows);
                grid->loadFromModel(resultModel, cmd.left(50));
                terminal->appendAnsi(
                    QString("\x1B[32m[OK]\x1B[0m %1 rows returned (%2 ms)").arg(rows).arg(elapsed));
                logView->info(QString("쿼리 완료: %1 rows, %2ms").arg(rows).arg(elapsed));
                window.statusBar()->setRowCount(rows);
            } else {
                int elapsed = QRandomGenerator::global()->bounded(5, 105);
                terminal->appendAnsi(
                    QString("\x1B[32m[OK]\x1B[0m 쿼리 실행 완료 (%1 ms)").arg(elapsed));
            }
        });
    window.addBottomPanel("Terminal", terminal);

    // ══════════════════════════════════════════════════════════════
    //  [D] 메뉴 구성
    // ══════════════════════════════════════════════════════════════

    // ──────────────────────────────────────────────────────────────
    // [포인트 17] DBExplorerMainWindow::addMenu() — 메뉴를 추가합니다.
    //  DBExplorerMenu를 반환하며, addItem()으로 메뉴 항목을 추가합니다.
    //  addItem(text, shortcut, callback) 또는 addItem(text, callback).
    //  DBExplorerMenuBar/DBExplorerMenu가 QMenuBar/QMenu를 래핑합니다.
    // ──────────────────────────────────────────────────────────────
    auto* fileMenu = window.addMenu("&File");
    fileMenu->addItem("New Query", "Ctrl+N", [&window]() {
        auto* newEditor = new DBExplorerEditor();
        newEditor->setSyntaxMode(DBExplorerEditor::SQL);
        newEditor->setCompletionWords({"SELECT", "FROM", "WHERE", "INSERT", "UPDATE", "DELETE",
                                        "employees", "orders", "products"});
        int idx = window.addCenterTab("New Query", newEditor);
        // 수정 표시 연결
        QObject::connect(newEditor, &DBExplorerEditor::modificationChanged,
            [&window, idx](bool modified) {
                QString title = modified ? "New Query *" : "New Query";
                window.centerTabs()->setTabLabel(idx, title);
            });
        // 커서 위치 연결
        QObject::connect(newEditor, &DBExplorerEditor::cursorPositionChanged,
            [&window](int line, int col) {
                window.statusBar()->setCursorPosition(line, col);
            });
        window.centerTabs()->setActiveTab(idx);
    });
    fileMenu->addSeparator();
    fileMenu->addItem("Exit", "Ctrl+Q", [&app]() { app.quit(); });

    auto* viewMenu = window.addMenu("&View");
    viewMenu->addItem("Dark Theme", [&window]() {
        window.setTheme(DBExplorerTheme::Dark);
        DBExplorerNotification::info(&window, "Dark 테마 적용됨");
    });
    viewMenu->addItem("Light Theme", [&window]() {
        window.setTheme(DBExplorerTheme::Light);
        DBExplorerNotification::info(&window, "Light 테마 적용됨");
    });

    auto* toolsMenu = window.addMenu("&Tools");
    toolsMenu->addItem("알림 테스트 (Success)", [&window]() {
        DBExplorerNotification::success(&window, "성공 알림입니다!");
    });
    toolsMenu->addItem("알림 테스트 (Warning)", [&window]() {
        DBExplorerNotification::warning(&window, "경고 알림입니다!");
    });
    toolsMenu->addItem("알림 테스트 (Error)", [&window]() {
        DBExplorerNotification::error(&window, "오류 알림입니다!");
    });
    toolsMenu->addSeparator();

    // ──────────────────────────────────────────────────────────────
    // [포인트 17-1] DBExplorerMessageBox — 테마 호환 메시지 대화상자.
    //  QMessageBox를 대체하며, DBExplorerTheme의 Dark/Light를 100% 준수합니다.
    //  information(), question(), warning(), critical() 4종류.
    // ──────────────────────────────────────────────────────────────
    toolsMenu->addItem("메시지 대화상자 테스트", [&window]() {
        // information
        DBExplorerMessageBox::information(&window, "알림",
            "DBExplorerMessageBox는 QMessageBox를 대체합니다.\n"
            "테마가 완벽하게 적용됩니다.");

        // question (Yes/No)
        auto result = DBExplorerMessageBox::question(&window, "확인",
            "이 대화상자는 DBExplorerTheme를 사용합니다.\n"
            "계속하시겠습니까?",
            DBExplorerMessageBox::StandardButtons(DBExplorerMessageBox::Yes | DBExplorerMessageBox::No));
        if (result == DBExplorerMessageBox::Yes) {
            DBExplorerNotification::success(&window, "'예'를 선택했습니다!");
        } else {
            DBExplorerNotification::info(&window, "'아니오'를 선택했습니다.");
        }
    });

    // ──────────────────────────────────────────────────────────────
    // [포인트 17-2] DBExplorerInputDialog — 테마 호환 텍스트 입력.
    //  QInputDialog::getText()를 대체합니다.
    // ──────────────────────────────────────────────────────────────
    toolsMenu->addItem("텍스트 입력 테스트", [&window, logView]() {
        bool ok;
        QString name = DBExplorerInputDialog::getText(
            &window, "이름 입력", "새 테이블 이름을 입력하세요:",
            QLineEdit::Normal, "my_table", &ok);
        if (ok && !name.isEmpty()) {
            logView->info(QString("입력된 이름: %1").arg(name));
            DBExplorerNotification::success(&window,
                QString("테이블 '%1' 생성됨 (시뮬레이션)").arg(name));
        }
    });

    // ──────────────────────────────────────────────────────────────
    // [포인트 17-3] DBExplorerDialog + DBExplorerFormWidget — 커스텀 대화상자.
    //  DBExplorerDialog는 QDialog를 래핑하여 테마를 자동 적용합니다.
    //  DBExplorerFormWidget은 폼 입력 위젯 세트를 제공합니다.
    //  ID 기반으로 값을 읽고 씁니다 (stringValue, intValue, boolValue).
    // ──────────────────────────────────────────────────────────────
    toolsMenu->addItem("연결 설정 대화상자", [&window, logView, propGrid]() {
        // DBExplorerDialog 상속 없이 인스턴스로 직접 사용
        auto* dlg = new DBExplorerDialog("데이터베이스 연결 설정", &window, 500, 420);

        // DBExplorerFormWidget으로 폼 구성
        auto* form = new DBExplorerFormWidget(dlg);
        form->setTitle("서버 설정");
        form->setDescription("데이터베이스 연결 정보를 입력하세요.");

        form->addComboBox("dbType", "데이터베이스:",
                          {"Oracle", "MySQL", "PostgreSQL", "SQL Server", "SQLite"}, 2);
        form->addLineEdit("host", "호스트:", "호스트명 또는 IP", "localhost");
        form->addSpinBox("port", "포트:", 1, 65535, 5432);
        form->addLineEdit("database", "데이터베이스:", "DB 이름", "SampleDB");
        form->addSeparator();
        form->addSectionHeader("인증");
        form->addLineEdit("user", "사용자:", "사용자명", "admin");
        form->addPasswordEdit("password", "비밀번호:", "비밀번호 입력");
        form->addCheckBox("savePassword", "비밀번호 저장", true);
        form->addSeparator();
        form->addSectionHeader("옵션");
        form->addCheckBox("autoCommit", "자동 커밋", true);
        form->addSpinBox("timeout", "연결 타임아웃 (초):", 1, 300, 30);

        dlg->setContentWidget(form);
        dlg->addOkCancelButtons("연결", "취소");

        if (dlg->exec() == QDialog::Accepted) {
            // ID 기반으로 값 읽기
            QString host = form->stringValue("host");
            int port = form->intValue("port");
            QString db = form->stringValue("database");
            QString user = form->stringValue("user");
            bool autoCommit = form->boolValue("autoCommit");

            logView->info(QString("연결 시도: %1@%2:%3/%4 (autoCommit=%5)")
                         .arg(user, host).arg(port).arg(db)
                         .arg(autoCommit ? "true" : "false"));

            // PropertyGrid에도 반영
            propGrid->setPropertyValue("연결 정보", "호스트", host);
            propGrid->setPropertyValue("연결 정보", "포트", port);

            DBExplorerNotification::success(&window,
                QString("%1:%2/%3 연결 성공 (시뮬레이션)").arg(host).arg(port).arg(db));
        }
        dlg->deleteLater();
    });

    toolsMenu->addSeparator();

    // ──────────────────────────────────────────────────────────────
    // [포인트 18] DBExplorerProgressDialog + DBExplorerWorker — 백그라운드 작업.
    //  DBExplorerProgressDialog는 팝업 모달 대화상자입니다.
    //  DBExplorerWorker::run()과 connectWorker()로 자동 연동됩니다.
    //  작업 완료 시 자동으로 닫힙니다.
    //  MFC의 AfxBeginThread + 프로그레스 다이얼로그 패턴을 대체합니다.
    // ──────────────────────────────────────────────────────────────
    toolsMenu->addItem("백그라운드 작업 테스트", [&window, logView]() {
        // 1. 팝업 프로그레스 대화상자 생성
        auto* dlg = new DBExplorerProgressDialog(&window, "대용량 데이터 처리", true);

        // 2. 백그라운드 스레드에서 작업 시작
        auto* worker = DBExplorerWorker::run(
            // 이 람다는 백그라운드 스레드에서 실행됩니다
            [](DBExplorerWorker* w) {
                for (int i = 0; i <= 100; ++i) {
                    if (w->isCancelled()) return;
                    w->reportProgress(i, 100,
                        QString("레코드 처리 중... (%1/100)").arg(i));
                    DBExplorerThread::sleep(30);  // 작업 시뮬레이션
                }
            },
            // 이 람다는 UI 스레드에서 실행됩니다 (완료 콜백)
            [logView, &window](bool success) {
                if (success) {
                    logView->info("백그라운드 작업 완료");
                    DBExplorerNotification::success(&window, "대용량 데이터 처리 완료!");
                } else {
                    logView->warning("백그라운드 작업 취소됨");
                }
            }
        );

        // 3. 대화상자와 Worker 자동 연결 (진행률, 완료, 취소 전부 자동)
        dlg->connectWorker(worker);

        // 4. 모달 표시 (작업 완료 시 자동 닫힘)
        dlg->exec();
        dlg->deleteLater();
    });

    toolsMenu->addSeparator();

    // ──────────────────────────────────────────────────────────────
    // [포인트 18-1] DBExplorerSearchDialog — 검색/치환 대화상자
    //  에디터와 연동하여 텍스트를 검색/치환합니다.
    //  Ctrl+F로도 열 수 있습니다 (DBExplorerEditor 내장).
    // ──────────────────────────────────────────────────────────────
    toolsMenu->addItem("검색/치환", "Ctrl+F", [&window, editor]() {
        auto* dlg = new DBExplorerSearchDialog(&window);
        // QWidget 기반이므로 독립 팝업 창으로 플래그를 설정해야 합니다.
        // Qt::Tool — 부모 창 위에 떠 있는 도구 창으로 표시
        dlg->setWindowFlags(Qt::Tool | Qt::FramelessWindowHint);
        dlg->setReplaceMode(true);  // 치환 모드 표시
        dlg->setFixedWidth(450);
        // 에디터에서 선택된 텍스트를 검색어로 설정
        QString sel = editor->selectedText();
        if (!sel.isEmpty()) dlg->setSearchText(sel);
        // 검색 시그널 → 에디터 연결
        QObject::connect(dlg, &DBExplorerSearchDialog::findNext,
            [editor](const DBExplorerSearchDialog::SearchOptions& opts) {
                editor->findText(opts.searchText, true, opts.caseSensitive);
            });
        QObject::connect(dlg, &DBExplorerSearchDialog::findPrevious,
            [editor](const DBExplorerSearchDialog::SearchOptions& opts) {
                editor->findText(opts.searchText, false, opts.caseSensitive);
            });
        QObject::connect(dlg, &DBExplorerSearchDialog::replaceOne,
            [editor](const DBExplorerSearchDialog::SearchOptions& opts) {
                editor->replaceText(opts.searchText, opts.replaceText, opts.caseSensitive);
            });
        QObject::connect(dlg, &DBExplorerSearchDialog::replaceAll,
            [editor, &window](const DBExplorerSearchDialog::SearchOptions& opts) {
                editor->replaceAllText(opts.searchText, opts.replaceText, opts.caseSensitive);
                DBExplorerNotification::info(&window, "모두 치환 완료");
            });
        QObject::connect(dlg, &DBExplorerSearchDialog::closeRequested,
            [dlg]() { dlg->close(); dlg->deleteLater(); });
        // 윈도우 우측 상단에 위치시키기 (VS Code 스타일)
        QPoint topRight = window.mapToGlobal(window.rect().topRight());
        dlg->move(topRight.x() - dlg->width() - 30, topRight.y() + 80);
        dlg->show();
    });
    // ══════════════════════════════════════════════════════════════
    //  [E] 메인 툴바
    // ══════════════════════════════════════════════════════════════

    // ──────────────────────────────────────────────────────────────
    // [포인트 19] DBExplorerToolBar — 메인 툴바에 버튼을 추가합니다.
    //  addButton(), addToggleButton(), addComboBox(), addSpacer() 등.
    // ──────────────────────────────────────────────────────────────
    auto* toolbar = new DBExplorerToolBar("Main", &window);
    window.addToolBar(toolbar);
    toolbar->addAction("New", [&window]() {
        auto* e = new DBExplorerEditor();
        e->setSyntaxMode(DBExplorerEditor::SQL);
        window.addCenterTab("New Query", e);
    });

    // ──────────────────────────────────────────────────────────────
    // [포인트 19-1] SQL 실행 버튼 — 에디터의 SQL을 파싱하여 Grid에 결과 표시
    //  실제 앱에서는 DB 서버로 쿼리를 보내고 결과를 받습니다.
    // ──────────────────────────────────────────────────────────────
    toolbar->addAction("Run", [editor, grid, logView, &window]() {
        // 에디터에서 현재 커서 위치의 SQL문 가져오기
        QString sql = DBExplorerQueryUtils::textAtCursor(editor->text(), editor->cursorPosition(), ";");
        if (sql.trimmed().isEmpty()) sql = editor->text();

        logView->sql(sql.left(200));
        int elapsed = QRandomGenerator::global()->bounded(5, 105);
        int rows = 0;

        if (sql.toLower().contains("select")) {
            auto* resultModel = simulateQuery(sql, grid, rows);
            grid->loadFromModel(resultModel, sql.left(50));
            logView->info(QString("쿼리 완료: %1 rows, %2ms").arg(rows).arg(elapsed));
            window.statusBar()->setRowCount(rows);
            DBExplorerNotification::success(&window,
                QString("쿼리 실행 완료! (%1 rows, %2ms)").arg(rows).arg(elapsed));
        } else {
            logView->info(QString("DDL/DML 실행 완료: %1ms").arg(elapsed));
            DBExplorerNotification::success(&window,
                QString("명령 실행 완료 (%1ms)").arg(elapsed));
        }
    });

    // 에디터 실행 버튼에도 동일 동작 연결
    editorPanel->toolbar()->addAction("실행 (F5)", [editor, grid, logView, &window]() {
        QString sql = DBExplorerQueryUtils::textAtCursor(editor->text(), editor->cursorPosition(), ";");
        if (sql.trimmed().isEmpty()) sql = editor->text();
        logView->sql(sql.left(200));
        int elapsed = QRandomGenerator::global()->bounded(5, 105);
        int rows = 0;
        if (sql.toLower().contains("select")) {
            auto* resultModel = simulateQuery(sql, grid, rows);
            grid->loadFromModel(resultModel, sql.left(50));
            logView->info(QString("쿼리 완료: %1 rows, %2ms").arg(rows).arg(elapsed));
            window.statusBar()->setRowCount(rows);
        }
        DBExplorerNotification::success(&window,
            QString("쿼리 실행 완료! (%1 rows, %2ms)").arg(rows).arg(elapsed));
    });
    editorPanel->toolbar()->addAction("설명", []() {});
    editorPanel->toolbar()->addSeparator();

    // (차트 타입 콤보박스는 Chart 탭 내부 패널 툴바로 이동함)

    toolbar->addSpacer();

    // ── 테마 토글 버튼 ──────────────────────────────────────────
    // [포인트 19-3] QAction::setCheckable — 체크 가능한 버튼.
    auto* darkAction = toolbar->addAction("Dark");
    darkAction->setCheckable(true);
    darkAction->setChecked(true);
    QObject::connect(darkAction, &QAction::toggled, [&window](bool dark) {
        window.setTheme(dark ? DBExplorerTheme::Dark : DBExplorerTheme::Light);
    });

    // ──────────────────────────────────────────────────────────────
    // [포인트 28] DBExplorerWizard — 다단계 마법사 다이얼로그입니다.
    //  addPage()로 페이지를 추가하고, exec()로 모달 표시합니다.
    //  단계 인디케이터(번호 원 + 연결선) 자동 표시.
    //  setPageValid()로 Next 버튼 활성화를 제어합니다.
    //  툴바 버튼으로 마법사를 엽니다.
    // ──────────────────────────────────────────────────────────────
    toolbar->addAction("연결 마법사", [&window]() {
        auto* wizard = new DBExplorerWizard(&window);
        wizard->setWindowTitle("연결 마법사");

        // 페이지 1: 연결 유형 선택
        auto* page1 = new QWidget();
        auto* page1Layout = new QVBoxLayout(page1);
        page1Layout->setContentsMargins(20, 20, 20, 20);
        auto* dbTypeLabel = new QLabel("데이터베이스 유형을 선택하세요:");
        auto* dbTypeCombo = new QComboBox();
        dbTypeCombo->addItems({"Oracle", "MySQL", "PostgreSQL"});
        page1Layout->addWidget(dbTypeLabel);
        page1Layout->addWidget(dbTypeCombo);
        page1Layout->addStretch();

        // 페이지 2: 서버 정보 입력
        auto* page2Form = new DBExplorerFormWidget();
        page2Form->setTitle("서버 정보");
        page2Form->setDescription("연결할 서버 정보를 입력하세요.");
        page2Form->addLineEdit("host", "호스트:", "호스트명 또는 IP", "localhost");
        page2Form->addSpinBox("port", "포트:", 1, 65535, 5432);
        page2Form->addLineEdit("user", "사용자:", "사용자명", "admin");
        page2Form->addPasswordEdit("password", "비밀번호:", "비밀번호 입력");

        // 페이지 3: 완료 요약
        auto* page3 = new QWidget();
        auto* page3Layout = new QVBoxLayout(page3);
        page3Layout->setContentsMargins(20, 20, 20, 20);
        auto* summaryLabel = new QLabel(
            "설정이 완료되었습니다.\n\n"
            "연결 정보를 확인한 후 '완료' 버튼을 눌러주세요.\n"
            "마법사가 종료된 후 연결이 시작됩니다.");
        summaryLabel->setWordWrap(true);
        page3Layout->addWidget(summaryLabel);
        page3Layout->addStretch();

        wizard->addPage("연결 유형", page1);
        wizard->addPage("서버 정보", page2Form);
        wizard->addPage("완료", page3);

        QObject::connect(wizard, &DBExplorerWizard::finished,
            [&window]() {
                DBExplorerNotification::success(&window, "연결 마법사 완료! 연결을 시작합니다.");
            });

        wizard->exec();
        wizard->deleteLater();
    });

    // ══════════════════════════════════════════════════════════════
    //  [E-0.5] DBExplorerShortcutManager — 중앙 단축키 관리
    // ══════════════════════════════════════════════════════════════

    // ──────────────────────────────────────────────────────────────
    // [포인트 19-5] DBExplorerShortcutManager — 단축키 중앙 관리.
    //  registerShortcut()으로 등록하면 충돌 감지, 사용자 커스터마이징,
    //  QSettings 자동 저장/복원이 지원됩니다.
    //  ShortcutScope로 적용 범위를 지정합니다:
    //    - Application: 앱 전체
    //    - Window: 현재 창
    //    - Widget: 특정 위젯 내
    // ──────────────────────────────────────────────────────────────
    auto& sm = DBExplorerShortcutManager::instance();
    sm.registerGlobalShortcut("app.newQuery", "Ctrl+N", "새 쿼리 탭",
        &window, [&window]() {
            auto* e = new DBExplorerEditor();
            e->setSyntaxMode(DBExplorerEditor::SQL);
            window.addCenterTab("New Query", e);
        });
    sm.registerShortcut("editor.undo", "Ctrl+Z", "실행 취소",
        editor, [editor]() { editor->undo(); });
    sm.registerShortcut("editor.redo", "Ctrl+Y", "다시 실행",
        editor, [editor]() { editor->redo(); });
    sm.load();  // QSettings에서 사용자 커스터마이징 복원

    // ══════════════════════════════════════════════════════════════
    //  [E-1] 키보드 단축키
    // ══════════════════════════════════════════════════════════════

    // ──────────────────────────────────────────────────────────────
    // [포인트 19-4] QShortcut — 키보드 단축키를 등록합니다.
    //  F5: SQL 실행, Ctrl+W: 현재 탭 닫기
    // ──────────────────────────────────────────────────────────────
    auto* f5 = new QShortcut(QKeySequence(Qt::Key_F5), &window);
    QObject::connect(f5, &QShortcut::activated, [editor, grid, logView, &window]() {
        QString sql = DBExplorerQueryUtils::textAtCursor(editor->text(), editor->cursorPosition(), ";");
        if (sql.trimmed().isEmpty()) sql = editor->text();
        logView->sql(sql.left(200));
        int rows = 0;
        if (sql.toLower().contains("select")) {
            auto* resultModel = simulateQuery(sql, grid, rows);
            grid->loadFromModel(resultModel, sql.left(50));
            window.statusBar()->setRowCount(rows);
        }
        DBExplorerNotification::success(&window, "쿼리 실행 완료!");
    });

    auto* ctrlW = new QShortcut(QKeySequence("Ctrl+W"), &window);
    QObject::connect(ctrlW, &QShortcut::activated, [&window]() {
        int idx = window.centerTabs()->currentIndex();
        if (idx > 0) window.centerTabs()->closeTab(idx);  // 첫 탭은 닫지 않음
    });

    // ──────────────────────────────────────────────────────────────
    // [포인트 20] DBExplorerTimer — 주기적 타이머입니다.
    //  MFC의 SetTimer()/KillTimer()를 대체합니다.
    //  create()로 생성하고 start()/stop()으로 제어합니다.
    // ──────────────────────────────────────────────────────────────
    // 상태바에 시간 표시 (5초마다 갱신)
    auto* statusTimer = DBExplorerTimer::create(5000, [&window]() {
        window.statusBar()->showMessage(
            QString("Ready | %1").arg(QTime::currentTime().toString("hh:mm:ss")));
    });
    statusTimer->start();

    // ══════════════════════════════════════════════════════════════
    //  [F] 상태바 설정
    // ══════════════════════════════════════════════════════════════

    // ──────────────────────────────────────────────────────────────
    // [포인트 21] DBExplorerStatusBar — 하단 상태 표시줄입니다.
    //  세션 정보, 커서 위치, 행 수, 메시지를 표시합니다.
    // ──────────────────────────────────────────────────────────────
    window.statusBar()->setSessionInfo("PostgreSQL", "localhost:5432/SampleDB");
    window.statusBar()->setCursorPosition(1, 1);
    window.statusBar()->setRowCount(10);
    window.statusBar()->showMessage("Ready");

    // ══════════════════════════════════════════════════════════════
    //  [G] 시그널 연결 — 컴포넌트 간 통신
    // ══════════════════════════════════════════════════════════════

    // ──────────────────────────────────────────────────────────────
    // [포인트 22] 트리 노드 클릭/더블클릭 → 컴포넌트 간 연동
    //  클릭: PropertyGrid 업데이트 + 로그
    //  더블클릭: 해당 테이블 데이터를 Grid 탭에 자동 로드
    // ──────────────────────────────────────────────────────────────
    QObject::connect(treeBrowser, &DBExplorerTreeBrowser::nodeClicked,
        [logView, propGrid, &window, treeBrowser](DBExplorerTreeNode* item) {
            logView->info(QString("노드 선택: %1").arg(treeBrowser->nodeText(item)));
            window.statusBar()->showMessage(
                QString("Selected: %1").arg(treeBrowser->nodeText(item)), 3000);

            // 테이블 노드 클릭 시 PropertyGrid 업데이트
            if (item->parentItem() && treeBrowser->nodeText(item->parentItem()) == "Tables") {
                QString tableName = treeBrowser->nodeText(item);
                propGrid->setPropertyValue("테이블 정보", "테이블명", tableName);
                int rows = 0;
                if (tableName == "employees") rows = g_employees.size();
                else if (tableName == "orders") rows = g_orders.size();
                else if (tableName == "products") rows = g_products.size();
                propGrid->setPropertyValue("테이블 정보", "레코드 수", rows);
            }
        });

    // ──────────────────────────────────────────────────────────────
    // [포인트 22-1] 트리 테이블 더블클릭 → Grid 탭에 데이터 자동 로드
    //  실제 DBMS처럼 테이블 더블클릭 시 SELECT * 결과를 Grid에 표시합니다.
    // ──────────────────────────────────────────────────────────────
    QObject::connect(treeBrowser, &DBExplorerTreeBrowser::nodeDoubleClicked,
        [&window, grid, logView, treeBrowser](DBExplorerTreeNode* item) {
            if (!item->parentItem() || treeBrowser->nodeText(item->parentItem()) != "Tables") {
                DBExplorerNotification::info(&window,
                    QString("'%1' 더블클릭됨").arg(treeBrowser->nodeText(item)));
                return;
            }

            QString tableName = treeBrowser->nodeText(item);
            QString sql = QString("SELECT * FROM %1").arg(tableName);
            logView->sql(sql);

            QStandardItemModel* resultModel = nullptr;
            int rows = 0;
            if (tableName == "employees") {
                resultModel = createEmployeeModel(grid);
                rows = g_employees.size();
            } else if (tableName == "orders") {
                resultModel = createOrderModel(grid);
                rows = g_orders.size();
            } else if (tableName == "products") {
                resultModel = createProductModel(grid);
                rows = g_products.size();
            }

            if (resultModel) {
                grid->loadFromModel(resultModel, tableName);
                window.statusBar()->setRowCount(rows);
                logView->info(QString("SELECT * FROM %1: %2 rows").arg(tableName).arg(rows));
                DBExplorerNotification::success(&window,
                    QString("'%1' 테이블 로드 완료 (%2 rows)").arg(tableName).arg(rows));
                // Grid 탭으로 자동 전환
                window.centerTabs()->setActiveTab(1);  // Grid 탭 인덱스
            }
        });

    // ══════════════════════════════════════════════════════════════
    //  [H] 윈도우 표시 및 이벤트 루프
    // ══════════════════════════════════════════════════════════════

    // ──────────────────────────────────────────────────────────────
    // [포인트 23] window.show() 와 app.exec()
    //  show()로 윈도우를 화면에 표시합니다.
    //  app.exec()는 이벤트 루프를 시작합니다 — 프로그램이 여기서 대기합니다.
    //  이벤트 루프가 끝나면 (윈도우 닫으면) main()이 종료됩니다.
    // ──────────────────────────────────────────────────────────────
    window.resize(1400, 900);
    window.show();

    // 시작 알림
    DBExplorerTimer::singleShot(500, [&window]() {
        DBExplorerNotification::info(&window,
            "DBExplorerUI Sample이 시작되었습니다!\n"
            "왼쪽 Schema Browser에서 테이블을 더블클릭해 보세요.", 5000);
    });

    return app.exec();
}
