# Member 2 GUI walkthrough

Private learning notes. Keep this file and everything under `build/` out of commits.

## 22 December 2026 — Increment 1 · Board rendering

**Checkpoint pending.** Karim confirmed the clean starting tree, `member-2-gui` and the fork remote. He handles every Git and GitHub operation. No commit or push has been reported. The eventual PR target is undecided.

On resumption, read the Member 2 master prompt, the current instructions, README and relevant local files again. Wait for Karim to confirm both commit and push and explicitly request the next increment. Keep each increment independently reviewable and maintain this record. The later permission to install necessary development tools applies within the user's stated limits.

### Evidence and scope

The previous conversation links were inaccessible. The master prompt supplied the decisions above. All three assignment pages were read and visually checked. Both public README views agreed with local ownership. The accessible upstream build, controller, board, window and test sources and the fork branch's board implementation showed no material discrepancy with the corresponding local starting files. Some raw files and the branch overview were inaccessible. Full remote parity is unverified.

Member 2 owns `src/gui/BoardWidget.*`, `src/gui/MainWindow.*` and `tests/test_m2.cpp`. Only **`src/gui/BoardWidget.cpp`** changed in the source tree. The controller, public headers, CMake, rules, AI and other team files remain unchanged.

### Requirements and sequence

| Assignment | Requirement | Evidence or remaining work |
|---|---|---|
| p. 1, sections 2 and 3.2 | Display 9 × 9 board, two pawns and two-square walls | [x] Drawn from state. Both wall orientations verified with an isolated fixture. |
| p. 1, sections 2 and 3.1 | Movement, jumps, wall constraints and a remaining path for each player | [ ] Member 1 supplies legality and pathfinding. The GUI must delegate decisions. |
| p. 1, section 3.2 | Intuitive pawn and wall controls, valid moves, prevent illegal actions | [ ] Map input to moves, then add legal highlights, wall feedback and rejection messages. |
| p. 1, sections 3.1 and 3.2 | Two local humans or a computer, turn, both wall counts, winner, reset | [ ] Basic controls and status already exist. Reset exercised. Finish messaging and validate complete games. |
| p. 2, section 3.3 | Choose Easy, Medium or Hard in computer mode | [ ] Selector exists. Verify mode changes and AI turns after input. Random is an existing additional option. Search and the two-second Hard limit belong to the AI team. |
| p. 2, sections 3.4–3.7 | Evaluation and experiments, README with screenshots and controls, 6–10 page report, 3–5 minute demo | [ ] Team deliverables. Show local play and all three computer levels. Provide GUI evidence when integrated. |
| p. 2, section 4 | Meaningful contributions, separation of concerns and originality | [ ] Review and explain the work before committing. The brief requires understanding by every member. Cited code that falls under the originality restriction receives no credit for that part. |
| p. 3, sections 5–7 | GUI accounts for 15% of the grade. Optional bonus features are separate. | [ ] Final usability and integration review. No bonus scope assumed. |

One member submits the team report on the LMS by 24 December 2026 at 11:59 PM Cairo time. Include member names and IDs on the first page, repository and demo links in the report, and the demo link in the README. The brief lists no oral discussion. Use the explanation below to check understanding.

**Proposed order**

1. [x] Board geometry and rendering. Await manual checkpoint.
2. [ ] Map clicks to pawn destinations and wall anchors using the same geometry and controller.
3. [ ] Show legal destinations, preview walls and handle invalid input and disabled turns.
4. [ ] Refine mode selection, thinking, turn, inventory, winner and reset feedback.
5. [ ] Validate integrated games and resizing, review usability, and collect final evidence.

### Environment and baseline

