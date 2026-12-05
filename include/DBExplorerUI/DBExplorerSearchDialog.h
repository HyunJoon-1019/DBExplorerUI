#pragma once

/**
 * @file DBExplorerSearchDialog.h
 * @brief Search dialog with history, regex support, and scope options.
 */

#include "DBExplorerUI_Global.h"
#include <QWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QCheckBox>
#include <QPushButton>
#include <QLabel>
#include <QHBoxLayout>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerSearchDialog : public QWidget {
    Q_OBJECT

public:
    enum SearchScope { CurrentDocument, AllDocuments, Selection };
    Q_ENUM(SearchScope)

    struct SearchOptions {
        QString searchText;
        QString replaceText;
        bool caseSensitive = false;
        bool wholeWord = false;
        bool useRegex = false;
        SearchScope scope = CurrentDocument;
    };

    explicit DBExplorerSearchDialog(QWidget* parent = nullptr);
    virtual ~DBExplorerSearchDialog() = default;

    // ─── Search ─────────────────────────────────────────────────────
    void setSearchText(const QString& text);
    QString searchText() const;
    SearchOptions options() const;

    // ─── History ────────────────────────────────────────────────────
    void addToHistory(const QString& text);
    QStringList searchHistory() const { return m_history; }
    void clearHistory();

    // ─── Mode ───────────────────────────────────────────────────────
    void setReplaceMode(bool showReplace);
    bool isReplaceMode() const { return m_showReplace; }

    // ─── Results ────────────────────────────────────────────────────
    void setMatchCount(int count);
    void setCurrentMatch(int current, int total);

signals:
    void findNext(const SearchOptions& opts);
    void findPrevious(const SearchOptions& opts);
    void replaceOne(const SearchOptions& opts);
    void replaceAll(const SearchOptions& opts);
    void searchTextChanged(const QString& text);
    void closeRequested();

protected:
    virtual void setupUI();

    QComboBox* m_searchCombo = nullptr;
    QLineEdit* m_replaceEdit = nullptr;
    QCheckBox* m_caseSensitive = nullptr;
    QCheckBox* m_wholeWord = nullptr;
    QCheckBox* m_useRegex = nullptr;
    QLabel* m_matchLabel = nullptr;
    QPushButton* m_findNextBtn = nullptr;
    QPushButton* m_findPrevBtn = nullptr;
    QPushButton* m_replaceBtn = nullptr;
    QPushButton* m_replaceAllBtn = nullptr;

    QStringList m_history;
    bool m_showReplace = false;
    int m_maxHistory = 50;
};

} // namespace DBExplorerUI
