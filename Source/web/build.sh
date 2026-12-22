#!/bin/sh
set -e
R=${RAYLIB:-/tmp/raylib-web/src}
mkdir -p web/out
em++ -std=c++17 -O2 src/main.cpp -I$R $R/libraylib.a -o web/out/index.html --shell-file web/shell.html \
  -DPLATFORM_WEB -sUSE_GLFW=3 -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2 -sSINGLE_FILE=1 \
  -sALLOW_MEMORY_GROWTH=1 -sINITIAL_MEMORY=134217728 -sTOTAL_STACK=2097152 -sFORCE_FILESYSTEM=1 \
  -sEXPORTED_RUNTIME_METHODS=ccall,FS -sEXPORTED_FUNCTIONS=_main,_malloc,_free -sENVIRONMENT=web -sMINIFY_HTML=0
