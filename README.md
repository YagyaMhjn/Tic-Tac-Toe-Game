# Tic-Tac-Toe (SFML & CMake)

A minimal, clean, and professional C++ Tic-Tac-Toe desktop game built using the SFML graphics library and managed with the CMake build system. This project is specifically structured for a college Data Structures & Algorithms (DSA) evaluation, keeping the user interface clean and placing all emphasis on clean, modular object-oriented backend programming.

---

## Folder Structure

The project strictly adheres to the requested layout:

```text
TicTacToe/
├── CMakeLists.txt     # Build configuration file
├── main.cpp           # Game window creation, rendering, and SFML event loop
├── Game.h             # Declaration of Player struct and Game logic class
├── Game.cpp           # Implementation of board mechanics and rule evaluation
├── assets/
│   └── arial.ttf      # TrueType Font used for rendering all game text
└── README.md          # Project documentation (this file)
```

---

## Features

- **Local Multi-Player**: Support for two human players taking turns locally.
- **Scoreboard**: Cumulative score tracking for Player X and Player O.
- **State Preservation**: Interactive buttons allow restarting the board while saving current scores, or fully resetting the state and scores.
- **Interactive UI**: Clean, charcoal dark mode theme with zero distracting visual bloat. Includes subtle hover feedback on cells and action buttons.
- **Rigorous Rules Checking**: Real-time evaluation of win and draw conditions.

---

## DSA Concepts Used

1. **Board Representation**:
   - The game board is represented using a static `3x3` 2D array of characters (`std::array<std::array<char, 3>, 3>`). 
   - This provides constant-time cell lookups and updates while storing the game state.

2. **Custom Structures**:
   - A `Player` struct is used to bundle related attributes (`symbol` and `score`) into a single, cohesive entity:
     ```cpp
     struct Player {
         char symbol; // 'X' or 'O'
         int score;   // Cumulative score
     };
     ```

3. **Winner Check**:
   - Traversal of rows, columns, and diagonals is implemented to inspect consecutive cell matches.
   - It checks:
     - All three horizontal rows.
     - All three vertical columns.
     - The main diagonal (top-left to bottom-right).
     - The anti-diagonal (top-right to bottom-left).

---

## Time Complexity Analysis

The algorithms and state management operations are highly efficient:

| Operation | Time Complexity | Explanation |
| :--- | :--- | :--- |
| **Move (`makeMove`)** | $O(1)$ | Direct index-based cell updates inside the 2D array (`board[row][col]`). |
| **Winner Check (`checkWinner`)** | $O(1)$ | Inspecting 3 rows, 3 columns, and 2 diagonals takes a fixed, small number of comparison operations on the $3 \times 3$ grid. |
| **Restart (`restartGame`)** | $O(1)$ | Looping through exactly 9 cells of the board to reset them to spaces (`' '`) takes constant time. |

---

## How to Compile and Run

### Prerequisites
- A modern C++ compiler supporting standard C++17 (e.g. MSVC on Windows).
- **CMake** (v3.15 or higher) installed and added to your system PATH.
- Internet connection (required only for the first configuration to fetch SFML source dynamically).

### Setup and Compilation

1. Open PowerShell or Command Prompt.
2. Navigate to the project's root folder (`TicTacToe`).
3. Run the following command to configure CMake and build directories:
   ```powershell
   cmake -B build
   ```
4. Build the application:
   ```powershell
   cmake --build build --config Release
   ```
5. Run the generated game executable:
   - On Windows (Visual Studio generator):
     ```powershell
     .\build\Release\TicTacToe.exe
     ```
   - On other platforms/generators:
     ```powershell
     .\build\TicTacToe.exe
     ```
