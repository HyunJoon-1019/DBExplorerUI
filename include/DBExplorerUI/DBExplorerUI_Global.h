#pragma once

/**
 * @file DBExplorerUI_Global.h
 * @brief DLL export/import macros for DBExplorerUI shared library.
 *
 * Usage in header files:
 *   class DBEXPLORERUI_EXPORT DBExplorerGrid : public QWidget { ... };
 *
 * When building DBExplorerUI.dll:  DBEXPLORERUI_LIBRARY is defined → export
 * When using DBExplorerUI.dll:     DBEXPLORERUI_LIBRARY is NOT defined → import
 * When building/using static:  DBEXPLORERUI_STATIC is defined → no decoration
 */

#if defined(DBEXPLORERUI_STATIC)
    #define DBEXPLORERUI_EXPORT
#elif defined(_WIN32)
    #ifdef DBEXPLORERUI_LIBRARY
        #define DBEXPLORERUI_EXPORT __declspec(dllexport)
    #else
        #define DBEXPLORERUI_EXPORT __declspec(dllimport)
    #endif
#else
    #define DBEXPLORERUI_EXPORT __attribute__((visibility("default")))
#endif

