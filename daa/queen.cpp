#include <iostream>
#define N 4

using namespace std;

void printsol(int board[N][N])
{
    // Added spaces for better formatting
    for(int i = 0; i < N; i++)
    {
        for(int j = 0; j < N; j++)
        {
            if(board[i][j] == 1)
                cout << "1 ";
            else
                cout << "0 ";
        }
        cout << endl;
    }
}

bool isafe(int board[N][N], int row, int col)
{
    // 1. Check column above
    for(int i = 0; i < row; i++)
    {
        if(board[i][col] == 1)
            return false;
    }

    // 2. Check upper-left diagonal
    for(int i = row-1,j = col-1; i>=0 && j>=0; i--, j--)
    {
        if(board[i][j] == 1)
            return false;
    }

    // 3. Check upper-right diagonal
    // FIX 3: Changed 'j<=N' to 'j < N'
    for(int i = row-1,j = col+1; i>=0 && j < N; i--, j++)
    {
        if(board[i][j] == 1)
            return false;
    }   
    return true;
}

void queenalgo(int board[N][N], int row)
{
    // FIX 2: Added the base case
    if (row == N)
    {
        printsol(board);
        cout << "------------------\n"; // Added a separator
        return;
    }

    for(int col = 0; col < N; col++)
    {
        if(isafe(board, row, col))
        {
            board[row][col] = 1;
            
            // FIX 1: Changed 'row' to 'row + 1'
            queenalgo(board, row + 1);
            
            board[row][col] = 0; // Backtrack
        }
    }
}

int main()
{
    int board[N][N] = {0};
    queenalgo(board, 0);
    
    // FIX 2: Removed printsol(board) from main.
    // The printing now happens inside queenalgo when a solution is found.
    
    return 0; // Good practice to return 0
}