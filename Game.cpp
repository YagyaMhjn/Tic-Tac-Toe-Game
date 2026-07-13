#include "Game.h"

// Constructor: Initializes the players and resets the game state
Game::Game() {
    playerX.symbol = 'X';
    playerX.score = 0;
    
    playerO.symbol = 'O';
    playerO.score = 0;
    
    restartGame();
}

// Resets all elements of the 3x3 array to represent an empty board
void Game::initializeBoard() {
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            board[r][c] = ' ';
        }
    }
}

// Attempts to place the current turn's symbol in the given (row, col) cell
bool Game::makeMove(int row, int col) {
    // If the game is already over, do not allow further moves
    if (isGameOver) {
        return false;
    }
    
    // Bounds check
    if (row < 0 || row >= 3 || col < 0 || col >= 3) {
        return false;
    }
    
    // Clicking an occupied cell does nothing
    if (board[row][col] != ' ') {
        return false;
    }
    
    // Place current player's symbol
    board[row][col] = currentTurn;
    
    // Check if this move triggers a win
    char winSymbol = checkWinner();
    if (winSymbol != ' ') {
        winner = winSymbol;
        isGameOver = true;
        
        // Increment only the winning player's score
        if (winner == 'X') {
            playerX.score++;
        } else if (winner == 'O') {
            playerO.score++;
        }
    } 
    // Check if this move triggers a draw
    else if (checkDraw()) {
        winner = 'D'; // 'D' represents Draw
        isGameOver = true;
    } 
    // Otherwise, continue the game by switching turns
    else {
        switchTurn();
    }
    
    return true;
}

// Traverses rows, columns, and both diagonals to determine if there is a winner
char Game::checkWinner() {
    // Check all rows for 3 in a row
    for (int r = 0; r < 3; ++r) {
        if (board[r][0] != ' ' && board[r][0] == board[r][1] && board[r][1] == board[r][2]) {
            return board[r][0];
        }
    }
    
    // Check all columns for 3 in a row
    for (int c = 0; c < 3; ++c) {
        if (board[0][c] != ' ' && board[0][c] == board[1][c] && board[1][c] == board[2][c]) {
            return board[0][c];
        }
    }
    
    // Check main diagonal (top-left to bottom-right)
    if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0];
    }
    
    // Check anti-diagonal (top-right to bottom-left)
    if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2];
    }
    
    return ' '; // No winner found yet
}

// Checks if all spaces on the board are occupied
bool Game::checkDraw() {
    // If there is a winner, it is not a draw
    if (checkWinner() != ' ') {
        return false;
    }
    
    // If any cell is still empty, the game is not a draw
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (board[r][c] == ' ') {
                return false;
            }
        }
    }
    
    return true; // All cells full, no winner
}

// Switches the active turn between Player X and Player O
void Game::switchTurn() {
    currentTurn = (currentTurn == 'X') ? 'O' : 'X';
}

// Resets board, active turn, and game-over states (preserves player scores)
void Game::restartGame() {
    initializeBoard();
    currentTurn = 'X';
    winner = ' ';
    isGameOver = false;
}

// Resets both player scores to 0 and clears the board/game state
void Game::resetScores() {
    playerX.score = 0;
    playerO.score = 0;
    restartGame();
}
