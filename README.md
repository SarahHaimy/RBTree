# NodeCraft

NodeCraft is a Red-Black Tree puzzle game: the player is handed a tree that has been deliberately "corrupted" so that it breaks one or more Red-Black Tree invariants, and must repair it using the same operations a real RB-Tree implementation relies on — left/right rotations and recoloring. A move validator checks the tree against the standard RB-Tree rules after every action, and solving a puzzle earns points that feed into a persistent leaderboard.

The repository contains two related builds of the project:

| Folder | What it is |
|---|---|
| `NodeCraft/` | The core C++ engine: the templated `RBTree`, puzzle definitions, tree builder, and corruption logic, built as a standalone console/library target. |
| `NodeCraftApp/` | The full desktop application (Qt 6), combining the same core engine with a Qt Widgets UI and a Qt Quick/QML front end, plus a player/leaderboard backend. |

## How the game works

1. A puzzle is picked (by difficulty: Easy, Medium, or Hard) from a fixed `PuzzleBank`.
2. `treebuilder` inserts the puzzle's keys into a real `RBTree<int>` so it starts out valid.
3. `CorruptionApplier` then breaks the tree on purpose, using one of three corruption types:
   - **RootRed** — colors the root red (violating "the root must be black").
   - **RedRedWithParent** — colors a node and its parent both red (violating "no red node has a red child").
   - **BlackHeight** — recolors a node to unbalance the black-height along a path.
4. The player fixes the tree using rotate-left, rotate-right, recolor-red, and recolor-black actions on chosen keys.
5. `RBTree::RBTreeValidator()` checks the tree against all RB-Tree properties (black root, no red-red violations, equal black-height on every path) to confirm the puzzle is solved.
6. Depending on the result, the player is routed to a success screen or a "try again" screen, and points are awarded based on difficulty and added to the player's score on the `Leaderboard`.

## Project structure

```
NodeCraft/
├── include/
│   ├── RBTree.h              # Templated Red-Black Tree (insert, rotations, fix-up, validator)
│   ├── PuzzleTypes.h         # Difficulty, CorruptionType, Corruption, PuzzleDef
│   ├── puzzlebank.h          # Puzzle lookup by difficulty/index, random puzzle selection
│   ├── treebuilder.h         # Builds an RBTree<int> from a PuzzleDef
│   └── corruptionapplier.h   # Applies corruption(s) to a built tree
├── src/                      # Implementations for the above
└── main.cpp

NodeCraftApp/
├── core/                     # Same engine headers/sources, plus:
│   ├── include/GameSession.h #   Ties player + puzzle + tree + moves/score together
│   └── include/player.h      #   Player identity and scoring
├── backend/
│   └── Backend.h/.cpp        # QObject exposed to QML
├── ui/                       # Qt Widgets screens (the app's primary front end):
│                              #   start page, home page, game choice, gameplay, dialog,
│                              #   leaderboard, validation success, validation failed
├── qml/                      # Qt Quick/QML front end (Main.qml, NodeCraft, NodeCraftContent,
│                              #   Gameplay.qml) — present in the build but not the app's entry point
├── img/                      # Node-color icons (red/green/yellow) used to render tree nodes
└── CMakeLists.txt
```

`NodeCraftApp/main.cpp` currently launches the app through `QApplication` + `startPage`, so the Qt Widgets UI in `ui/` is the active front end; the QML module is still built alongside it.

## Building

`NodeCraftApp` is a CMake + Qt 6 project.

**Requirements:**
- CMake 3.30+
- Qt 6 (Quick, QuickControls2, Qml, and Widgets components)
- A C++ compiler with C++17 support

```bash
cd NodeCraftApp
cmake -B build -S .
cmake --build build
```

The `NodeCraft/` folder holds the core engine on its own and can be compiled independently for testing the tree/puzzle logic without the Qt application.

## Status

This is a DSA (Data Structures & Algorithms) course project and is under active development — expect some incomplete or in-progress pieces (e.g. `NodeCraft/main.cpp` is currently a stub).

## License

No license file is currently included in this repository.
