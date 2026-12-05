#pragma once

/**
 * @file DBExplorerWizard.h
 * @brief 다단계 마법사 다이얼로그 (Back/Next/Finish/Cancel 탐색, 단계 인디케이터 포함).
 *
 * QDialog 기반으로, 페이지별 유효성 검사를 지원하며
 * 번호 매겨진 원과 연결선으로 구성된 단계 표시줄을 제공합니다.
 * 색상/폰트는 DBExplorerTheme 을 따르며 테마 변경 시 자동 갱신됩니다.
 *
 * @code
 *   auto* wiz = new DBExplorerUI::DBExplorerWizard(this);
 *   wiz->addPage(tr("Connection"), connWidget);
 *   wiz->addPage(tr("Options"), optWidget);
 *   wiz->addPage(tr("Confirm"), confirmWidget);
 *   connect(wiz, &DBExplorerUI::DBExplorerWizard::finished, this, &MyWnd::onWizardDone);
 *   wiz->exec();
 * @endcode
 */

#include "DBExplorerUI_Global.h"
#include <QDialog>
#include <QString>
#include <memory>

class QWidget;
class QPushButton;
class QStackedWidget;
class QHBoxLayout;
class QVBoxLayout;
class QLabel;

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerWizard : public QDialog {
    Q_OBJECT
public:
    /// @brief DBExplorerWizard 다이얼로그를 생성합니다.
    /// @param parent 부모 위젯
    explicit DBExplorerWizard(QWidget* parent = nullptr);
    ~DBExplorerWizard() override;

    /// @brief 마법사에 페이지를 추가합니다.
    /// @param title 단계 제목 (인디케이터에 표시)
    /// @param widget 페이지 위젯 (소유권은 마법사가 가짐)
    void addPage(const QString& title, QWidget* widget);

    /// @brief 현재 페이지 인덱스를 설정합니다.
    /// @param index 페이지 인덱스 (0-based)
    void setCurrentPage(int index);

    /// @brief 현재 페이지 인덱스를 반환합니다.
    int currentPage() const;

    /// @brief 전체 페이지 수를 반환합니다.
    int pageCount() const;

    /// @brief 특정 페이지의 유효성 상태를 설정합니다.
    /// @param index 페이지 인덱스
    /// @param valid true이면 Next 버튼 활성화
    void setPageValid(int index, bool valid);

    /// @brief 특정 페이지의 유효성 상태를 반환합니다.
    bool isPageValid(int index) const;

signals:
    /// @brief 현재 페이지가 변경되었을 때 발생합니다.
    /// @param index 새 페이지 인덱스
    void pageChanged(int index);

    /// @brief Finish 버튼이 클릭되었을 때 발생합니다.
    void finished();

    /// @brief Cancel 버튼이 클릭되었을 때 발생합니다.
    void cancelled();

private:
    void updateTheme();
    void updateButtons();

    class Impl;
    std::unique_ptr<Impl> m_impl;
};

} // namespace DBExplorerUI
