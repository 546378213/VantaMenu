@echo off
set GEODE_BINDINGS_REPO_PATH=C:\Users\Usuario\Documents\bindings
if not exist build (
    cmake -B build -G Ninja
)
cmake --build build
pause