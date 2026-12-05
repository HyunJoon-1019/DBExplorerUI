#pragma once

/**
 * @file DBExplorerProgressPanel.h
 * @brief Progress panel for long-running operations with cancel support.
 */

#include "DBExplorerUI_Global.h"
#include <QWidget>
#include <QProgressBar>
#include <QLabel>
#include <QPushButton>
#include <QElapsedTimer>
#include <QVBoxLayout>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerProgressPanel : public QWidget {
    Q_OBJECT

public:
    explicit DBExplorerProgressPanel(QWidget* parent = nullptr);
    virtual ~DBExplorerProgressPanel() = default;

    void startOperation(const QString& title, int totalSteps = 0);
    void setProgress(int current, int total = -1);
    void setProgressPercent(int percent);
    void setStatusText(const QString& text);
    void setSubStatus(const QString& text);
    void finishOperation(const QString& message = {});
    void failOperation(const QString& errorMessage);

    void setIndeterminate(bool indeterminate);
    void setCancellable(bool cancellable);
    bool wasCancelled() const { return m_cancelled; }

    QString elapsedTimeStr() const;
    qint64 elapsedMs() const;

    void setShowElapsedTime(bool show);
    void setShowETA(bool show);
    void setAutoHide(bool autoHide, int delayMs = 2000);

signals:
    void cancelRequested();
    void operationFinished();
    void operationFailed(const QString& error);

protected:
    virtual void setupUI();
    void showEvent(QShowEvent* e) override;
    void updateElapsedTime();

    QLabel* m_titleLabel = nullptr;
    QLabel* m_statusLabel = nullptr;
    QLabel* m_subStatusLabel = nullptr;
    QLabel* m_elapsedLabel = nullptr;
    QLabel* m_etaLabel = nullptr;
    QProgressBar* m_progressBar = nullptr;
    QPushButton* m_cancelButton = nullptr;
    QVBoxLayout* m_layout = nullptr;

    QElapsedTimer m_timer;
    bool m_cancelled = false;
    bool m_showElapsed = true;
    bool m_showETA = true;
    bool m_autoHide = false;
    int m_autoHideDelay = 2000;
    int m_totalSteps = 0;
    int m_currentStep = 0;
};

} // namespace DBExplorerUI
