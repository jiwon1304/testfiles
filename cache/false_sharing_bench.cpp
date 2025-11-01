#include <chrono>
#include <cinttypes>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <thread>
#include <new>

#include "ScopedTimer.h"
#include "TwoThread.h"

static constexpr std::size_t CacheLineSize = std::hardware_destructive_interference_size;

// 설정값
static constexpr std::size_t kIterations = 100'000'000; // 스레드당 반복 횟수
static constexpr int kRuns = 5;                          // 측정 반복 횟수

// ---------------------------------------------
// 데이터 배치: false sharing 유발/회피 버전
// ---------------------------------------------

// 같은 캐시 라인에 두 변수가 놓이도록 인접 배치 (false sharing 유발)
struct alignas(CacheLineSize) FalseSharingStruct {
    volatile uint64_t Value1 = 0; // 0 - 7 바이트
    volatile uint64_t Value2 = 0; // 8 - 15 바이트
};

// 서로 다른 캐시 라인에 놓이도록 패딩 추가 (false sharing 회피)
struct alignas(CacheLineSize) NoFalseSharingStruct {
    volatile uint64_t Value1 = 0; // 0 - 7 바이트
    // 객체 크기가 최소 캐시 라인 크기가 되도록 패딩
    volatile uint8_t pad[CacheLineSize - sizeof(uint64_t)]; // 8 - 63 바이트
    // 여기까지 캐시 라인 (64 바이트)
    volatile uint64_t Value2 = 0; // 64 - 71 바이트
};

static FalseSharingStruct FalseSharingData;
static NoFalseSharingStruct NoFalseSharingData;

int main() {
    std::cout << "Cache line size: " << CacheLineSize << " bytes\n";

    // 주소 및 캐시 라인 배치 확인
    auto addr_f1 = reinterpret_cast<std::uintptr_t>(&FalseSharingData.Value1);
    auto addr_f2 = reinterpret_cast<std::uintptr_t>(&FalseSharingData.Value2);
    auto addr_n1 = reinterpret_cast<std::uintptr_t>(&NoFalseSharingData.Value1);
    auto addr_n2 = reinterpret_cast<std::uintptr_t>(&NoFalseSharingData.Value2);

    std::cout << " FalseSharing.Value1=0x" << std::hex << addr_f1 << std::dec << std::endl;
    std::cout << " FalseSharing.Value2=0x" << std::hex << addr_f2 << std::dec << std::endl;

    std::cout << " NoFalseSharing.Value1=0x" << std::hex << addr_n1 << std::dec << std::endl;
    std::cout << " NoFalseSharing.Value2=0x" << std::hex << addr_n2 << std::dec << std::endl;

    long long DurationFalse = 0;
    long long DurationNoFalse = 0;

    for (int r=0; r<kRuns; ++r) {
        std::cout << "-- Run " << (r+1) << " --\n";

        FalseSharingData.Value1 = 0;
        FalseSharingData.Value2 = 0;
        auto d1 = run_two_threads("False sharing",
            [](){ for (std::size_t i=0; i<kIterations; ++i) { auto v=FalseSharingData.Value1; FalseSharingData.Value1 = v+1; } },
            [](){ for (std::size_t i=0; i<kIterations; ++i) { auto v=FalseSharingData.Value2; FalseSharingData.Value2 = v+1; } }
        );
        // std::cout << "   카운터: " << FalseSharingData.Value1 << ", " << FalseSharingData.Value2 << "\n";
        DurationFalse += d1;

        NoFalseSharingData.Value1 = 0;
        NoFalseSharingData.Value2 = 0;
        auto d2 = run_two_threads("No false sharing",
            [](){ for (std::size_t i=0; i<kIterations; ++i) { auto v=NoFalseSharingData.Value1; NoFalseSharingData.Value1 = v+1; } },
            [](){ for (std::size_t i=0; i<kIterations; ++i) { auto v=NoFalseSharingData.Value2; NoFalseSharingData.Value2 = v+1; } }
        );
        // std::cout << "   카운터: " << NoFalseSharingData.Value1 << ", " << NoFalseSharingData.Value2 << "\n";
        DurationNoFalse += d2;
    }

    std::cout << "\n=== Result ===\n";
    std::cout << "False sharing average: " << (DurationFalse / kRuns) << " us\n";
    std::cout << "No false sharing average: " << (DurationNoFalse / kRuns) << " us\n";
    if (DurationNoFalse > 0) {
        double ratio = static_cast<double>(DurationFalse) / static_cast<double>(DurationNoFalse);
        std::cout << "ratio (false/no-false): " << std::fixed << std::setprecision(2) << ratio << "x\n";
    }
    return 0;
}
