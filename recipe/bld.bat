@echo on

mkdir build
cd build

set CMAKE_POLICY_VERSION_MINIMUM=3.5

REM Upstream tests remain disabled on Windows because current GTest requires
REM C++17, while libkml 1.3.0 uses standard-library APIs removed in C++17.
REM The libkml-devel output test builds and runs an installed consumer instead.
cmake -G "NMake Makefiles" ^
    -DCMAKE_INSTALL_PREFIX=%LIBRARY_PREFIX% ^
    -DBUILD_TESTING=OFF ^
    -DCMAKE_BUILD_TYPE=Release ^
    ..
if %ERRORLEVEL% neq 0 exit 1

cmake --build .
if %ERRORLEVEL% neq 0 exit 1

ctest --progress --output-on-failure
if %ERRORLEVEL% neq 0 exit 1

nmake install
if %ERRORLEVEL% neq 0 exit 1
