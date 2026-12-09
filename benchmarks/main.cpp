#include "benchmark/benchmark.h"
#include <vector>

static void BM_MyVectorPush(benchmark::State& state)
{
    std::vector<int> v(10);
    for (auto _ : state)
    {
        for (int i = 0; i < 10; i++)
        {
            v.push_back(i);
        }
    }
}

BENCHMARK(BM_MyVectorPush);