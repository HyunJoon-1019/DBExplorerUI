#pragma once

#include "DBExplorerUI_Global.h"
#include <QString>
#include <QStringList>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerQueryUtils {
public:
    static QStringList splitByDelimiter(const QString& text, const QString& delimiter = ";");
    static QString textAtCursor(const QString& fullText, int cursorPosition, const QString& delimiter = ";");
};

} // namespace DBExplorerUI
