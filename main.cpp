#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include "Board.h"

int main() {
    srand(time(0));

    sf::RenderWindow window(sf::VideoMode(640, 640), "Checkers");
    Board board;

    bool playAgainstBot = true;
    bool whiteTurn = true;
    sf::Clock botClock;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            // ¬иб≥р режиму гри
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Num1) {
                    playAgainstBot = true;
                    board.restart();
                    whiteTurn = true;
                }
                if (event.key.code == sf::Keyboard::Num2) {
                    playAgainstBot = false;
                    board.restart();
                    whiteTurn = true;
                }
            }

            //  л≥к миш≥ (х≥д гравц€)
            if (!board.gameOver && event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                // якщо х≥д бота Ч ≥гноруЇмо кл≥ки
                if (playAgainstBot && !whiteTurn)
                    continue;

                int mouseX = event.mouseButton.x / 80;
                int mouseY = event.mouseButton.y / 80;

                Checker* clickedChecker = board.findChecker(mouseX, mouseY);
                bool currentColor = whiteTurn;

                if (board.selectedChecker) {
                    // якщо кл≥кнули на ≥ншу —¬ќё шашку Ч перемикаЇмо виб≥р
                    if (clickedChecker && clickedChecker->isWhite == currentColor) {
                        board.selectedChecker = clickedChecker;
                        board.showMoves(clickedChecker, whiteTurn);
                    }
                    // —проба зробити х≥д
                    else {
                        bool turnFinished = board.moveSelectedChecker(mouseX, mouseY);

                        if (turnFinished) {
                            board.checkWinner();
                            whiteTurn = !whiteTurn;
                            botClock.restart();
                        } else {
                            // якщо х≥д не завершивс€ (мультибитт€), selectedChecker Ќ≈ скидаЇтьс€!
                            // јле €кщо це був просто некоректний кл≥к повз дошку:
                            if (board.possibleMoves.empty() && !board.selectedChecker) {
                                board.selectedChecker = nullptr;
                            }
                        }
                    }
                }
                // ѕерший виб≥р шашки
                else if (clickedChecker && clickedChecker->isWhite == currentColor) {
                    board.selectedChecker = clickedChecker;
                    board.showMoves(clickedChecker, whiteTurn);
                }
            }
        }

        // Ћог≥ка ходу бота (з урахуванн€м затримки м≥ж мультиходами)
        if (!board.gameOver && playAgainstBot && !whiteTurn && botClock.getElapsedTime().asSeconds() > 0.8f) {
            board.computerMove();
            board.checkWinner();

            // якщо бот зак≥нчив сер≥ю удар≥в Ч передаЇмо х≥д гравцю
            if (!board.botInMultiJump) {
                whiteTurn = true;
            }
            botClock.restart(); // ѕерезапуск таймера дл€ наступного кроку мультибитт€
        }

        // ƒинам≥чне в≥дображенн€ назви в≥кна
        if (board.gameOver) {
            if (playAgainstBot) {
                if (board.playerWon) window.setTitle("You win!");
                else window.setTitle("Bot wins!");
            } else {
                if (board.whiteWon) window.setTitle("White Wins!");
                else window.setTitle("Black Wins!");
            }
        } else {
            if (playAgainstBot) {
                window.setTitle(whiteTurn ? "Your turn | 1 Bot | 2 Players" : "Bot is thinking...");
            } else {
                window.setTitle(whiteTurn ? "White Turn | Two Players" : "Black Turn | Two Players");
            }
        }

        window.clear();
        board.draw(window);
        window.display();
    }

    return 0;
}
