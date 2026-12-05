#pragma once

/**
 * @file DBExplorerDialog.h
 * @brief 테마 자동 적용 다이얼로그 기본 클래스.
 *
 * QDialog를 상속하여 DBExplorerTheme 자동 적용, 표준 버튼 레이아웃,
 * 다크 타이틀바 등을 제공합니다.
 *
 * Qt에 익숙하지 않은 개발자를 위해 간결한 API를 제공합니다:
 * @code
 *   class MyDialog : public DBExplorerDialog {
 *   public:
 *       MyDialog(QWidget* parent)
 *           : DBExplorerDialog("My Dialog", parent)
 *       {
 *           auto* form = new DBExplorerFormWidget(this);
 *           form->addLineEdit("name", "Name:", "Enter name...");
 *           form->addSpinBox("port", "Port:", 1, 65535, 5432);
 *           setContentWidget(form);
 *           addButton("OK", ButtonRole::Accept);
 *           addButton("Cancel", ButtonRole::Reject);
 *       }
 *   };
 * @endcode
 */

#include "DBExplorerUI_Global.h"
#include <QDialog>
#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QList>
#include <functional>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerDialog : public QDialog {
    Q_OBJECT

public:
    /// 버튼 역할
    enum class ButtonRole {
        Accept,     ///< OK/Save → accept()
        Reject,     ///< Cancel → reject()
        Apply,      ///< Apply (다이얼로그 유지)
        Custom      ///< 커스텀 동작
    };

    explicit DBExplorerDialog(const QString& title,
                          QWidget* parent = nullptr,
                          int width = 500, int height = 400);
    ~DBExplorerDialog() override = default;

    // ─── 콘텐츠 설정 ──────────────────────────────────────
    /// 중앙 콘텐츠 위젯 설정
    void setContentWidget(QWidget* widget);

    // ─── 버튼 관리 ────────────────────────────────────────
    /// 하단 버튼 추가 (역할에 따라 자동 연결)
    QPushButton* addButton(const QString& text, ButtonRole role);
    /// 커스텀 콜백 버튼 추가
    QPushButton* addButton(const QString& text);
    /// 표준 OK + Cancel 버튼 한번에 추가
    void addOkCancelButtons(const QString& okText = "OK",
                            const QString& cancelText = "Cancel");
    /// 표준 OK + Cancel + Apply 버튼 한번에 추가
    void addOkCancelApplyButtons(const QString& okText = "OK",
                                 const QString& cancelText = "Cancel",
                                 const QString& applyText = "Apply");

    // ─── 크기 설정 ────────────────────────────────────────
    /// 다이얼로그 크기 설정
    void setDialogSize(int width, int height);
    /// 최소 크기 설정
    void setMinimumDialogSize(int width, int height);
    /// 콘텐츠와 버튼이 모두 추가된 뒤 호출하면 레이아웃 sizeHint 기반으로 크기를 자동 결정
    void adjustToContent(int minWidth = 380, int maxWidth = 720, int maxHeight = 720);

signals:
    void applyClicked();

protected:
    /// 서브클래스에서 OK 클릭 시 validation 등 처리용 override
    virtual bool onAccept() { return true; }
    /// 서브클래스에서 Apply 클릭 시 처리용 override
    virtual void onApply() {}

    QVBoxLayout* mainLayout() const { return m_mainLayout; }
    QHBoxLayout* buttonLayout() const { return m_buttonLayout; }

    void showEvent(QShowEvent* event) override;

private:
    void setupUI(const QString& title, int width, int height);
    void applyButtonStyle(QPushButton* btn, ButtonRole role);

    QVBoxLayout* m_mainLayout = nullptr;
    QVBoxLayout* m_contentLayout = nullptr;
    QHBoxLayout* m_buttonLayout = nullptr;
    QWidget* m_buttonBar = nullptr;
    QList<QPushButton*> m_buttons;
};

} // namespace DBExplorerUI
