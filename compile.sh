if [ $1 == "-run" ]; then

	gcc main.c -o main -I./src/ -I./test/ -L./ -lico -I./build-gnu/include -L./build-gnu/lib

	./main ./assets/favicon.ico

elif [ $1 == "-build" ]; then
	rm -rf build-gnu

	mkdir build-gnu

	cmake . -B build-gnu -DCMAKE_INSTALL_PREFIX=$(pwd)/build-gnu \
		-DCMAKE_C_FLAGS="-g0 -Os -s" -DCMAKE_CXX_FLAGS="-g0 -Os -s" \
		-DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON \
		-DCMAKE_BUILD_TYPE=Release

	cmake --build build-gnu -j$(nproc)

	cmake --install build-gnu
fi
 