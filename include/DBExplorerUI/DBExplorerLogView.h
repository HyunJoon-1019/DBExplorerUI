#pragma once

/**
 * @file DBExplorerLogView.h
 * @brief Log/output panel with timestamps, severity levels, and filtering.
 *
 * Usage:
 *   auto* log = new DBExplorerLogView(this);
 *   log->info("Connection established");
 *   log->error("Query failed: syntax error");
 *   log->sql("SELECT * FROM users");
 */

#include "DBExplorerUI_Global.h"
#include <QWidget>
#include <QPlainTextEdit>
#include <QToolBar>
#include <QLineEdit>
#include <QComboBox>
#include <QDateTime>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerLogView : public QWidget {
    Q_OBJECT

public:
    enum LogLevel {
        Debug = 0,
        Info,
        Warning,
        Error,
        SQL,
        Result
    };
    Q_ENUM(LogLevel)

    explicit DBExplorerLogView(QWidget* parent = nullptr);
    virtual ~DBExplorerLogView() = default;

    // ─── Logging ────────────────────────────────────────────────────
    void log(LogLevel level, const QString& message);
    void debug(const QString& message)   { log(Debug, message); }
    void info(const QString& message)    { log(Info, message); }
    void warning(const QString& message) { log(Warning, message); }
    void error(const QString& message)   { log(Error, message); }
    void sql(const QString& message)     { log(SQL, message); }
    void result(const QString& message)  { log(Result, message); }

    // ─── Control ────────────────────────────────────────────────────
    void clear();
    void setMaxLines(int maxLines);
    int maxLines() const { return m_maxLines; }

    // ─── Filter ─────────────────────────────────────────────────────
    void setFilterLevel(LogLevel minLevel);
    void setFilterText(const QString& text);

    // ─── Appearance ─────────────────────────────────────────────────
    void setShowTimestamp(bool show);
    void setShowLevel(bool show);
    void setShowToolbar(bool show);
    void setWordWrap(bool enabled);
    void setFont(const QFont& font);

    // ─── Export ──────────────────────────────────────────────────────
    void saveToFile(const QString& filePath = {});
    void copyAll();
    QString allText() const;

    QToolBar* toolbar() const { return m_toolbar; }

signals:
    void lineClicked(const QString& line);
    void errorOccurred(const QString& message);

protected:
    virtual void setupUI();

    struct LogEntry {
        QDateTime timestamp;
        LogLevel level;
        QString message;
    };

    QPlainTextEdit* m_textEdit = nullptr;
    QToolBar* m_toolbar = nullptr;
    QLineEdit* m_filterEdit = nullptr;
    QComboBox* m_levelCombo = nullptr;

    QVector<LogEntry> m_entries;
    int m_maxLines = 10000;
    LogLevel m_filterLevel = Debug;
    bool m_showTimestamp = true;
    bool m_showLevel = true;
};

} // namespace DBExplorerUI
