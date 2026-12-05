#pragma once

/**
 * @file DBExplorerUI.h
 * @brief Master include for DBExplorerUI library.
 *
 * Just include this one header to use all DBExplorerUI components:
 *   #include <DBExplorerUI/DBExplorerUI.h>
 *
 * Or include individual components:
 *   #include <DBExplorerUI/DBExplorerGrid.h>
 *   #include <DBExplorerUI/DBExplorerEditor.h>
 */

// ─── Global ─────────────────────────────────────────────
#include "DBExplorerUI_Global.h"
#include "DBExplorerUIVersion.h"

// ─── Theme / Style ──────────────────────────────────────
#include "DBExplorerTheme.h"
#include "DBExplorerIcon.h"

// ─── Layout / Container ─────────────────────────────────
#include "DBExplorerMainWindow.h"
#include "DBExplorerPanel.h"
#include "DBExplorerDockPanel.h"
#include "DBExplorerSplitter.h"
#include "DBExplorerLayout.h"
#include "DBExplorerTabWidget.h"

// ─── Toolbar / Menu / StatusBar ─────────────────────────
#include "DBExplorerToolBar.h"
#include "DBExplorerMenuBar.h"
#include "DBExplorerStatusBar.h"

// ─── Data Display ───────────────────────────────────────
#include "DBExplorerGrid.h"
#include "DBExplorerTreeBrowser.h"
#include "DBExplorerTreeModel.h"
#include "DBExplorerPropertyGrid.h"
#include "DBExplorerChart.h"
#include "DBExplorerLogView.h"

// ─── Editor ─────────────────────────────────────────────
#include "DBExplorerEditor.h"
#include "DBExplorerScintilla.h"
#include "DBExplorerKeywordSet.h"
#include "SyntaxHighlighter.h"
#include "DBExplorerCodeDiff.h"

// ─── Viewer ─────────────────────────────────────────────
#include "DBExplorerJsonViewer.h"
#include "DBExplorerHexViewer.h"
#include "DBExplorerImageViewer.h"
#include "DBExplorerERDiagram.h"
#include "DBExplorerTerminal.h"

// ─── Dialog ─────────────────────────────────────────────
#include "DBExplorerDialog.h"
#include "DBExplorerCustomDialog.h"
#include "DBExplorerMessageBox.h"
#include "DBExplorerInputDialog.h"
#include "DBExplorerSearchDialog.h"
#include "DBExplorerProgressDialog.h"
#include "DBExplorerFormWidget.h"

// ─── Notification / Loading ─────────────────────────────
#include "DBExplorerNotification.h"
#include "DBExplorerLoadingOverlay.h"
#include "DBExplorerProgressPanel.h"

// ─── Utility ────────────────────────────────────────────
#include "DBExplorerThread.h"
#include "DBExplorerQueryUtils.h"
#include "DBExplorerItemDelegate.h"
#include "DBExplorerExcel.h"

// ─── Builder / Manager ──────────────────────────────────
#include "DBExplorerBuilder.h"
#include "DBExplorerShortcutManager.h"
#include "DBExplorerShortcutWidget.h"

// ─── New Widgets ────────────────────────────────────────
#include "DBExplorerBreadcrumb.h"
#include "DBExplorerWizard.h"
#include "DBExplorerBadge.h"
#include "DBExplorerCollapsibleSection.h"
#include "DBExplorerFilterBuilder.h"
