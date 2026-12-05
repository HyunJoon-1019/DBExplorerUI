#pragma once

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QElapsedTimer>
#include <QString>
#include <functional>
#include "DBExplorerUI_Global.h"

namespace DBExplorerUI {

// ═══════════════════════════════════════════════════════════════
// DBExplorerLoadingOverlay
// 전역 화면(또는 부모 위젯)을 덮는 반투명 로딩 오버레이
// - Glassmorphism 카드 패널
// - Dual-arc 스피너 (Primary + Accent 색상)
// - 경과 시간 표시 (mm:ss 또는 hh:mm:ss)
// - 다크/라이트 테마 자동 대응
// ═══════════════════════════════════════════════════════════════
class DBEXPLORERUI_EXPORT DBExplorerLoadingOverlay : public QWidget {
    Q_OBJECT
public:
    explicit DBExplorerLoadingOverlay(QWidget* parent = nullptr, const QString& text = "Loading...");
    ~DBExplorerLoadingOverlay() override;

    void setText(const QString& text);
    
    /// 취소 여부 확인
    bool isCanceled() const { return m_canceled; }
    
    // 이벤트를 가로채기 위한 필터
    bool eventFilter(QObject* obj, QEvent* event) override;
    
    // 표시 및 숨김 시 부모 크기에 맞춤
    void showOverlay();
    void hideOverlay();

    // 강제 이벤트 루프 처리용 타이머 ID
    void timerEvent(QTimerEvent* event) override;

signals:
    void canceled();

protected:
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    
private:
    void reposition();
    QString formatElapsed(qint64 ms) const;

private:
    QLabel* m_textLabel;
    QLabel* m_elapsedLabel;      // 경과 시간 표시
    QPushButton* m_cancelBtn;
    int m_processTimerId;
    int m_dotCount;
    int m_primaryAngle;          // 메인 스피너 회전 각도
    int m_secondaryAngle;        // 보조 스피너 회전 각도
    qreal m_pulsePhase;          // 펄스 애니메이션 위상
    bool m_canceled;             // 취소 플래그
    QString m_baseText;
    QElapsedTimer m_elapsedTimer; // 경과 시간 측정
};


// ═══════════════════════════════════════════════════════════════
// DBExplorerLoadingBlocker (RAII + Background Thread Helper)
// Scope 기반으로 DBExplorerLoadingOverlay의 생명주기를 안전하게 관리
// runBlocking()으로 blocking 작업을 워커 스레드에서 실행하면서
// 메인 스레드 이벤트 루프를 유지 (애니메이션, 취소 처리)
// ═══════════════════════════════════════════════════════════════
class DBEXPLORERUI_EXPORT DBExplorerLoadingBlocker : public QObject {
    Q_OBJECT
public:
    explicit DBExplorerLoadingBlocker(QWidget* parent, const QString& text = "Loading...", std::function<void()> onCancel = nullptr);
    ~DBExplorerLoadingBlocker() override;
    
    /// 취소 여부 확인
    bool isCanceled() const;

    /// blocking 작업을 워커 스레드에서 실행하고, 메인 스레드는 이벤트 루프 유지
    /// 작업이 완료되면 반환. 스피너 애니메이션과 취소 버튼이 정상 동작.
    void runBlocking(std::function<void()> work);

private:
    DBExplorerLoadingOverlay* m_overlay;
    std::function<void()> m_onCancel;
};

} // namespace DBExplorerUI
