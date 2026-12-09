@echo off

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

REM rc.exe /fo app.res ..\app.rc

set CompilerFlags= /Oi /fp:fast /fp:except- /Zi /FC /nologo /W3 /I ..\external\include /std:c++20 /Zc:strictStrings- /EHsc /I ..\tracy
set Defines= /D_CRT_SECURE_NO_WARNINGS /DRENDER_OPENGL /DOS_WINDOWS /DCOMPILER_MSVC /DUNICODE /D_UNICODE
set LinkerFlags= /opt:ref /incremental:no /LIBPATH:"..\external\lib"
set Libs= user32.lib gdi32.lib opengl32.lib

if %BuildDebug%==1 set CompilerFlags= /Od /Ob0 /MTd /DTRACY_ENABLED %CompilerFlags%
if %BuildDebug%==0 set CompilerFlags= /O2 /Ob2 /MT %CompilerFlags%

if %BuildDebug%==1 set Defines= /D_DEBUG /DBUILD_DEBUG /DPFNGE_DEBUG %Defines%
if %BuildDebug%==0 set Defines= /DNDEBUG /DBUILD_RELEASE /DUSE_PACKAGE %Defines%

if %BuildDebug%==1 set LinkerFlags= /LIBPATH:"..\external\lib\Debug" /subsystem:console %LinkerFlags%
if %BuildDebug%==0 set LinkerFlags= /LIBPATH:"..\external\lib\Release" /subsystem:console %LinkerFlags%

cl %CompilerFlags% %Defines%  /Fe:"pekp" ..\src\*.cpp /link %LinkerFlags% %Libs%
REM app.res

del *.obj

popd
