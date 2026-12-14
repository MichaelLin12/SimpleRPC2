#include "benchmark/benchmark.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>

static void BM_size_lifetime(benchmark::State& state)
{
    alignas(std::uint16_t) std::array<std::byte, 1024> a{};
    std::uint16_t f = static_cast<std::uint16_t>(a.size());
    std::memcpy(a.data(), &f, sizeof(f));
    for (auto _ : state)
    {
        std::size_t ptr = static_cast<std::size_t>(
            *std::start_lifetime_as<std::uint16_t>(a.data()));
        benchmark::DoNotOptimize(a);
        benchmark::DoNotOptimize(a.data());
        benchmark::DoNotOptimize(ptr);
        benchmark::ClobberMemory();
    }
}

static void BM_memcpy(benchmark::State& state)
{
    std::array<std::byte, 1024> a{};
    std::uint16_t f = static_cast<std::uint16_t>(a.size());
    std::memcpy(a.data(), &f, sizeof(f));
    std::uint16_t buff = 0;
    for (auto _ : state)
    {
        std::memcpy(&buff, a.data(), sizeof(buff));
        benchmark::DoNotOptimize(a);
        benchmark::DoNotOptimize(a.data());
        benchmark::DoNotOptimize(buff);
        benchmark::ClobberMemory();
    }
}

BENCHMARK(BM_size_lifetime);
BENCHMARK(BM_memcpy);