# ============================================================================
# DBExplorerUI Unit Tests
# ============================================================================
find_package(Qt6 REQUIRED COMPONENTS Test Widgets)

enable_testing()

# Test suites with module labels for filtering: ctest -L Data
set(DBEXPLORERUI_TESTS
    tst_DBExplorerGrid
    tst_DBExplorerTheme
    tst_DBExplorerEditor
    tst_DBExplorerChart
    tst_DBExplorerPanel
    tst_DBExplorerJsonViewer
    tst_DBExplorerTabWidget
    tst_DBExplorerPropertyGrid
    tst_DBExplorerLogView
    tst_DBExplorerNotification
    tst_DBExplorerEmptyState
    tst_DBExplorerCodeDiff
    tst_QTextCodecShim
    tst_DBExplorerKeywordSet
    tst_DBExplorerSqlFormatter
    tst_DBExplorerScintilla
    tst_DBExplorerTreeBrowser
    tst_DBExplorerWizard
    tst_DBExplorerFilterBuilder
    tst_DBExplorerExcel
    tst_DBExplorerBadge
    tst_DBExplorerTerminal
)

set(tst_DBExplorerGrid_LABEL          "Data")
set(tst_DBExplorerTheme_LABEL         "Core")
set(tst_DBExplorerEditor_LABEL        "Editor")
set(tst_DBExplorerChart_LABEL         "Visualization")
set(tst_DBExplorerPanel_LABEL         "Core")
set(tst_DBExplorerJsonViewer_LABEL    "Editor")
set(tst_DBExplorerTabWidget_LABEL     "Shell")
set(tst_DBExplorerPropertyGrid_LABEL  "Data")
set(tst_DBExplorerLogView_LABEL       "Extras")
set(tst_DBExplorerNotification_LABEL  "Core")
set(tst_DBExplorerEmptyState_LABEL    "Core")
set(tst_DBExplorerCodeDiff_LABEL      "Editor")
set(tst_QTextCodecShim_LABEL      "Editor")
set(tst_DBExplorerKeywordSet_LABEL    "Editor")
set(tst_DBExplorerSqlFormatter_LABEL  "Editor")
set(tst_DBExplorerScintilla_LABEL     "Editor")
set(tst_DBExplorerTreeBrowser_LABEL   "Shell")
set(tst_DBExplorerWizard_LABEL        "Shell")
set(tst_DBExplorerFilterBuilder_LABEL "Data")
set(tst_DBExplorerExcel_LABEL         "Data")
set(tst_DBExplorerBadge_LABEL         "Core")
set(tst_DBExplorerTerminal_LABEL      "Shell")

foreach(test_name ${DBEXPLORERUI_TESTS})
    add_executable(${test_name} ${test_name}.cpp)
    target_link_libraries(${test_name} PRIVATE DBExplorerUI Qt6::Test Qt6::Widgets)
    add_test(NAME ${test_name} COMMAND ${test_name})

    # Module label for ctest filtering (e.g. ctest -L Data)
    if(DEFINED ${test_name}_LABEL)
        set_tests_properties(${test_name} PROPERTIES LABELS "${${test_name}_LABEL}")
    endif()

    # Timeout: 60 seconds per test suite
    set_tests_properties(${test_name} PROPERTIES TIMEOUT 60)

    # MSVC UTF-8
    if(MSVC)
        target_compile_options(${test_name} PRIVATE /utf-8)
    endif()
endforeach()

# SQL 포매터 골든 데이터 경로
target_compile_definitions(tst_DBExplorerSqlFormatter PRIVATE
    DBEXPLORERUI_TEST_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data")

# QTextCodec 호환 헤더(Core5Compat 대체) 단위 테스트
target_include_directories(tst_QTextCodecShim BEFORE PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../thirdparty/scintilla_qt6compat)

# Copy DBExplorerUI.dll next to test executables (Windows)
if(WIN32 AND DBEXPLORERUI_BUILD_SHARED)
    foreach(test_name ${DBEXPLORERUI_TESTS})
        add_custom_command(TARGET ${test_name} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "$<TARGET_FILE:DBExplorerUI>"
                "$<TARGET_FILE_DIR:${test_name}>"
        )
    endforeach()
endif()

