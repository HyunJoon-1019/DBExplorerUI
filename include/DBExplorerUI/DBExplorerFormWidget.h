#pragma once

/**
 * @file DBExplorerFormWidget.h
 * @brief 테마 스타일이 자동 적용되는 폼 입력 위젯 세트.
 *
 * QFormLayout + 각종 입력 위젯(QLineEdit, QComboBox, QSpinBox, QCheckBox 등)을
 * 테마에 맞게 스타일링하여 한번에 제공합니다.
 *
 * Qt에 익숙하지 않은 개발자를 위한 간결한 API:
 * @code
 *   auto* form = new DBExplorerFormWidget(this);
 *   form->setTitle("Server Settings");
 *   form->setDescription("Configure the database connection.");
 *
 *   form->addLineEdit("host", "Host:", "localhost");
 *   form->addSpinBox("port", "Port:", 1, 65535, 5432);
 *   form->addComboBox("dbType", "Database:", {"Oracle", "MySQL", "PostgreSQL"});
 *   form->addCheckBox("autoCommit", "Auto Commit", true);
 *   form->addPasswordEdit("password", "Password:");
 *
 *   // 값 읽기
 *   QString host = form->stringValue("host");
 *   int port = form->intValue("port");
 *   bool ac = form->boolValue("autoCommit");
 * @endcode
 */

#include "DBExplorerUI_Global.h"
#include <QWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QCheckBox>
#include <QPushButton>
#include <QFormLayout>
#include <QLabel>
#include <QVariant>
#include <QMap>
#include <QStringList>
#include <functional>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerFormWidget : public QWidget {
    Q_OBJECT

public:
    explicit DBExplorerFormWidget(QWidget* parent = nullptr);
    ~DBExplorerFormWidget() override = default;

    // ─── 제목/설명 ────────────────────────────────────
    /// 폼 제목 설정 (큰 글씨)
    void setTitle(const QString& title);
    /// 폼 설명 설정 (작은 글씨)
    void setDescription(const QString& desc);

    // ─── 입력 위젯 추가 ─────────────────────────────
    /// 텍스트 입력
    QLineEdit* addLineEdit(const QString& id, const QString& label,
                           const QString& placeholder = {},
                           const QString& defaultValue = {});

    /// 비밀번호 입력
    QLineEdit* addPasswordEdit(const QString& id, const QString& label,
                               const QString& placeholder = {});

    /// 콤보박스 (드롭다운)
    QComboBox* addComboBox(const QString& id, const QString& label,
                           const QStringList& items,
                           int defaultIndex = 0);

    /// 스핀박스 (숫자)
    QSpinBox* addSpinBox(const QString& id, const QString& label,
                         int min, int max, int defaultValue);

    /// 체크박스
    QCheckBox* addCheckBox(const QString& id, const QString& label,
                           bool defaultChecked = false);

    /// 버튼 (예: "Browse...")
    QPushButton* addButton(const QString& id, const QString& label,
                           const QString& buttonText);

    /// 수평 구분선
    void addSeparator();

    /// 섹션 헤더 (굵은 글씨 라벨)
    void addSectionHeader(const QString& text);

    /// 빈 행 (간격)
    void addSpacing(int pixels = 16);

    // ─── 값 읽기 ─────────────────────────────────────
    /// 위젯을 ID로 찾아 값 읽기
    QString stringValue(const QString& id) const;
    int intValue(const QString& id) const;
    bool boolValue(const QString& id) const;
    QVariant value(const QString& id) const;

    // ─── 값 쓰기 ─────────────────────────────────────
    void setValue(const QString& id, const QVariant& val);

    // ─── 위젯 접근 ───────────────────────────────────
    /// ID로 위젯 접근
    QWidget* widget(const QString& id) const;
    template<typename T>
    T* widgetAs(const QString& id) const { return qobject_cast<T*>(widget(id)); }

    /// 위젯 활성화/비활성화
    void setFieldEnabled(const QString& id, bool enabled);
    void setFieldVisible(const QString& id, bool visible);

    /// QFormLayout 직접 접근 (고급 사용)
    QFormLayout* formLayout() const { return m_formLayout; }

signals:
    void fieldChanged(const QString& id, const QVariant& newValue);

private:
    void registerWidget(const QString& id, QWidget* widget);
    void applyLineEditStyle(QLineEdit* edit);
    void applyComboBoxStyle(QComboBox* combo);
    void applySpinBoxStyle(QSpinBox* spin);
    void applyCheckBoxStyle(QCheckBox* check);
    void applyButtonStyle(QPushButton* btn);
    QLabel* createLabel(const QString& text);

    QVBoxLayout* m_mainLayout = nullptr;
    QFormLayout* m_formLayout = nullptr;
    QLabel* m_titleLabel = nullptr;
    QLabel* m_descLabel = nullptr;

    QMap<QString, QWidget*> m_widgets;
    QMap<QString, QLabel*> m_labels;  // label 위젯 참조 (setFieldVisible용)
};

} // namespace DBExplorerUI
