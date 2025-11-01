#include <cstddef>
#include <cstdint>
#include <iomanip>

#include "ScopedTimer.h"
#include "TwoThread.h"
#include "FlushCache.h"

constexpr size_t Size = 1024 * 1024;
uint8_t LargeData[Size];

int main() {
    std::cout << "Cache line size: " << std::hardware_destructive_interference_size << " bytes\n";

    constexpr size_t NumTests = 19;
    long long Durations[NumTests] = {0};

    for (int iter = 0; iter < 5; ++iter) {
        std::cout << "-- Run " << (iter + 1) << " --\n";

        for (size_t test = 0; test < NumTests; ++test) {
            long long Duration = 0;
            
            size_t Stride = 1 << test;
            std::string SetName = "Stride : " + std::to_string(Stride) + " bytes";
            {
                ScopedTimer OneWayTimer(SetName.c_str(), &Duration);
                for (size_t i = 0; i < 100'000'000; ++i) {
                    size_t index = (i * Stride) % Size; // 1-way
                    LargeData[index] += 1;
                }
            }
            Durations[test] += Duration;
            FlushCache();
        }
    }

    std::cout << "\nAverage Duration over 5 runs:\n";
    // 출력 정렬을 위해 평균 시간의 최대 자릿수를 계산
    long long Avg[NumTests];
    long long MaxAvg = 0;
    for (size_t test = 0; test < NumTests; ++test) {
        Avg[test] = Durations[test] / 5;
        if (Avg[test] > MaxAvg) MaxAvg = Avg[test];
    }
    auto digits = [](long long v){ int d = 1; while (v >= 10) { v /= 10; ++d; } return d; };
    int widthDur = digits(MaxAvg);

    for (size_t test = 0; test < NumTests; ++test) {
        size_t stride = 1ull << test;
        std::cout << " Stride " << std::setw(7) << stride << " bytes: "
                  << std::setw(widthDur) << Avg[test] << " us\n";
    }

    return 0;
}