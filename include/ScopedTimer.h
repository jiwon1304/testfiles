#include <chrono>
#include <iostream>

class ScopedTimer {
public:
    ScopedTimer(const char* name, long long* duration)
     : name_(name), start_(std::chrono::high_resolution_clock::now()), duration_(duration) {}
    ~ScopedTimer() {
        auto end = std::chrono::high_resolution_clock::now();
        *duration_ = std::chrono::duration_cast<std::chrono::microseconds>(end - start_).count();
        std::cout << name_ << " took " << *duration_ << " microseconds.\n";
    }
private:
    const char* name_;
    std::chrono::high_resolution_clock::time_point start_;
    long long* duration_;
};