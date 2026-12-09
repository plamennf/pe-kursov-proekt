#!/bin/bash

# First argument selects the build type, defaults to debug
BuildDebug=${1:-1}

mkdir -p build
pushd build > /dev/null

CompilerFlags=(-ffast-math -fno-trapping-math -g -Wall -Wno-write-strings -std=c++20
               -I../external/include -I../tracy -ffunction-sections -fdata-sections)
Defines=(-DRENDER_OPENGL -DOS_LINUX -DCOMPILER_GCC)
LinkerFlags=(-Wl,--gc-sections -Wl,-rpath,'$ORIGIN' -L../external/lib)
Libs=(-lGL -ldl -lpthread -lm)

if [ "$BuildDebug" = "1" ]; then
    CompilerFlags=(-O0 -fno-inline -DTRACY_ENABLED "${CompilerFlags[@]}")
    Defines=(-D_DEBUG -DBUILD_DEBUG -DPFNGE_DEBUG "${Defines[@]}")
    LinkerFlags=(-L../external/lib/Debug "${LinkerFlags[@]}")
else
    CompilerFlags=(-O2 "${CompilerFlags[@]}")
    Defines=(-DNDEBUG -DBUILD_RELEASE -DUSE_PACKAGE "${Defines[@]}")
    LinkerFlags=(-L../external/lib/Release "${LinkerFlags[@]}")
fi

g++ "${CompilerFlags[@]}" "${Defines[@]}" ../src/*.cpp -o pekp "${LinkerFlags[@]}" "${Libs[@]}"

popd > /dev/null
