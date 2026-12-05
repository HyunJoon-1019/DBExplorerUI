#pragma once

/**
 * @file SyntaxHighlighter.h
 * @brief Multi-language syntax highlighter (QSyntaxHighlighter 기반).
 *
 * @deprecated DBExplorerEditor는 DBExplorerUI 1.1부터 Scintilla/Lexilla 렉서를 사용하며
 *             더 이상 이 클래스를 사용하지 않습니다. 하위 호환을 위해서만 유지되며
 *             DBExplorerUI 2.0에서 제거될 예정입니다.
 */

#include "DBExplorerUI_Global.h"
#include <QSyntaxHighlighter>
#include <QRegularExpression>
#include <QTextCharFormat>
#include <QVector>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT SyntaxHighlighter : public QSyntaxHighlighter {
    Q_OBJECT

public:
    enum Language {
        None = 0,
        SQL,
        JSON,
        XML,
        JavaScript,
        Python,
        CSharp,
        CPlusPlus
    };

    explicit SyntaxHighlighter(QTextDocument* parent = nullptr);

    void setLanguage(Language lang);
    Language language() const { return m_language; }

protected:
    void highlightBlock(const QString& text) override;

private:
    struct HighlightRule {
        QRegularExpression pattern;
        QTextCharFormat format;
    };

    void setupSQLRules();
    void setupJSONRules();
    void setupXMLRules();
    void setupGenericRules();

    void highlightMultilineComments(const QString& text);
    void highlightMultilineStrings(const QString& text);

    Language m_language = None;
    QVector<HighlightRule> m_rules;

    // Multi-line state
    QRegularExpression m_commentStart;
    QRegularExpression m_commentEnd;
    QTextCharFormat m_multiLineCommentFormat;
};

} // namespace DBExplorerUI
