
while getopts lw flag 
do
    case "${flag}" in
        l) 
            # Native Linux build
            mkdir -p build_linux
            cd build_linux
            cmake ../src/ -DCMAKE_BUILD_TYPE=Release
            cmake --build .
            cd ..
        ;;
        w) 
            # Cross-compile Windows build
            mkdir -p build_windows
            cd build_windows
            cmake ../src/ -DCMAKE_TOOLCHAIN_FILE=../windows_toolchain.cmake -DCMAKE_BUILD_TYPE=Release
            cmake --build .
            cd ..
        ;;
    esac
done





