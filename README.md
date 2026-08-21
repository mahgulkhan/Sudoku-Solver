# Sudoku Solver

A C++ program that solves Sudoku puzzles using a backtracking algorithm. The application features a console-based interface with colored output, pre-defined puzzles, and difficulty assessment.

## Features

- Backtracking algorithm for solving Sudoku puzzles
- Three pre-defined difficulty levels: Easy, Medium, Hard
- Custom puzzle input
- Colored console output distinguishing original and solved numbers
- Performance measurement (solution time in milliseconds)
- Automatic difficulty estimation based on backtracking iterations
- Visual 3x3 box separation for better readability

## Requirements

- C++ compiler with C++11 or higher
- Windows operating system (uses Windows-specific console functions)
- Conio.h library (typically included with Windows compilers)

## Compilation

Compile using any C++ compiler on Windows. Example with MinGW:

```
g++ sudoku_solver.cpp -o sudoku_solver.exe
```

With Visual Studio:

```
cl sudoku_solver.cpp
```

## Usage

Run the compiled executable. The main menu provides the following options:

1. **Easy** - Loads a pre-defined easy puzzle
2. **Medium** - Loads a pre-defined medium puzzle  
3. **Hard** - Loads a pre-defined hard puzzle
4. **Enter custom puzzle** - Input your own 9x9 Sudoku puzzle
5. **Exit** - Quit the program

### Custom Puzzle Input

When selecting option 4, enter 81 digits representing the Sudoku grid. Use 0 for empty cells. Enter numbers row by row, with spaces between each digit.

Example:
```
5 3 0 0 7 0 0 0 0
6 0 0 1 9 5 0 0 0
0 9 8 0 0 0 0 6 0
8 0 0 0 6 0 0 0 3
4 0 0 8 0 3 0 0 1
7 0 0 0 2 0 0 0 6
0 6 0 0 0 0 2 8 0
0 0 0 4 1 9 0 0 5
0 0 0 0 8 0 0 7 9
```

### Output Interpretation

- **Blue numbers** - Original puzzle numbers (given)
- **Green numbers** - Numbers placed by the solver
- **Gray dots** - Empty cells
- White borders - 3x3 box separators

## Color Legend

| Color | Meaning |
|-------|---------|
| Bright Blue | Original puzzle numbers |
| Bright Green | Solved numbers |
| Gray | Empty cells |
| Yellow | Menu options and difficulty label |
| Bright Cyan | Headers and prompts |
| Bright Magenta | Difficulty result |
| White | General text |

## Difficulty Classification

The program estimates difficulty based on the number of backtracking attempts:

| Backtracking Count | Difficulty |
|--------------------|------------|
| Less than 100 | Easy |
| 100 to 499 | Medium |
| 500 to 1999 | Hard |
| 2000 or more | Expert |

## Code Structure

### SudokuSolver Class

Core solving logic and board management:

- `setBoard()` - Loads a puzzle and tracks original numbers
- `inputBoard()` - Allows custom puzzle entry
- `solve()` - Main backtracking solver
- `isValid()` - Validates number placement
- `getDifficulty()` - Estimates puzzle difficulty
- `printBoard()` - Displays board with colors
- `isSolvable()` - Checks if puzzle has a solution
- `solveWithBacktrackingCount()` - Counts backtracking attempts

### SudokuPuzzles Class

Pre-defined puzzle collection:

- `getEasyPuzzle()` - Easy difficulty puzzle
- `getMediumPuzzle()` - Medium difficulty puzzle
- `getHardPuzzle()` - Hard difficulty puzzle

### Additional Functions

- `consoleMenu()` - Main user interface loop
- `set_Color()` - Console color control utility
- `main()` - Entry point

## Algorithm Details

The solver uses a recursive backtracking algorithm:

1. Find the first empty cell in the grid
2. Try numbers 1 through 9 in that cell
3. If a number is valid (doesn't violate Sudoku rules), place it
4. Recursively solve the remaining grid
5. If no valid number works, backtrack and try a different number
6. Continue until all cells are filled or no solution exists

The algorithm checks validity by verifying that the candidate number does not appear in:
- The same row
- The same column
- The same 3x3 box

## Limitations

- Windows-specific (uses Windows.h and conio.h)
- Fixed grid size of 9x9
- No puzzle generation capability
- Single-threaded execution
- Does not validate if input puzzle follows Sudoku rules

## Example Output

```
||-----------------------------------------------||
||                 SUDOKU SOLVER                 ||
||-----------------------------------------------||
1. Easy
2. Medium
3. Hard
4. Enter custom puzzle
5. Exit
Enter choice: 1

Easy puzzle loaded!

Original puzzle:
5 3 . | . 7 . | . . .
6 . . | 1 9 5 | . . .
. 9 8 | . . . | . 6 .
------+-------+------
8 . . | . 6 . | . . 3
4 . . | 8 . 3 | . . 1
7 . . | . 2 . | . . 6
------+-------+------
. 6 . | . . . | 2 8 .
. . . | 4 1 9 | . . 5
. . . | . 8 . | . 7 9

Solved puzzle:
5 3 4 | 6 7 8 | 9 1 2
6 7 2 | 1 9 5 | 3 4 8
1 9 8 | 3 4 2 | 5 6 7
------+-------+------
8 5 9 | 7 6 1 | 4 2 3
4 2 6 | 8 5 3 | 7 9 1
7 1 3 | 9 2 4 | 8 5 6
------+-------+------
9 6 1 | 5 3 7 | 2 8 4
2 8 7 | 4 1 9 | 6 3 5
3 4 5 | 2 8 6 | 1 7 9

Time taken: 0.123 ms
Difficulty: Easy

Press any key to continue...
```

## Notes

- The backtracking algorithm works recursively and may take longer for more complex puzzles
- Performance varies depending on puzzle difficulty and system specifications
- The difficulty estimation is approximate and based on algorithmic complexity rather than human-perceived difficulty
- All puzzles provided are valid and have at least one solution
