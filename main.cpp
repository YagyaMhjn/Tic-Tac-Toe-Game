#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include "Game.h"

// Helper function to easily center text alignment inside a specific point
void centerText(sf::Text& text, float x, float y) {
    sf::FloatRect textRect = text.getLocalBounds();
    text.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
    text.setPosition(x, y);
}

int main() {
    // 1. Initialize SFML Window (centered 600x750 size, vertical layout)
    sf::RenderWindow window(sf::VideoMode(600, 750), "TIC TAC TOE", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    // 2. Load the Font
    sf::Font font;
    if (!font.loadFromFile("assets/arial.ttf")) {
        // Fallback search if launched from outside the binary directory
        if (!font.loadFromFile("../assets/arial.ttf")) {
            std::cerr << "Fatal Error: Failed to load assets/arial.ttf!" << std::endl;
            return -1;
        }
    }

    // 3. Initialize Game Backend
    Game game;

    // 4. Create UI Texts
    sf::Text titleText("TIC TAC TOE", font, 36);
    titleText.setStyle(sf::Text::Bold);
    titleText.setFillColor(sf::Color(240, 240, 245)); // Clean white

    sf::Text turnText("", font, 20);
    turnText.setFillColor(sf::Color(180, 185, 195)); // Slate grey

    sf::Text scoreText("", font, 22);
    scoreText.setStyle(sf::Text::Bold);
    scoreText.setFillColor(sf::Color(240, 240, 245));

    sf::Text winnerText("", font, 24);
    winnerText.setStyle(sf::Text::Bold);

    // 5. Create Button Rectangles and Texts
    const float buttonWidth = 240.f;
    const float buttonHeight = 45.f;
    const float buttonX = 300.f - (buttonWidth / 2.0f); // Center horizontally at X = 180

    sf::RectangleShape restartBtn(sf::Vector2f(buttonWidth, buttonHeight));
    restartBtn.setPosition(buttonX, 600.f);
    restartBtn.setOutlineThickness(2.f);

    sf::Text restartBtnText("Restart Game", font, 18);
    restartBtnText.setFillColor(sf::Color(240, 240, 245));

    sf::RectangleShape resetBtn(sf::Vector2f(buttonWidth, buttonHeight));
    resetBtn.setPosition(buttonX, 660.f);
    resetBtn.setOutlineThickness(2.f);

    sf::Text resetBtnText("Reset Score", font, 18);
    resetBtnText.setFillColor(sf::Color(240, 240, 245));

    // 6. Define Grid lines
    sf::RectangleShape gridLines[4];
    sf::Color gridColor(75, 81, 93); // Sleek slate grey grid

    // Vertical lines
    gridLines[0].setSize(sf::Vector2f(4.f, 300.f));
    gridLines[0].setPosition(248.f, 210.f);
    gridLines[0].setFillColor(gridColor);

    gridLines[1].setSize(sf::Vector2f(4.f, 300.f));
    gridLines[1].setPosition(348.f, 210.f);
    gridLines[1].setFillColor(gridColor);

    // Horizontal lines
    gridLines[2].setSize(sf::Vector2f(300.f, 4.f));
    gridLines[2].setPosition(150.f, 308.f);
    gridLines[2].setFillColor(gridColor);

    gridLines[3].setSize(sf::Vector2f(300.f, 4.f));
    gridLines[3].setPosition(150.f, 408.f);
    gridLines[3].setFillColor(gridColor);

    // Main Game Loop
    while (window.isOpen()) {
        sf::Event event;
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);

        // 7. Event Handling
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                float mx = static_cast<float>(event.mouseButton.x);
                float my = static_cast<float>(event.mouseButton.y);

                // Check board clicks (interactive range X: 150-450, Y: 210-510)
                if (mx >= 150.f && mx < 450.f && my >= 210.f && my < 510.f) {
                    int col = static_cast<int>((mx - 150.f) / 100.f);
                    int row = static_cast<int>((my - 210.f) / 100.f);
                    game.makeMove(row, col);
                }

                // Check Restart Game button click
                sf::FloatRect restartBounds = restartBtn.getGlobalBounds();
                if (restartBounds.contains(mx, my)) {
                    game.restartGame();
                }

                // Check Reset Score button click
                sf::FloatRect resetBounds = resetBtn.getGlobalBounds();
                if (resetBounds.contains(mx, my)) {
                    game.resetScores();
                }
            }
        }

        // 8. Update Hover States
        // Restart button hover
        if (restartBtn.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
            restartBtn.setFillColor(sf::Color(59, 62, 68)); // Lighter dark grey
            restartBtn.setOutlineColor(sf::Color(110, 118, 135));
        } else {
            restartBtn.setFillColor(sf::Color(43, 45, 49)); // Default dark grey
            restartBtn.setOutlineColor(sf::Color(75, 81, 93));
        }

        // Reset button hover
        if (resetBtn.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
            resetBtn.setFillColor(sf::Color(59, 62, 68));
            resetBtn.setOutlineColor(sf::Color(110, 118, 135));
        } else {
            resetBtn.setFillColor(sf::Color(43, 45, 49));
            resetBtn.setOutlineColor(sf::Color(75, 81, 93));
        }

        // 9. Update UI Text values dynamically based on game state
        // Update Turn message
        turnText.setString("Current Turn : " + std::string(1, game.getCurrentTurn()));

        // Update Scoreboard message
        scoreText.setString("Player X : " + std::to_string(game.getScoreX()) + 
                            "      |      Player O : " + std::to_string(game.getScoreO()));

        // Update Winner text
        char winState = game.getWinner();
        if (winState == ' ') {
            winnerText.setString("Winner : -");
            winnerText.setFillColor(sf::Color(180, 185, 195)); // Neutral
        } else if (winState == 'D') {
            winnerText.setString("Draw!");
            winnerText.setFillColor(sf::Color(255, 215, 0)); // Vibrant Gold
        } else {
            winnerText.setString("Winner : " + std::string(1, winState));
            if (winState == 'X') {
                winnerText.setFillColor(sf::Color(76, 201, 240)); // Cyan for Player X
            } else {
                winnerText.setFillColor(sf::Color(247, 37, 133)); // Coral Rose for Player O
            }
        }

        // Center dynamically updated texts
        centerText(titleText, 300.f, 50.f);
        centerText(turnText, 300.f, 110.f);
        centerText(scoreText, 300.f, 160.f);
        centerText(winnerText, 300.f, 545.f);

        // Center button labels
        centerText(restartBtnText, buttonX + (buttonWidth / 2.0f), 600.f + (buttonHeight / 2.0f));
        centerText(resetBtnText, buttonX + (buttonWidth / 2.0f), 660.f + (buttonHeight / 2.0f));

        // 10. Drawing the Frame
        window.clear(sf::Color(30, 31, 34)); // Premium Charcoal Matte background

        // Draw title, scoreboard, turn indicator, winner message
        window.draw(titleText);
        window.draw(turnText);
        window.draw(scoreText);
        window.draw(winnerText);

        // Draw board cells with interactive hover states
        const auto& board = game.getBoard();
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                float cellX = 150.f + c * 100.f;
                float cellY = 210.f + r * 100.f;

                // Draw cell hover effect if it's empty, hovered, and the game is active
                if (!game.getIsGameOver() && board[r][c] == ' ') {
                    if (mousePos.x >= cellX && mousePos.x < cellX + 100.f &&
                        mousePos.y >= cellY && mousePos.y < cellY + 100.f) {
                        sf::RectangleShape hoverCell(sf::Vector2f(96.f, 96.f));
                        hoverCell.setPosition(cellX + 2.f, cellY + 2.f);
                        hoverCell.setFillColor(sf::Color(45, 47, 51)); // Sleek hover fill
                        window.draw(hoverCell);
                    }
                }

                // Render placed characters (X and O)
                if (board[r][c] != ' ') {
                    sf::Text cellText(std::string(1, board[r][c]), font, 52);
                    cellText.setStyle(sf::Text::Bold);
                    
                    if (board[r][c] == 'X') {
                        cellText.setFillColor(sf::Color(76, 201, 240)); // Sky blue X
                    } else {
                        cellText.setFillColor(sf::Color(247, 37, 133)); // Coral Rose O
                    }
                    
                    // Center the text inside the cell bounds
                    centerText(cellText, cellX + 50.f, cellY + 50.f);
                    window.draw(cellText);
                }
            }
        }

        // Draw 3x3 grid lines
        for (int i = 0; i < 4; ++i) {
            window.draw(gridLines[i]);
        }

        // Draw buttons and their text
        window.draw(restartBtn);
        window.draw(restartBtnText);
        window.draw(resetBtn);
        window.draw(resetBtnText);

        window.display();
    }

    return 0;
}
