#include "benchmark/benchmark.h"
#include <vector>

static void BM_size_lifetime(benchmark::State& state)
{
    std::vector<int> v(10);
    for (auto _ : state)
    {
        *std::start_lifetime_as<size_type>(buffer.data());
    }
}

BENCHMARK(BM_MyVectorPush);