#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <conio.h>
#include <string>
#include <windows.h>
using namespace std;

void set_Color(int color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

class SudokuSolver 
{
private:
    vector <vector<int>> board;
    int size;
    vector<vector<bool>> isGiven;  // Track which numbers are from original puzzle
    
public:
    SudokuSolver() : size(9) 
    {
        board = vector<vector<int>>(size, vector<int>(size, 0));
        isGiven = vector<vector<bool>>(size, vector<bool>(size, false));
    }
    

    void setBoard(const vector<vector<int>>& newBoard) 
    {
        board = newBoard;
        // Mark which cells are given (non-zero in original puzzle)
        for (int i = 0; i < size; i++) 
        {
            for (int j = 0; j < size; j++) 
            {
                isGiven[i][j] = (board[i][j] != 0);
            }
        }
    }
    
    void inputBoard() 
    {
        set_Color(11); // Bright cyan
        cout << "Enter Sudoku puzzle (9x9, use 0 for empty cells):\n";
        set_Color(7); // White
        for (int i = 0; i < size; i++) 
        {
            for (int j = 0; j < size; j++) 
            {
                cin >> board[i][j];
                isGiven[i][j] = (board[i][j] != 0);
            }
        }
    }
    
    void printBoard() 
    {
        cout << "\n";
        for (int i = 0; i < size; i++) 
        {
            if (i % 3 == 0 && i != 0) 
            {
                set_Color(7); // White for borders
                cout << "------+-------+------\n";
            }
            for (int j = 0; j < size; j++) 
            {
                if (j % 3 == 0 && j != 0) 
                {
                    set_Color(7); // White for borders
                    cout << "| ";
                }
                
                if (board[i][j] == 0) 
                {
                    set_Color(8); // Gray for empty cells
                    cout << ". ";
                } 
                else if (isGiven[i][j]) 
                {
                    set_Color(9); // Bright blue for original numbers
                    cout << board[i][j] << " ";
                }
                else 
                {
                    set_Color(10); // Bright green for solved numbers
                    cout << board[i][j] << " ";
                }
            }
            set_Color(7); // Reset to white
            cout << "\n";
        }
        set_Color(7);
        cout << "\n";
    }
    
    bool isValid(int row, int col, int num) 
    {
        // Check row
        for (int j = 0; j < size; j++) 
        {
            if (board[row][j] == num) return false;
        }
        
        // Check column
        for (int i = 0; i < size; i++) 
        {
            if (board[i][col] == num) return false;
        }
        
        // Check 3x3 box
        int boxRow = (row / 3) * 3;
        int boxCol = (col / 3) * 3;
        for (int i = 0; i < 3; i++) 
        {
            for (int j = 0; j < 3; j++) 
            {
                if (board[boxRow + i][boxCol + j] == num) return false;
            }
        }
        
        return true;
    }
    
    bool solve() 
    {
        for (int row = 0; row < size; row++) 
        {
            for (int col = 0; col < size; col++) 
            {
                if (board[row][col] == 0) 
                {
                    for (int num = 1; num <= 9; num++) 
                    {
                        if (isValid(row, col, num)) 
                        {
                            board[row][col] = num;
                            
                            if (solve()) 
                            {
                                return true;
                            }
                            
                            board[row][col] = 0;
                        }
                    }
                    return false;
                }
            }
        }
        return true;
    }
    
    bool solveWithBacktrackingCount(int& count)
    {
        for (int row = 0; row < size; row++) 
        {
            for (int col = 0; col < size; col++) 
            {
                if (board[row][col] == 0) 
                {
                    for (int num = 1; num <= 9; num++) 
                    {
                        if (isValid(row, col, num)) 
                        {
                            board[row][col] = num;
                            count++;
                            
                            if (solveWithBacktrackingCount(count)) 
                            {
                                return true;
                            }
                            
                            board[row][col] = 0;
                        }
                    }
                    return false;
                }
            }
        }
        return true;
    }
    
    bool isSolvable() 
    {
        SudokuSolver temp = *this;
        return temp.solve();
    }
    
    string getDifficulty() 
    {
        SudokuSolver temp = *this;
        int backtrackCount = 0;
        temp.solveWithBacktrackingCount(backtrackCount);
        
        if (backtrackCount < 100) 
        {
          return "Easy";
        }
        
        else if (backtrackCount < 500) 
        {
          return "Medium";
        }
        
        else if (backtrackCount < 2000) 
        {
          return "Hard";
        }
        
        else 
        {
          return "Expert";
        }
    }
};

// Predefined puzzles for demonstration
class SudokuPuzzles 
{
public:
    static vector<vector<int>> getEasyPuzzle() 
    {
        return 
        {
            {5, 3, 0, 0, 7, 0, 0, 0, 0},
            {6, 0, 0, 1, 9, 5, 0, 0, 0},
            {0, 9, 8, 0, 0, 0, 0, 6, 0},
            {8, 0, 0, 0, 6, 0, 0, 0, 3},
            {4, 0, 0, 8, 0, 3, 0, 0, 1},
            {7, 0, 0, 0, 2, 0, 0, 0, 6},
            {0, 6, 0, 0, 0, 0, 2, 8, 0},
            {0, 0, 0, 4, 1, 9, 0, 0, 5},
            {0, 0, 0, 0, 8, 0, 0, 7, 9}
        };
    }
    
    static vector<vector<int>> getMediumPuzzle() 
    {
        return 
        {
            {0, 0, 0, 2, 0, 0, 0, 6, 3},
            {3, 0, 0, 0, 0, 5, 4, 0, 1},
            {0, 0, 1, 0, 0, 3, 9, 8, 0},
            {0, 0, 0, 0, 0, 6, 0, 0, 0},
            {0, 0, 5, 0, 0, 0, 6, 0, 0},
            {0, 0, 0, 5, 0, 0, 0, 0, 0},
            {0, 9, 6, 8, 0, 0, 1, 0, 0},
            {1, 0, 0, 0, 0, 0, 0, 0, 6},
            {7, 8, 0, 0, 0, 2, 0, 0, 0}
        };
    }
    
    static vector<vector<int>> getHardPuzzle() 
    {
        return 
        {
            {0, 0, 0, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0, 3, 0, 8, 5},
            {0, 0, 1, 0, 2, 0, 0, 0, 0},
            {0, 0, 0, 5, 0, 7, 0, 0, 0},
            {0, 0, 4, 0, 0, 0, 1, 0, 0},
            {0, 9, 0, 0, 0, 0, 0, 0, 0},
            {5, 0, 0, 0, 0, 0, 0, 7, 3},
            {0, 0, 2, 0, 1, 0, 0, 0, 0},
            {0, 0, 0, 0, 4, 0, 0, 0, 9}
        };
    }
};

void consoleMenu() 
{
    SudokuSolver solver;
    int choice;
    
    while (true) 
    {
        set_Color(11); // Bright cyan
        cout << "||-----------------------------------------------||\n";
        cout << "||                 SUDOKU SOLVER                 ||\n";
        cout << "||-----------------------------------------------||\n";
        set_Color(14); // Bright yellow
        cout << "1. Easy\n";
        cout << "2. Medium\n";
        cout << "3. Hard\n";
        cout << "4. Enter custom puzzle\n";
        cout << "5. Exit\n";
        set_Color(7); // White
        cout << "Enter choice: ";
        cin >> choice;
        
        if (choice == 1) 
        {
            vector<vector<int>> puzzle = SudokuPuzzles::getEasyPuzzle();
            solver.setBoard(puzzle);
            set_Color(10); // Bright green
            cout << "\nEasy puzzle loaded!\n";
            set_Color(7);
        }
        else if (choice == 2) 
        {
            vector<vector<int>> puzzle = SudokuPuzzles::getMediumPuzzle();
            solver.setBoard(puzzle);
            set_Color(10);
            cout << "\nMedium puzzle loaded!\n";
            set_Color(7);
        }
        else if (choice == 3) 
        {
            vector<vector<int>> puzzle = SudokuPuzzles::getHardPuzzle();
            solver.setBoard(puzzle);
            set_Color(10);
            cout << "\nHard puzzle loaded!\n";
            set_Color(7);
        }
        else if (choice == 4) 
        {
            solver.inputBoard();
        }
        
        else if (choice == 5) 
        {
            set_Color(12); // Bright red
            cout << "\nExiting program...\n";
            set_Color(7);
            return;
        }
        
        else 
        {
            set_Color(12);
            cout << "Invalid choice!\n";
            set_Color(7);
            continue;
        }
        
        // If we get here, we have a puzzle to solve (choices 1-4)
        set_Color(11);
        cout << "\nOriginal puzzle:\n";
        set_Color(7);
        solver.printBoard();
        
        auto start = chrono::high_resolution_clock::now();
        bool solved = solver.solve();
        auto end = chrono::high_resolution_clock::now();
        
        auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
        
        if (solved) 
        {
            set_Color(10);
            cout << "Solved puzzle:\n";
            set_Color(7);
            solver.printBoard();
            set_Color(14); // Bright yellow
            cout << "Time taken: " << duration.count() / 1000.0 << " ms\n";
            set_Color(13); // Bright magenta
            cout << "Difficulty: " << solver.getDifficulty() << "\n";
            set_Color(7);
        }
        
        else 
        {
            set_Color(12);
            cout << "No solution exists!\n";
            set_Color(7);
        }
        
        cout << "\nPress any key to continue...";
        getch();
        system("cls");
    }
}

int main() 
{
    system("cls");
    set_Color(7);
    consoleMenu();
    return 0;
}