The project specifies C++17, CMake 3.16 or newer, Qt 6 Widgets and AUTOMOC. Qt Core and Gui are transitive dependencies. The test targets link only to `core`. The Windows x64 kit follows [Qt's Windows compiler matrix](https://doc.qt.io/qt-6.10/windows.html) and [Qt's CMake guide](https://doc.qt.io/qt-6.10/cmake-get-started.html).

| Component | Action and purpose |
|---|---|
| Visual Studio 2022 Build Tools | Reused bundled CMake and CTest 3.31.6-msvc6 and Ninja 1.12.1. |
| Existing toolchains | The Qt Creator kit path was stale. Legacy MinGW 6.3 failed to start. MSVC was present but the expected Windows SDK headers were missing. Left them unchanged. |
| Qt Base 6.10.1 | Extracted the portable x64 MinGW package into `%LOCALAPPDATA%\QuoridorTools` for Widgets, Core, Gui, moc and Windows platform support. |
| MinGW-w64 13.1.0 | Extracted into `%LOCALAPPDATA%\QuoridorTools\compiler\Tools\mingw1310_64` to match Qt's GCC build. Verified `x86_64-w64-mingw32`, qmake and moc. |
| Verification tools | Reused Python 3.14.6 for the Qt linter and the application launch check. No extra project dependency. |

Downloads used the [Qt Base archive listing](https://download.qt.io/online/qtsdkrepository/windows_x86/desktop/qt6_6101/qt6_6101/qt.qt6.6101.win64_mingw/) and [MinGW archive listing](https://download.qt.io/online/qtsdkrepository/windows_x86/desktop/tools_mingw1310/qt.tools.win64_mingw1310/). Connection timeouts required Qt-listed mirrors and a ranged compiler download. Both archives were verified against the published SHA-256 values before extraction. The two archives remain in the tools directory. Temporary download parts were removed. PATH changes were process-local. No permanent settings, licenses or shared project files were changed.

**Reproduce from the repository root in a fresh PowerShell session** using the installed locations below. The final command opens the game.

```powershell
$kit = "$env:LOCALAPPDATA\QuoridorTools"
$qt = $kit
$cmakeTools = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\2022\BuildTools\Common7\IDE\CommonExtensions\Microsoft\CMake"
$env:Path = "$kit\compiler\Tools\mingw1310_64\bin;$qt\bin;$cmakeTools\CMake\bin;$cmakeTools\Ninja;$env:Path"
cmake -S . -B build -G Ninja "-DCMAKE_PREFIX_PATH=$qt" -DCMAKE_BUILD_TYPE=Release
if ($LASTEXITCODE -ne 0) { throw 'Configure failed' }
cmake --build build --config Release --parallel 4
if ($LASTEXITCODE -ne 0) {throw 'Build failed'}
ctest --test-dir build -C Release --output-on-failure
if ($LASTEXITCODE -ne 0) { throw 'Tests failed' }
.\build\quoridor.exe
```

The baseline Release build completed and all five CTest programs exited successfully. All five were empty placeholders. CMake reported missing optional WrapVulkanHeaders. This did not block Qt Widgets so no Vulkan SDK was installed.

### How the board works

Previously, `BoardWidget::paintEvent` drew a placeholder sentence. The existing widget has a minimum size of 600 × 600 and tracks mouse movement. The mouse handlers remain placeholders at this checkpoint.

| Function in `src/gui/BoardWidget.cpp` | What to explain |
|---|---|
| `BoardGeometry::BoardGeometry` | Use the shorter dimension to keep cells square. Center the occupied span independently on both axes. |
| `BoardGeometry::cell` | Columns increase x and rows increase y. Row zero is at the top. `QRectF` retains fractional coordinates during resizing. |
| `BoardGeometry::wall` | Use the upper-left cell of a 2 × 2 group as the anchor. Horizontal walls start below it and vertical walls start to its right. |
| `drawGrid` | Draw a frame, recessed channels and 81 light tiles with a shallow lower edge. |
| `drawWalls` and its local `drawWall` lambda | Read both 8 × 8 arrays. Inset the outline by half its stroke width because a pen straddles its path. |
| `drawPawns` | Draw both players from the two row and column arrays. Center a white player number on each disc so color is optional for identification. |
| `BoardWidget::paintEvent` | Read a const state reference, create a local antialiased `QPainter`, paint the background and layer grid, walls and pawns. |

**Worked example.** Pitch means the distance between adjacent cell origins. For a 600 × 600 widget the pitch is 600 / 10 = 60. The gap is 60 / 6 = 10 and a tile is 50 wide. The span is 9 × 50 + 8 × 10 = 530, so the first tile starts at (35, 35). Player 1 starts at row 8, column 4, centered at (300, 540). Player 2 is centered at (300, 60). A wall spans 50 + 10 + 50 = 110. At anchor (7, 7) the horizontal rectangle is (455, 505, 110, 10) and the vertical one is (505, 455, 10, 110). Both end at the grid boundary of 565. In an 800 × 600 widget the same grid moves 100 units to the right.

The geometry is private to this translation unit. Recomputing a handful of scalar values at paint time avoids a stale resize cache. Future hit testing can reuse it. The native toolbar and status bar keep their existing behavior.

**Event flow.** `MainWindow::MainWindow` connects `GameController::changed` to a status update and `board->update()`. [QWidget::update](https://doc.qt.io/qt-6.10/qwidget.html#update) schedules a paint event. The next paint reads the current state. A future board click will call `humanMove`, which rejects AI turns, finished games and illegal moves. An accepted move reaches `play`, then `GameState::apply`, then `changed`. The controller already starts the AI worker when needed and ignores stale results after reset. Drawing owns no game history, worker or timer.

### Validation log

- **Final Release build passed.** Three compile-time assertions check centering and the last horizontal and vertical anchors. They run during compilation even when `NDEBUG` disables runtime asserts.
- **CTest passed 5/5 again.** The placeholder `tests/test_m2.cpp` cannot exercise a widget under the existing core-only link. No CMake change was needed. The separate check below uses the existing GUI objects and a compiler input stream.
- **Native executable passed.** The initial Windows `WaitForInputIdle` probe failed on the console executable. A second probe located the process's 600 × 651 Qt window, received a response, requested a normal close and observed exit code 0.
- **Native widget checks passed.** Each of three window sizes checked 81 tiles, all 64 anchors in both orientations, a controller move to (7, 4), and an identical board image after clicking New game programmatically. The actual board sizes were 600 × 609, 1000 × 668 and 643 × 859. The board stayed square and centered with readable numbers. White number contrast was about 6.74:1 and 6.45:1 against the two pawn faces.
- **Wall fixture passed.** A separate in-memory state displayed two horizontal and two vertical walls at the corners. The initial pixel check incorrectly expected empty space where another wall crossed the sample line. The corrected check accounts for all four walls. An inset outline improves separation from tiles.
- **Rendering environment.** The offscreen plugin initially produced missing glyph boxes across the UI. The Windows platform plugin rendered the text correctly. The final screenshots came from native Qt widget grabs with the window kept off the desktop.
- **Limits.** `Rules::wallMoves` still returns an empty vector and `stubPawnMoves` ignores walls and jumps. AI implementations are placeholders. No wall was placed through gameplay. No pointer moves, keyboard navigation, full AI games or OS large-font settings were tested in this increment.

**Local evidence** · [Compact](build/window-600.png) · [Wide](build/window-1000.png) · [Tall](build/window-643.png) · [Synthetic walls](build/fixture.png)

**Manual check.** Run the app, resize it wide and tall, and confirm that all nine rows and columns remain visible with Player 2 at the top center and Player 1 at the bottom center. New game should restore the initial board and both counts to 10. Board clicks are intentionally inactive at this checkpoint.

## Qt Code Review Report

**Scope** — explicit file `src/gui/BoardWidget.cpp`  
**Files reviewed** — 1  
**Issues found** — 0 remaining (0 lint, 0 deep analysis)  
**Agents** — 0 (inline)  
**Framework mode** — off  
**Analysers** — clang-tidy skipped, clazy skipped

### Lint findings

The final explicit-file `qt-cpp-review` lint run exited 0. The initial Windows macro warning and a warning on the intermediate Qt helper were resolved with `(std::min)(width, height)`.

### Deep analysis findings

None across A1–A6. No item model is involved. Painting uses local objects and reads state on the GUI thread. The sole construction site supplies a controller owned by the window. Array bounds match the shared state.

### Investigation targets (human verification needed)

None for the rendering change. The integration limits above remain open.

### Summary

| Category | Lint | Deep | Investigate | Total |
|---|---:|---:|---:|---:|
| A1–A6 | 0 | 0 | 0 | 0 |

**Proposed commit** — `Render the resizable Quoridor board, numbered pawns and walls`

<details>
<summary>Repeat the Windows rendering check without adding a source file</summary>

Use the session variables above after building with the listed Ninja kit. This local check compiles the board implementation once from standard input so it can access the private drawing helpers. It links the other GUI objects from the build. It writes only generated output in `build/`. The color samples reflect this increment's palette.

```powershell
$obj='build/CMakeFiles/quoridor.dir'
$inc="$qt/include"
@'
#include "gui/BoardWidget.cpp"
#include "gui/MainWindow.h"
#include <QApplication>
#include <QPushButton>
#include <iostream>

#define CHECK(ok) do { if (!(ok)) { std::cerr << "failed line " << __LINE__ << ": " << #ok << std::endl; return 1; } } while(false)
int main(int argc, char **argv) {
    QApplication app(argc, argv);
    MainWindow window;
    window.setAttribute(Qt::WA_DontShowOnScreen);
    window.show();
    auto *controller = window.findChild<GameController*>();
    auto *reset = window.findChild<QPushButton*>();
    auto *board = window.centralWidget();
    CHECK(controller && reset && board);
    for (QSize size : {QSize(600,660), QSize(1000,719), QSize(643,910)}) {
        window.resize(size);
        app.processEvents();
        const int w = board->width(), h = board->height();
        BoardGeometry g(w,h);
        std::cout << "Window " << window.width() << "x" << window.height()
                  << ", board " << w << "x" << h << std::endl;
        auto first = board->grab().toImage().scaled(w,h);
        CHECK(window.grab().save(QString("build/window-%1.png").arg(w)));
        CHECK(qAbs(g.cell(0,0).left()+g.cell(8,8).right()-w)<0.0001);
        CHECK(qAbs(g.cell(0,0).top()+g.cell(8,8).bottom()-h)<0.0001);
        for(int r=0; r<9; ++r) for(int c=0; c<9; ++c) {
            auto tile=g.cell(r,c);
            CHECK(tile.width()==tile.height() && tile.left()>0 && tile.top()>0);
            CHECK(tile.bottom()<h && tile.right()<w);
            auto sample=(tile.center()+QPointF(tile.width()*0.25,0)).toPoint();
            QColor color=first.pixelColor(sample);
            if(c==4 && r==8) CHECK(color==QColor(0,103,98));
            else if(c==4 && r==0) CHECK(color==QColor(171,52,40));
            else CHECK(color==QColor(244,227,195));
        }
        for(int r=0; r<8; ++r) for(int c=0; c<8; ++c) {
            auto a=g.cell(r,c), b=g.cell(r+1,c+1);
            auto x=g.wall(r,c,MoveType::HWall), y=g.wall(r,c,MoveType::VWall);
            CHECK(x.topLeft()==a.bottomLeft() && x.bottomRight()==b.topRight());
            CHECK(y.topLeft()==a.topRight() && y.bottomRight()==b.bottomLeft());
            CHECK(first.pixelColor(x.center().toPoint())==QColor(19,39,54));
        }
        CHECK(controller->humanMove({MoveType::Pawn,7,4}));
        app.processEvents();
        auto moved=board->grab().toImage().scaled(w,h);
        CHECK(moved.pixelColor(g.cell(8,4).center().toPoint())==QColor(244,227,195));
        CHECK(moved.pixelColor((g.cell(7,4).center()+QPointF(g.side*0.25,0)).toPoint())==QColor(0,103,98));
        reset->click();
        app.processEvents();
        CHECK(first==board->grab().toImage().scaled(w,h));
    }
    QImage image(600,600,QImage::Format_RGB32);
    image.fill(QColor(13,28,40));
    QPainter p(&image);
    p.setRenderHint(QPainter::Antialiasing);
    BoardGeometry g(600,600);
    GameState s;
    s.hWalls[0][0]=s.hWalls[7][7]=true;
    s.vWalls[7][0]=s.vWalls[0][7]=true;
    drawGrid(p,g);
    drawWalls(p,g,s);
    drawPawns(p,g,s);
    p.end();
    CHECK(image.save("build/fixture.png"));
    const QColor gold(255,185,58);
    for(int i=0;i<600;++i) {
        bool across=(i>=37 && i<143) || (i>=506 && i<514);
        bool down=(i>=457 && i<563) || (i>=86 && i<94);
        if(i%10==0) {
            CHECK((image.pixelColor(i,90)==gold)==across);
            CHECK((image.pixelColor(90,i)==gold)==down);
            CHECK((image.pixelColor(i,510)==gold)==down);
            CHECK((image.pixelColor(510,i)==gold)==across);
        }
    }
    std::cout<<"PASS"<<std::endl;
}
'@ | g++ -std=c++17 -Wall -Wextra -Wpedantic -DQT_WIDGETS_LIB -DQT_GUI_LIB -DQT_CORE_LIB -DQT_NO_DEBUG -Isrc "-I$inc" "-I$inc/QtGui" "-I$inc/QtWidgets" "-I$inc/QtCore" -x c++ - -x none "$obj/src/gui/GameController.cpp.obj" "$obj/src/gui/MainWindow.cpp.obj" "$obj/quoridor_autogen/mocs_compilation.cpp.obj" build/libcore.a "-L$qt/lib" -lQt6Widgets -lQt6Gui -lQt6Core -o build/render-check.exe
if ($LASTEXITCODE -ne 0) {throw 'Smoke test compilation failed'}
.\build\render-check.exe -platform windows
Write-Output "exit $LASTEXITCODE"
```

Expected result is three size lines, PASS and exit 0.

</details>
