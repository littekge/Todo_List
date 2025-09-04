# Native Linux build
mkdir -p build_linux
cd build_linux
cmake ../ -DCMAKE_BUILD_TYPE=Release
cmake --build .
cd ..

# Cross-compile Windows build
# mkdir -p build_windows
# cd build_windows
# cmake ../ -DCMAKE_TOOLCHAIN_FILE=../windows_toolchain.cmake -DCMAKE_BUILD_TYPE=Release
# cmake --build .
# cd ..
