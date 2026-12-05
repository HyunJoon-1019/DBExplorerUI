#pragma once

/**
 * @file DBExplorerBadge.h
 * @brief 인라인 태그/배지 위젯 — 알약 모양의 컬러 라벨 (성공, 경고, 오류 등).
 *
 * 툴바, 상태 바, 레이아웃 등에서 독립적으로 사용할 수 있는 QWidget 입니다.
 * 사전 정의된 타입(Success, Warning 등) 또는 커스텀 색상을 지원하며
 * paintEvent 에서 알약 모양을 직접 그립니다.
 * 색상/폰트는 DBExplorerTheme 을 따르며 테마 변경 시 자동 갱신됩니다.
 *
 * @code
 *   auto* badge = new DBExplorerUI::DBExplorerBadge(this);
 *   badge->setText(tr("Active"));
 *   badge->setType(DBExplorerUI::DBExplorerBadge::Success);
 *   badge->setSize(DBExplorerUI::DBExplorerBadge::Small);
 * @endcode
 */

#include "DBExplorerUI_Global.h"
#include <QWidget>
#include <QString>
#include <QColor>
#include <memory>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerBadge : public QWidget {
    Q_OBJECT
public:
    /// @brief 배지 타입 (사전 정의 색상).
    enum Type {
        Success,   ///< 성공 (녹색)
        Warning,   ///< 경고 (노란색)
        Error,     ///< 오류 (빨간색)
        Info,      ///< 정보 (파란색)
        Primary,   ///< 기본 (primary 색)
        Custom     ///< 사용자 정의 색상
    };
    Q_ENUM(Type)

    /// @brief 배지 크기.
    enum Size {
        Small,     ///< 작은 배지
        Medium     ///< 중간 배지
    };
    Q_ENUM(Size)

    /// @brief DBExplorerBadge 위젯을 생성합니다.
    /// @param parent 부모 위젯
    explicit DBExplorerBadge(QWidget* parent = nullptr);
    ~DBExplorerBadge() override;

    /// @brief 배지 텍스트를 설정합니다.
    /// @param text 표시할 텍스트
    void setText(const QString& text);

    /// @brief 현재 배지 텍스트를 반환합니다.
    QString text() const;

    /// @brief 배지 타입을 설정합니다 (사전 정의 색상 적용).
    /// @param type 배지 타입
    void setType(Type type);

    /// @brief 현재 배지 타입을 반환합니다.
    Type type() const;

    /// @brief 사용자 정의 배경색과 글자색을 설정합니다 (타입이 Custom 으로 변경됨).
    /// @param bg 배경색
    /// @param fg 글자색
    void setCustomColor(const QColor& bg, const QColor& fg);

    /// @brief 배지 크기를 설정합니다.
    /// @param size Small 또는 Medium
    void setSize(Size size);

    /// @brief 현재 배지 크기를 반환합니다.
    Size size() const;

    /// @brief 최적 크기를 반환합니다.
    QSize sizeHint() const override;

    /// @brief 최소 크기를 반환합니다.
    QSize minimumSizeHint() const override;

protected:
    /// @brief 알약 모양 배지를 그립니다.
    void paintEvent(QPaintEvent* event) override;

private:
    void updateTheme();
    void resolveColors();

    class Impl;
    std::unique_ptr<Impl> m_impl;
};

} // namespace DBExplorerUI
