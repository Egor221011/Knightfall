KNIGHTFALL  (C++ game)

WINDOWS PC
  Open the Windows folder and double-click Knightfall.exe. Nothing to install.
  If Windows says "Windows protected your PC": More info > Run anyway.
  Keys: WASD move, Space roll, J/K/click attack and parry, Esc pause.

iPHONE
  iPhones cannot run .exe files, so there is a web version (the same C++ code,
  compiled to WebAssembly). It is one file: iPhone/index.html.
  It must be put on a website to open on a phone (opening the file directly from
  the Files app will not work). Easiest free way:
    1. Go to https://app.netlify.com/drop on a computer
    2. Drag the iPhone folder onto the page
    3. Open the link it gives you in Safari on your iPhone
    4. Turn the phone sideways. Share > Add to Home Screen to get an icon.
  (GitHub Pages or any web host works too.)
  Controls: left thumb = move, ROLL and ATTACK buttons, II = pause.

ACCOUNTS AND PROGRESS
  Register on the first screen. Progress saves automatically every wave.
  PC: saved in %APPDATA%\Knightfall.  iPhone: saved inside Safari on that phone
  (do not clear Safari website data). PC and phone accounts are separate.

SOURCE CODE (Source folder)
  src/main.cpp is the start. Windows build: cmake -B build && cmake --build build
  Web build: see Source/web/build.sh (needs Emscripten and raylib 5.0).
