#pragma once

/**
 * @file DBExplorerTerminal.h
 * @brief Console/terminal output widget with ANSI color support.
 */

#include "DBExplorerUI_Global.h"
#include <QWidget>
#include <QPlainTextEdit>
#include <QToolBar>
#include <QLineEdit>
#include <QCompleter>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerTerminal : public QWidget {
    Q_OBJECT

public:
    explicit DBExplorerTerminal(QWidget* parent = nullptr);
    virtual ~DBExplorerTerminal() = default;

    void appendText(const QString& text);
    void appendHtml(const QString& html);
    void appendAnsi(const QString& ansiText);
    void appendLine(const QString& text);
    void clear();

    void setPrompt(const QString& prompt);
    void setInputEnabled(bool enabled);
    void setInputText(const QString& text);
    QString inputText() const;

    void setMaxLines(int maxLines);
    void setFont(const QFont& font);
    void setShowToolbar(bool show);
    void setShowInput(bool show);

    /// 입력 필드에 자동완성(QCompleter) 설정
    void setCompleter(QCompleter* completer);
    QCompleter* completer() const { return m_completer; }
    QLineEdit* inputWidget() const { return m_input; }
    void triggerCompletion();

    void scrollToBottom();
    void scrollToTop();

    void saveToFile(const QString& filePath = {});
    void copyAll();
    QString allText() const;

    QToolBar* toolbar() const { return m_toolbar; }

    /// 명령 히스토리 목록 반환
    QStringList history() const { return m_history; }
    /// 명령 히스토리 목록 설정
    void setHistory(const QStringList& history);

protected:
    bool eventFilter(QObject* obj, QEvent* event) override;

signals:
    void inputSubmitted(const QString& text);
    void inputChanged(const QString& text);

protected:
    virtual void setupUI();
    QString parseAnsiToHtml(const QString& ansiText) const;

    QPlainTextEdit* m_output = nullptr;
    QLineEdit* m_input = nullptr;
    QCompleter* m_completer = nullptr;
    QToolBar* m_toolbar = nullptr;
    QString m_prompt = "> ";
    int m_maxLines = 10000;
    QStringList m_history;
    int m_historyIndex = -1;
};

} // namespace DBExplorerUI
