# CS26B Tetris Project

**Name:** Jayyhan Suleman

**Roll Number:** BSCS26002

**Deadline:** 01 January 2027

---

## About

Play the classic Tetris game and understand how it is played and all of its rules. Then
use the boilerplate code here to design your own implementation and the interface of the
game in C++. The helper files open a window, show your `Picture`, and read the keyboard
and mouse. Everything else is up to you.
Read `manual/manual.pdf` for the full project description.

## Files

| File | What it is |
|------|------------|
| `picture.h` | The `Picture` struct that the window shows. You may change and extend it. |
| `helper.h`, `helper.cpp` | Helper functions for the window, keyboard, mouse and time. **Do not change these.** |
| `tetris.cpp` | A minimal `main()` that opens the window and shows the main loop. Start your project here. |

## 1. Install raylib (once)

**Windows**
1. Download the raylib installer from https://www.raylib.com (click *Download*; if a donation box appears you can skip it).
2. Run it and keep the default folder `C:\raylib`. It also installs a `g++` compiler (w64devkit).

**macOS**
1. Install Homebrew from https://brew.sh if you do not have it.
2. Run: `brew install raylib`

**Linux**
- Fedora: `sudo dnf install raylib-devel`
- Arch: `sudo pacman -S raylib`
- Ubuntu / Debian / WSL (build from source):
  ```
  sudo apt install build-essential git libasound2-dev libx11-dev libxrandr-dev libxi-dev libgl1-mesa-dev libglu1-mesa-dev libxcursor-dev libxinerama-dev libwayland-dev libxkbcommon-dev
  git clone --depth 1 https://github.com/raysan5/raylib.git
  cd raylib/src
  make PLATFORM=PLATFORM_DESKTOP
  sudo make install
  ```

## 2. Compile and run

**Windows**: open `C:\raylib\w64devkit\w64devkit.exe`, `cd` into your project folder, then:
```
g++ tetris.cpp helper.cpp myfuncs.cpp -o tetris_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./tetris_app.exe
```

**macOS**: open Terminal, `cd` into your project folder, then:
```
g++ -std=c++17 tetris.cpp helper.cpp myfuncs.cpp-o tetris_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./tetris_app
```

**Linux**: open a terminal, `cd` into your project folder, then:
```
g++ -std=c++17 tetris.cpp helper.cpp myfuncs.cpp -o tetris_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./tetris_app
```

If you add your own `.cpp` files, add them to the command, e.g. `g++ tetris.cpp helper.cpp board.cpp ...`

## Common problems

| Problem | Fix |
|---------|-----|
| `raylib.h: No such file or directory` | raylib is not installed, or the `-I`/`-L` paths in the command are wrong. |
| `undefined reference to display(...)` | You forgot `helper.cpp` (or one of your files) in the `g++` command. |
| Program crashes at start | A `Picture` declared inside a function, or passed without `&`. Make it global. |
| Program crashes when a piece reaches the edge | You are writing outside the picture or the board array. Check bounds. |
| One key press moves or rotates the piece many times | Use `is_key_pressed` instead of `is_key_down`. |
| Pieces fall faster or slower on another computer | Use `get_time()` for the fall timing instead of counting frames. |

## Submission

Put your roll number in a comment at the very top of **every** file you write (e.g. `// Roll number: 26XXXXX`).
Leave the helper files unchanged; they do not need it. Keep all your source files (`.cpp`/`.h`, including the helper files)
in a Git repository and push it to GitHub. **Submit the link to your repository** before the deadline.
Make sure the repository is accessible to the course staff. Do not commit `.exe` or other compiled files.

**Commit frequently.** Your commit history is used to see how your project progressed, and
**regular, meaningful commits carry marks**. A project pushed in one or two commits at the end
will lose these marks.

---

## My Project (fill this in)

**How to use my program (controls):**

𝐌𝐨𝐯𝐞 𝐛𝐥𝐨𝐜𝐤 𝐥𝐞𝐟𝐭/𝐫𝐢𝐠𝐡𝐭   -   𝐋𝐞𝐟𝐭/𝐑𝐢𝐠𝐡𝐭 𝐚𝐫𝐫𝐨𝐰  

𝐑𝐨𝐭𝐚𝐭𝐞 𝐛𝐥𝐨𝐜𝐤          -   𝐔𝐩 𝐚𝐫𝐫𝐨𝐰 

𝐇𝐚𝐫𝐝 𝐝𝐫𝐨𝐩           -   𝐃𝐨𝐰𝐧 𝐚𝐫𝐫𝐨𝐰 

𝐑𝐞𝐬𝐭𝐚𝐫𝐭              -   𝐄𝐍𝐓𝐄𝐑 

𝐏𝐚𝐮𝐬𝐞               -   𝐒𝐩𝐚𝐜𝐞 

𝐐𝐮𝐢𝐭                -   𝐐
 

**Features that work:**
Rotation
Left right movement
Fast down
Restart
Pause
Score
Highscore
Gameover


**Extra features (bonus):**
Start menu
Pause menu
Restart capability
Next/ UPcoming block
Highscores
Buttons for START, UNPAUSE, RESTART, GAME OVER (ie restart)


**Known problems / things that do not work:**
No gameover screen. Left/right movement of tetris blocks is once per press, instead of longpress. No rotation at edge.