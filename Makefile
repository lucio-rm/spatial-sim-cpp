debug:
	cmake -B build/debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
	cmake --build build/debug && ctest --test-dir build/debug --output-on-failure

release:
	cmake -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release
	cmake --build build/release && ctest --test-dir build/release --output-on-failure

