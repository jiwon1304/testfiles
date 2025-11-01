#include <algorithm>
#include <random>
#include "ScopedTimer.h"

using Type = int;
using VectorType = std::vector<Type>;

constexpr size_t VectorSize = 1000000;
constexpr size_t Iterations = 10;

size_t CountOver(const VectorType& InVector, size_t Num)
{
    size_t Count = 0;
    for (const auto& Element : InVector)
    {
        if (Element > Num)
        {
            ++Count;
        }
    }
    return Count;
}

size_t SumOver(const VectorType& InVector, size_t Num)
{
    size_t Sum = 0;
    for (const auto& Element : InVector)
    {
        if (Element > Num)
        {
            Sum += Element;
        }
    }
    return Sum;
}

size_t RandomBranch(const VectorType& InVector, size_t Num)
{
    size_t Result = 0;
    static std::mt19937 rng(42);
    static std::uniform_int_distribution<int> dist(0, 1);
    for (const auto& Element : InVector)
    {
        if (dist(rng))
        {
            Result += 1;
        }
        else
        {
            Result += 0;
        }
    }
    return Result;
}

int main()
{
    VectorType Unsorted(VectorSize);

    // Initialize random number generator
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<Type> dist(0, VectorSize);
    std::generate(Unsorted.begin(), Unsorted.end(), [&]() { return dist(rng); });

    VectorType Sorted = Unsorted;
    std::sort(Sorted.begin(), Sorted.end());
    
    volatile size_t CountUnsorted = 0;
    volatile size_t CountSorted = 0;

    using CompareFuncType = size_t(*)(const VectorType&, size_t);
    CompareFuncType CompareFunc = SumOver;

    long long DurationUnsorted = 0;
    long long DurationSorted = 0;
    for (int i = 0; i < Iterations; ++i)
    {
        {
            VectorType UnsortedCopy = Unsorted; // Prevent any caching effects
            long long tempDuration = 0;
            {
                ScopedTimer Timer("Unsorted Vector", &tempDuration);
                CountUnsorted = CompareFunc(UnsortedCopy, VectorSize / 2);
            }
            DurationUnsorted += tempDuration;
            // std::cout << "Count in Unsorted Vector: " << CountUnsorted << "\n";
        }
        
        {
            VectorType SortedCopy = Sorted; // Prevent any caching effects
            long long tempDuration = 0;
            {
                ScopedTimer Timer("Sorted Vector", &tempDuration);
                CountSorted = CompareFunc(SortedCopy, VectorSize / 2);
            }
            DurationSorted += tempDuration;
            // std::cout << "Count in Sorted Vector: " << CountSorted << "\n";
        }
    }

    std::cout << "Average time for Unsorted Vector: " << (DurationUnsorted / Iterations) << " microseconds.\n";
    std::cout << "Average time for Sorted Vector: " << (DurationSorted / Iterations) << " microseconds.\n";

    return 0;
}