#include <chrono>
#include <thread>

// ---------------------------------------------
// 두 스레드를 동시에 시작시키기 위한 간단한 스타트 게이트
// (원자 타입 없이 일정 시각까지 대기한 뒤 시작)
// ---------------------------------------------
template <typename F1, typename F2>
long long run_two_threads(const char* label, F1&& f1, F2&& f2) {
    long long duration = 0;
    // 50ms 뒤를 시작 시각으로 설정하여 두 스레드의 시작 시점을 맞춤
    auto start_at = std::chrono::steady_clock::now() + std::chrono::milliseconds(50);

    auto wrap = [&](auto&& f){
        // 시작 시간까지 대기
        while (std::chrono::steady_clock::now() < start_at) {
            std::this_thread::yield();
        }
        f();
    };

    {
        ScopedTimer t(label, &duration);
        std::thread t1(wrap, std::forward<F1>(f1));
        std::thread t2(wrap, std::forward<F2>(f2));
        t1.join();
        t2.join();
    }
    return duration;
}