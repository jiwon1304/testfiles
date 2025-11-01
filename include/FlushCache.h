#include <cstddef>

void FlushCache()
{
    constexpr size_t CacheFlushSize = 64 * 1024 * 1024 / sizeof(int); // 64MB
    static int CacheFlushArray[CacheFlushSize];

    volatile int sink = 0;
    for (size_t i = 0; i < CacheFlushSize; i += 64 / sizeof(int))  // 캐시라인 단위로 점프
    {
        sink += CacheFlushArray[i];
    }
};