#ifndef GAME_H
#define GAME_H

#include <array>

/**
 * @brief Player struct stores player-specific details required for the game
 */
struct Player {
    char symbol; // 'X' or 'O'
    int score;   // Cumulative score of the player
};

/**
 * @brief Game class encapsulates all the backend logic and rules of Tic-Tac-Toe
 */
class Game {
private:
    std::array<std::array<char, 3>, 3> board; // 3x3 game board representation
    Player playerX;                           // Player X
    Player playerO;                           // Player O
    char currentTurn;                         // 'X' or 'O' - stores who is currently active
    char winner;                              // 'X' (Player X wins), 'O' (Player O wins), 'D' (Draw), or ' ' (Game in progress)
    bool isGameOver;                          // Tracks if the current round has concluded

public:
    /**
     * @brief Constructor initializes player scores and restarts the game board
     */
    Game();

    /**
     * @brief Resets all cells of the board to empty spaces (' ')
     */
    void initializeBoard();

    /**
     * @brief Places current player's symbol in (row, col) if valid.
     *        Triggers win/draw check and updates scores / turns accordingly.
     * @param row Row index (0 to 2)
     * @param col Column index (0 to 2)
     * @return true if move was valid and placed, false if move was invalid/cell occupied/game over
     */
    bool makeMove(int row, int col);

    /**
     * @brief Checks if a player has three of their symbols in any row, column, or diagonal.
     * @return 'X' or 'O' if there is a winner, or ' ' if there is no winner yet
     */
    char checkWinner();

    /**
     * @brief Checks if all cells on the board are occupied without any winner
     * @return true if game is draw, false otherwise
     */
    bool checkDraw();

    /**
     * @brief Toggles the current turn between Player X and Player O
     */
    void switchTurn();

    /**
     * @brief Resets the board and state for a new round but keeps cumulative player scores
     */
    void restartGame();

    /**
     * @brief Resets cumulative scores of both players and restarts the board
     */
    void resetScores();

    // --- Getters for UI Render and Info Display ---
    const std::array<std::array<char, 3>, 3>& getBoard() const { return board; }
    char getCurrentTurn() const { return currentTurn; }
    int getScoreX() const { return playerX.score; }
    int getScoreO() const { return playerO.score; }
    char getWinner() const { return winner; }
    bool getIsGameOver() const { return isGameOver; }
};

#endif // GAME_H
