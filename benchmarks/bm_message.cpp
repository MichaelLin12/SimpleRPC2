#include "benchmark/benchmark.h"
#include <array>
#include <cstddef>
#include <cstring>
#include <memory>

static void BM_size_lifetime(benchmark::State& state)
{
    alignas(std::size_t) std::array<std::byte, 1024> a{};
    std::size_t f = a.size();
    std::memcpy(a.data(), &f, sizeof(f));
    for (auto _ : state)
    {
        std::size_t ptr = *std::start_lifetime_as<std::size_t>(a.data());
        benchmark::DoNotOptimize(ptr);
        benchmark::ClobberMemory();
    }
}

static void BM_memcpy(benchmark::State& state)
{
    alignas(std::size_t) std::array<std::byte, 1024> a{};
    std::size_t f = a.size();
    std::memcpy(a.data(), &f, sizeof(f));
    std::size_t buff = 0;
    for (auto _ : state)
    {
        std::memcpy(&buff, a.data(), sizeof(buff));
        benchmark::DoNotOptimize(buff);
        benchmark::ClobberMemory();
    }
}

BENCHMARK(BM_size_lifetime);
BENCHMARK(BM_memcpy);