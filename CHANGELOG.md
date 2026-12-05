# Changelog

All notable changes to DBExplorerUI will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/).

## [1.1.0] - 2026-10-01

### Fixed
- **DBExplorerGrid::setCellValue()** — bypassed `QSortFilterProxyModel` readOnly barrier by routing through `DBExplorerVirtualModel::setCellValue()` directly; programmatic API now always writes regardless of `m_readOnly` state
- **DBExplorerGrid::addRow() / insertRow()** — added `DBExplorerVirtualModel` support (previously only worked with `QStandardItemModel` from `loadFromModel()`, silently returning -1 for `loadData()`-based grids)
- **DBExplorerGrid::setCellValue()** — fixed missing `Qt::DisplayRole` argument in `DBExplorerVirtualModel::data()` call

### Added
- **CMake COMPONENT install** — modular header installation: `cmake --install . --component Core|Data|Editor|Visualization|Shell|Extras`
- **IDE source_group** — Visual Studio / Xcode folder filters for all 6 module categories + QXlsx
- **6 new test suites** — `tst_DBExplorerPanel` (Core), `tst_DBExplorerJsonViewer` (Editor), `tst_DBExplorerTabWidget` (Shell), `tst_DBExplorerPropertyGrid` (Data), `tst_DBExplorerLogView` (Extras), `tst_DBExplorerNotification` (Core)
- **Test automation script** — `run_tests.ps1` with Release/Debug builds, JUnit XML output, SDK deploy, DBExplorer build verification
- **CTest labels** — `ctest -L Core|Data|Editor|Visualization|Shell|Extras` module filtering
- **Deprecated aliases** — `DBExplorerGrid::currentRow()` → `selectedRow()`, `DBExplorerGrid::cellText()` → `cellValue()`, `DBExplorerEditor::setPlainText()` → `setText()` with `[[deprecated]]` attribute for compile-time migration warnings
- **DBExplorerUIVersion.h** — integrated into `DBExplorerUI.h` master header for automatic version access via `DBExplorerUI::version()`

### Documentation
- **DBExplorerGrid.h** — full method-level Doxygen (42 methods, all signals, structs, enums)
- **DBExplorerEditor.h** — full method-level Doxygen (30+ methods, all signals, SyntaxMode enum)
- **DBExplorerTheme.h** — full method-level Doxygen (20+ methods, ThemeColors struct, signals)
- **DBExplorerChart.h** — full method-level Doxygen (20+ methods, DataPoint/DataSeries structs, signals)
- **QUICKSTART.md** — comprehensive getting started guide with build instructions, component examples, theme system guide
- **docs/API_CONVENTION.md** — API naming standards with deprecated transition table
- Install rules now use `COMPONENT Runtime` / `COMPONENT Development` for binary vs header separation
- All 10 test suites pass (Release + Debug): total ~95 test cases across 6 modules

## [1.0.0] - 2026-09-30

### Added
- **42 UI components** organized into 6 categories: Core, Data, Editor, Visualization, Shell, Extras
- **DBExplorerEditor debug API** — `setBreakpoint()`, `removeBreakpoint()`, `breakpoints()`, `setCurrentDebugLine()`, `clearCurrentDebugLine()`, `currentDebugLine()` for PL/SQL debugger integration
- **DBExplorerUIVersion.h** — auto-generated version header with `DBExplorerUI::version()` runtime API
- **SDK auto-deploy** — `DBEXPLORERUI_DEPLOY_SDK` CMake option for automatic header+binary deployment
- **Unit test suite** — QTest-based tests for DBExplorerGrid (7 cases), DBExplorerTheme (4 cases), DBExplorerEditor (13 cases), DBExplorerChart (10 cases)
- **API Convention document** — `docs/API_CONVENTION.md` for consistent API naming
- **Deprecated aliases** — `DBExplorerGrid::currentRow()`, `cellText()`, `DBExplorerEditor::setPlainText()` for backward compatibility
- **Cross-platform support** — Windows, macOS (Apple Silicon + Intel), Linux

### Fixed
- **DBExplorerUI.h** — removed duplicated `#pragma once`, added 11 missing header includes
- **README.md** — updated component count from 25 to 42, added platform matrix and build options

### Infrastructure
- `cmake/DBExplorerUIVersion.h.in` — version macro template
- `cmake/DBExplorerUIConfig.cmake.in` — `find_package(DBExplorerUI)` support
- `DBEXPLORERUI_BUILD_TESTS` CMake option for optional test builds
