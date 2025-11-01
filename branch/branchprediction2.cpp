#include <algorithm>
#include <random>
#include "ScopedTimer.h"

struct Coordinate {
    int x;
    int y;
};

constexpr size_t VectorSize = 1000;
constexpr size_t Iterations = 10;

int main()
{
    Coordinate Coordinates[VectorSize][VectorSize];

    for (int x = 0; x < VectorSize; ++x)
    {
        for (int y = 0; y < VectorSize; ++y)
        {
            Coordinates[x][y] = {x, y};
        }
    }

    long long DurationYX = 0;
    long long DurationXY = 0;

    for (size_t Iter = 0; Iter < Iterations; ++Iter)
    {
        {
            long long TempDuration = 0;
            {
                ScopedTimer Timer("evaluate x then y", &TempDuration);
                volatile long long Sum = 0;

                for (size_t x = 0; x < VectorSize; ++x)
                {
                    for (size_t y = 0; y < VectorSize; ++y)
                    {
                        // x가 바뀌어야지 분기가 바뀜
                        if ( (x & 1) == 0 )
                        {
                            if ( (y & 1) == 0 )
                            {
                                Sum += Coordinates[x][y].x;
                            }
                        }
                    }
                }
                std::cout << "evaluate x then y (iter " << Iter << "): " << (long long)Sum << "\n";
            }
            DurationXY += TempDuration;
        }

        {
            long long TempDuration = 0;
            {   
                ScopedTimer Timer("evaluate y then x", &TempDuration);
                volatile long long Sum = 0;
                
                for (size_t x = 0; x < VectorSize; ++x)
                {
                    for (size_t y = 0; y < VectorSize; ++y)
                    {
                        // if문에 들어올 때마다 분기가 매번 바뀜
                        if ( (y & 1) == 0 )
                        {
                            if ( (x & 1) == 0 )
                            {
                                Sum += Coordinates[x][y].x;
                            }
                        }
                    }
                }
                // Prevent optimization by observing Sum
                std::cout << "evaluate y then x (iter " << Iter << "): " << (long long)Sum << "\n";
            }
            DurationYX += TempDuration;
        }
    }

    std::cout << "Average time for evaluate x then y: " << (DurationXY / Iterations) << " microseconds.\n";
    std::cout << "Average time for evaluate y then x: " << (DurationYX / Iterations) << " microseconds.\n";

    return 0;
}