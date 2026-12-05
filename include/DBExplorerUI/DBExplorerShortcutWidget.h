#pragma once

/**
 * @file DBExplorerShortcutWidget.h
 * @brief 단축키 설정 화면 위젯
 *
 * 모든 단축키 목록을 보여주고, 검색/변경/충돌 경고/Reset 기능 제공.
 * OptionDialog 내부에 탭(페이지)으로 삽입됨.
 */

#include "DBExplorerUI_Global.h"
#include <QWidget>
#include <QTableWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerShortcutWidget : public QWidget {
    Q_OBJECT

public:
    explicit DBExplorerShortcutWidget(QWidget* parent = nullptr);
    virtual ~DBExplorerShortcutWidget() = default;

    // 적용 버튼 클릭시 호출
    void applyChanges();
    static QString friendlyCategory(const QString& rawCategory);

private slots:
    void onFilterChanged(const QString& text);
    void onResetAll();

private:
    void setupUI();
    void populateTable(const QString& filter = {});
    void updateCategoryCombo();
    void startEditShortcut(int row);
    void clearShortcut(int row);

    QComboBox* m_categoryCombo = nullptr;
    QLineEdit* m_filterEdit = nullptr;
    QTableWidget* m_table = nullptr;
    QLabel* m_conflictLabel = nullptr;
    QPushButton* m_resetAllBtn = nullptr;

    // 임시 변경 사항 (적용 시에만 반영)
    QMap<QString, QString> m_pendingChanges;
};

} // namespace DBExplorerUI
