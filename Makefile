
configure:
	cmake -B build --preset default

build-release:
	cmake --build --preset release --parallel

build-debug:
	cmake --build --preset debug --parallel

build-asan:
	cmake --build --preset asan --parallel

build-tsan:
	cmake --build --preset tsan --parallel

docs:
	cmake --build build --target docs

test: build-debug
	cd build/tests && ctest && cd ../..

benchmark: build-release
	./build/benchmarks/Release/bench --benchmark_repetitions=20 --benchmark_report_aggregates_only=true