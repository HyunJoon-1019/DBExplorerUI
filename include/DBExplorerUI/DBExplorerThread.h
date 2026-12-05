#pragma once

/**
 * @file DBExplorerThread.h
 * @brief 크로스 플랫폼 스레드 유틸리티 — MFC CWinThread/AfxBeginThread 대체.
 */

#include "DBExplorerUI_Global.h"
#include <QThread>
#include <QTimer>
#include <QObject>
#include <QString>
#include <QStringList>
#include <functional>
#include <memory>

namespace DBExplorerUI {

class DBEXPLORERUI_EXPORT DBExplorerThread {
public:
    static void runOnUI(std::function<void()> callback);
    static bool isUIThread();
    static void sleep(int ms);
};

class DBEXPLORERUI_EXPORT DBExplorerWorker : public QObject {
    Q_OBJECT
public:
    explicit DBExplorerWorker(QObject* parent = nullptr);
    ~DBExplorerWorker() override;

    bool isCancelled() const;
    void reportProgress(int current, int total, const QString& message = QString());
    void cancel();
    bool isRunning() const;

    static DBExplorerWorker* run(
        std::function<void(DBExplorerWorker* worker)> workFunc,
        std::function<void(bool success)> finishedFunc = nullptr);

    template<typename T>
    static DBExplorerWorker* runWithResult(
        std::function<T(DBExplorerWorker* worker)> workFunc,
        std::function<void(const T& result)> resultFunc) {
        
        auto workFuncVoid = [workFunc](DBExplorerWorker* w) -> void* {
            T* res = new T(workFunc(w));
            return static_cast<void*>(res);
        };
        auto resultFuncVoid = [resultFunc](void* ptr, bool cancelled) {
            if (!ptr) return;
            T* res = static_cast<T*>(ptr);
            if (!cancelled && resultFunc) resultFunc(*res);
            delete res;
        };
        return runWithResultInternal(workFuncVoid, resultFuncVoid);
    }

signals:
    void progressChanged(int current, int total, const QString& message);
    void finished(bool success);
    void cancelRequested();

private:
    static DBExplorerWorker* runWithResultInternal(
        std::function<void*(DBExplorerWorker*)> workFunc,
        std::function<void(void*, bool)> resultFunc);

    std::atomic<bool> m_cancelled{false};
    std::atomic<bool> m_running{false};
    QThread* m_thread = nullptr;
};

class DBEXPLORERUI_EXPORT DBExplorerTimer : public QObject {
    Q_OBJECT
public:
    explicit DBExplorerTimer(QObject* parent = nullptr);
    ~DBExplorerTimer() override;

    static DBExplorerTimer* create(int intervalMs, std::function<void()> callback);
    static void singleShot(int delayMs, std::function<void()> callback);

    void start();
    void stop();
    bool isActive() const;
    void setInterval(int ms);

signals:
    void timeout();

private:
    QTimer* m_timer = nullptr;
    std::function<void()> m_callback;
};

} // namespace DBExplorerUI
