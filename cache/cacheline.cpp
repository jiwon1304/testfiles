#include <thread>
#include <chrono>
#include <cstdint>
#include <cstddef>
#include <random>
#include <atomic>
#include "ScopedTimer.h"

// 실험 1: Split Cache Line Access (단일 스레드)
// Cache line을 걸치는 변수 vs 걸치지 않는 변수
#pragma pack(push, 1)
struct alignas(64) FInsideCacheLine {
    uint8_t Padding[60];
    uint32_t Value;  // offset 60-63: 한 cache line 안에
    uint8_t ExtraPadding[2];
};
#pragma pack(pop)

#pragma pack(push, 1) 
struct alignas(64) FAcrossCacheLine {
    uint8_t Padding[62];
    uint32_t Value;  // offset 62-65: cache line 경계를 걸침
};
#pragma pack(pop)

// 전역 변수 (cache line 정렬 보장)
alignas(64) FInsideCacheLine InsideCacheLine = {};
alignas(64) FAcrossCacheLine AcrossCacheLine = {};

// 캐시 flush용 큰 배열 (L3 캐시보다 크게: 보통 수MB~수십MB)
constexpr size_t CacheFlushSize = 64 * 1024 * 1024 / sizeof(int); // 64MB
int CacheFlushArray[CacheFlushSize];

constexpr size_t NumAccess = 100000000;
constexpr size_t NumIterations = 5;

// 캐시 무효화 함수 - 큰 배열을 순회하며 캐시 덮어쓰기
void FlushCache()
{
    volatile int sink = 0;
    for (size_t i = 0; i < CacheFlushSize; i += 64 / sizeof(int))  // 캐시라인 단위로 점프
    {
        sink += CacheFlushArray[i];
    }
}

// Split load/store 측정 함수
void BenchmarkInsideCacheLine()
{
    volatile uint32_t sink = 0;
    for (size_t i = 0; i < NumAccess; ++i)
    {
        InsideCacheLine.Value += 1;
        sink = InsideCacheLine.Value;  // 강제로 메모리 접근
    }
}

void BenchmarkAcrossCacheLine()
{
    volatile uint32_t sink = 0;
    for (size_t i = 0; i < NumAccess; ++i)
    {
        AcrossCacheLine.Value += 1;
        sink = AcrossCacheLine.Value;  // 강제로 메모리 접근
    }
}


int main()
{
    std::cout << "=== Split Cache Line Performance Test ===\n";
    std::cout << "Testing cache line boundary crossing impact...\n\n";
    
    long long DurationInside = 0;
    long long DurationAcross = 0;

    for (size_t Iter = 0; Iter < NumIterations; ++Iter)
    {
        // 각 측정 전에 캐시 초기화
        FlushCache();
        
        {
            long long TempDuration = 0;
            {
                ScopedTimer Timer("Inside Cache Line", &TempDuration);
                BenchmarkInsideCacheLine();
            }
            DurationInside += TempDuration;
            std::cout << "Iteration " << Iter << " (Inside): " << TempDuration << " us\n";
        }

        // 두 번째 측정 전에도 캐시 초기화
        FlushCache();
        
        {
            long long TempDuration = 0;
            {
                ScopedTimer Timer("Across Cache Line", &TempDuration);
                BenchmarkAcrossCacheLine();
            }
            DurationAcross += TempDuration;
            std::cout << "Iteration " << Iter << " (Across): " << TempDuration << " us\n";
        }
    }

    std::cout << "\n=== Results ===\n";
    std::cout << "Average time for Inside Cache Line: " << (DurationInside / NumIterations) << " microseconds.\n";
    std::cout << "Average time for Across Cache Line: " << (DurationAcross / NumIterations) << " microseconds.\n";
    
    double slowdown = (double)DurationAcross / DurationInside;
    std::cout << "Slowdown ratio: " << slowdown << "x\n";

    return 0;
}