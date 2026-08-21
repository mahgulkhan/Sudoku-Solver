Sudoku Solver
A C++ program that solves Sudoku puzzles using a backtracking algorithm. The application features a console-based interface with colored output, pre-defined puzzles, and difficulty assessment.

Features
Backtracking algorithm for solving Sudoku puzzles

Three pre-defined difficulty levels: Easy, Medium, Hard

Custom puzzle input

Colored console output distinguishing original and solved numbers

Performance measurement (solution time in milliseconds)

Automatic difficulty estimation based on backtracking iterations

Visual 3x3 box separation for better readability

Requirements
C++ compiler with C++11 or higher

Windows operating system (uses Windows-specific console functions)

Conio.h library (typically included with Windows compilers)

Compilation
Compile using any C++ compiler on Windows. Example with MinGW:

text
g++ sudoku_solver.cpp -o sudoku_solver.exe
With Visual Studio:

text
cl sudoku_solver.cpp
Usage
Run the compiled executable. The main menu provides the following options:

Easy - Loads a pre-defined easy puzzle

Medium - Loads a pre-defined medium puzzle

Hard - Loads a pre-defined hard puzzle

Enter custom puzzle - Input your own 9x9 Sudoku puzzle

Exit - Quit the program

Custom Puzzle Input
When selecting option 4, enter 81 digits representing the Sudoku grid. Use 0 for empty cells. Enter numbers row by row, with spaces between each digit.

Example:

text
5 3 0 0 7 0 0 0 0
6 0 0 1 9 5 0 0 0
0 9 8 0 0 0 0 6 0
8 0 0 0 6 0 0 0 3
4 0 0 8 0 3 0 0 1
7 0 0 0 2 0 0 0 6
0 6 0 0 0 0 2 8 0
0 0 0 4 1 9 0 0 5
0 0 0 0 8 0 0 7 9
Output Interpretation
Blue numbers - Original puzzle numbers (given)

Green numbers - Numbers placed by the solver

Gray dots - Empty cells

White borders - 3x3 box separators

Color Legend
Color	Meaning
Bright Blue	Original puzzle numbers
Bright Green	Solved numbers
Gray	Empty cells
Yellow	Menu options and difficulty label
Bright Cyan	Headers and prompts
Bright Magenta	Difficulty result
White	General text
Difficulty Classification
The program estimates difficulty based on the number of backtracking attempts:

Less than 100: Easy

100 to 499: Medium

500 to 1999: Hard

2000 or more: Expert

Code Structure
SudokuSolver class - Core solving logic and board management

setBoard() - Loads a puzzle and tracks original numbers

inputBoard() - Allows custom puzzle entry

solve() - Main backtracking solver

isValid() - Validates number placement

getDifficulty() - Estimates puzzle difficulty

printBoard() - Displays board with colors

SudokuPuzzles class - Pre-defined puzzle collection

getEasyPuzzle() - Easy difficulty puzzle

getMediumPuzzle() - Medium difficulty puzzle

getHardPuzzle() - Hard difficulty puzzle

consoleMenu() - Main user interface loop

set_Color() - Console color control utility

Limitations
Windows-specific (uses Windows.h and conio.h)

Fixed grid size of 9x9

No puzzle generation capability

Single-threaded execution

Notes
The backtracking algorithm works recursively, attempting numbers 1-9 in empty cells and backtracking when a dead end is reached. The solution time varies depending on puzzle complexity and system performance
