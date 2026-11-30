@echo off
set GEODE_BINDINGS_REPO_PATH=C:\Users\Usuario\Documents\bindings
set ANDROID_NDK_ROOT=C:\AndroidNDK

echo Wait, configuring the project
if not exist build-android64 (
    cmake -B build-android64 -G Ninja -DCMAKE_TOOLCHAIN_FILE=%ANDROID_NDK_ROOT%\build\cmake\android.toolchain.cmake -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-23
)

echo Compiling...
cmake --build build-android64

echo Ready! Look in build-android64
pause