@echo off
setlocal enabledelayedexpansion

REM Check if a command line argument was passed
if "%~1"=="" (
    REM No argument, keep the default value
    set BuildDebug=1
) else (
    REM Use the value passed as argument
    set BuildDebug=%~1
)

if not exist build mkdir build
pushd build

REM -ffunction-sections/-fdata-sections + --gc-sections is the GCC equivalent of /opt:ref
set CompilerFlags=-ffast-math -fno-trapping-math -g -Wall -Wno-write-strings -std=c++20 -I..\external\include -I..\tracy -ffunction-sections -fdata-sections
set Defines=-D_CRT_SECURE_NO_WARNINGS -DRENDER_OPENGL -DOS_WINDOWS -DCOMPILER_GCC -DUNICODE -D_UNICODE
set LinkerFlags=-Wl,--gc-sections -static-libgcc -static-libstdc++
set Libs=-luser32 -lgdi32 -lopengl32

if %BuildDebug%==1 (
    set CompilerFlags=-O0 -fno-inline -DTRACY_ENABLED !CompilerFlags!
    set Defines=-D_DEBUG -DBUILD_DEBUG -DPFNGE_DEBUG !Defines!
    set LinkerFlags=-L..\external\lib\Debug -mconsole !LinkerFlags! -L..\external\lib
    REM Tracy needs these on Windows
    set Libs=!Libs! -lws2_32 -ldbghelp
)
if %BuildDebug%==0 (
    set CompilerFlags=-O2 !CompilerFlags!
    set Defines=-DNDEBUG -DBUILD_RELEASE -DUSE_PACKAGE !Defines!
    set LinkerFlags=-L..\external\lib\Release -mconsole !LinkerFlags! -L..\external\lib
)

REM Collect every .cpp file explicitly, MinGW doesn't always expand wildcards itself
set Sources=
for %%f in (..\src\*.cpp) do set Sources=!Sources! %%f

g++ !CompilerFlags! !Defines! !Sources! -o pekp.exe !LinkerFlags! !Libs!

popd
endlocal
