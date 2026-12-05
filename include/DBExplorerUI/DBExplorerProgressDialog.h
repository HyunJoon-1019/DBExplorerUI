#pragma once

/**
 * @file DBExplorerProgressDialog.h
 * @brief 팝업 형태의 프로그레스 대화상자.
 *
 * DBExplorerProgressPanel은 인라인 위젯이지만, DBExplorerProgressDialog는
 * 별도 팝업 창으로 표시되어 백그라운드 작업의 진행률을 보여줍니다.
 *
 * DBExplorerWorker와 연동하여 사용합니다:
 * @code
 *   auto* dlg = new DBExplorerProgressDialog(this, "데이터 처리 중...");
 *   auto* worker = DBExplorerWorker::run([](DBExplorerWorker* w) {
 *       for (int i = 0; i <= 100; ++i) {
 *           if (w->isCancelled()) return;
 *           w->reportProgress(i, 100, QString("Step %1").arg(i));
 *           DBExplorerThread::sleep(30);
 *       }
 *   }, [dlg](bool success) {
 *       dlg->finish(success ? "완료!" : "취소됨");
 *   });
 *   dlg->connectWorker(worker);
 *   dlg->exec();  // 모달 실행
 * @endcode
 */

#include "DBExplorerUI_Global.h"
#include <QDialog>
#include <QProgressBar>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QElapsedTimer>

namespace DBExplorerUI {

class DBExplorerWorker;  // forward declaration

class DBEXPLORERUI_EXPORT DBExplorerProgressDialog : public QDialog {
    Q_OBJECT

public:
    explicit DBExplorerProgressDialog(QWidget* parent = nullptr,
                                   const QString& title = "Processing...",
                                   bool cancellable = true);
    virtual ~DBExplorerProgressDialog() = default;

    /// DBExplorerWorker와 자동 연결합니다.
    /// progressChanged → 진행률 업데이트
    /// finished → 대화상자 닫기
    void connectWorker(DBExplorerWorker* worker);

    /// 진행률을 설정합니다.
    void setProgress(int current, int total, const QString& message = {});
    void setProgressPercent(int percent);
    void setStatusText(const QString& text);

    /// 작업 완료 시 호출합니다. autoCloseMs 후 자동으로 닫힙니다.
    void finish(const QString& message = "완료!", int autoCloseMs = 1500);
    /// 작업 실패 시 호출합니다.
    void fail(const QString& errorMessage);

    /// 경과 시간 문자열
    QString elapsedTimeStr() const;

signals:
    void cancelRequested();

private:
    void setupUI(const QString& title, bool cancellable);
    void updateElapsedTime();

    QLabel* m_titleLabel = nullptr;
    QLabel* m_statusLabel = nullptr;
    QLabel* m_elapsedLabel = nullptr;
    QLabel* m_etaLabel = nullptr;
    QProgressBar* m_progressBar = nullptr;
    QPushButton* m_cancelButton = nullptr;
    QPushButton* m_closeButton = nullptr;

    QElapsedTimer m_timer;
    int m_totalSteps = 0;
    int m_currentStep = 0;
    bool m_finished = false;
};

} // namespace DBExplorerUI
