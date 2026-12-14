#include "Board.h"
#include <cstdlib>
#include <algorithm>

// Завантажуємо графіку та ставимо шашки на стартові позиції
Board::Board() {
    boardTexture.loadFromFile("assets/board.png");
    whiteTexture.loadFromFile("assets/white.png");
    blackTexture.loadFromFile("assets/black.png");
    whiteKingTexture.loadFromFile("assets/whiteKing.png");
    blackKingTexture.loadFromFile("assets/blackKing.png");

    boardSprite.setTexture(boardTexture);
    restart();
}

// Повне скидання гри до початкового стану
void Board::restart() {
    checkers.clear();
    possibleMoves.clear();
    selectedChecker = nullptr;
    botMultiChecker = nullptr;
    botInMultiJump = false;
    gameOver = false;
    playerWon = false;
    whiteWon = false;

    // Розставляємо чорні шашки на перші 3 ряди
    for (int row = 0; row < 3; row++) {
        for (int col = (row + 1) % 2; col < 8; col += 2) {
            checkers.push_back({ col, row, false });
            checkers.back().sprite.setTexture(blackTexture);
        }
    }

    // Розставляємо білі шашки на останні 3 ряди
    for (int row = 5; row < 8; row++) {
        for (int col = (row + 1) % 2; col < 8; col += 2) {
            checkers.push_back({ col, row, true });
            checkers.back().sprite.setTexture(whiteTexture);
        }
    }
}

// Чи не вилетіли ми за межі дошки 8х8
bool Board::isInsideBoard(int x, int y) {
    return x >= 0 && x < 8 && y >= 0 && y < 8;
}

// Шукаємо, чи стоїть якась шашка на цих координатах
Checker* Board::findChecker(int x, int y) {
    for (auto& checker : checkers) {
        if (checker.posX == x && checker.posY == y) {
            return &checker;
        }
    }
    return nullptr;
}

// Перевірка, чи вільна клітинка
bool Board::cellIsEmpty(int x, int y) {
    return findChecker(x, y) == nullptr;
}

// Шукаємо ходи для конкретної шашки (звичайні або тільки взяття)
vector<Move> Board::findMoves(Checker* checker, bool onlyCaptures) {
    vector<Move> moves;
    if (!checker) return moves;

    int moveXDirections[2] = { -1, 1 };
    // Дамка ходить у всі сторони, звичайна — тільки вперед (білі вгору, чорні вниз)
    vector<int> moveYDirections = checker->isKing ? vector<int>{-1, 1} : vector<int>{checker->isWhite ? -1 : 1};

    for (int moveY : moveYDirections) {
        for (int moveX : moveXDirections) {
            int newX = checker->posX + moveX;
            int newY = checker->posY + moveY;

            int jumpX = checker->posX + moveX * 2;
            int jumpY = checker->posY + moveY * 2;

            // Перевіряємо, чи можна перестрибнути і побити ворожу шашку
            if (isInsideBoard(jumpX, jumpY) && cellIsEmpty(jumpX, jumpY)) {
                Checker* enemyChecker = findChecker(newX, newY);
                if (enemyChecker && enemyChecker->isWhite != checker->isWhite) {
                    moves.push_back({
                        checker->posX, checker->posY,
                        jumpX, jumpY,
                        { {newX, newY} }
                    });
                }
            }

            // Якщо це звичайний хід і бити не обов'язково
            if (!onlyCaptures && isInsideBoard(newX, newY) && cellIsEmpty(newX, newY)) {
                moves.push_back({
                    checker->posX, checker->posY,
                    newX, newY,
                    {}
                });
            }
        }
    }
    return moves;
}

// Збираємо ходи по всій дошці. Якщо хтось може бити — звичайні ходи блокуються
vector<Move> Board::findAllMoves(bool forWhite) {
    vector<Move> usualMoves;
    vector<Move> captureMoves;

    for (auto& checker : checkers) {
        if (checker.isWhite == forWhite) {
            vector<Move> moves = findMoves(&checker);
            for (auto& move : moves) {
                if (!move.capturedCheckers.empty()) {
                    captureMoves.push_back(move);
                } else {
                    usualMoves.push_back(move);
                }
            }
        }
    }

    if (!captureMoves.empty()) return captureMoves;
    return usualMoves;
}

// Показуємо доступні ходи для виділеної шашки гравця
void Board::showMoves(Checker* checker, bool currentPlayer) {
    possibleMoves.clear();
    if (!checker || checker->isWhite != currentPlayer) return;

    vector<Move> allMoves = findAllMoves(currentPlayer);
    for (auto& move : allMoves) {
        if (move.startX == checker->posX && move.startY == checker->posY) {
            possibleMoves.push_back(move);
        }
    }
}

// Пересуваємо шашку на нове місце і видаляємо з дошки побитих
bool Board::moveChecker(Move move) {
    for (auto& captured : move.capturedCheckers) {
        checkers.erase(std::remove_if(checkers.begin(), checkers.end(), [&](const Checker& c) {
            return c.posX == captured.first && c.posY == captured.second;
        }), checkers.end());
    }

    Checker* checker = findChecker(move.startX, move.startY);
    if (!checker) return false;

    checker->posX = move.endX;
    checker->posY = move.endY;

    // Якщо докотилися до протилежного краю — робимо дамкою
    if ((checker->isWhite && checker->posY == 0) || (!checker->isWhite && checker->posY == 7)) {
        checker->isKing = true;
        checker->sprite.setTexture(checker->isWhite ? whiteKingTexture : blackKingTexture);
    }
    return true;
}

// Гравець робить хід мишкою. Повертає true, якщо хід закінчено, і false, якщо треба бити далі
bool Board::moveSelectedChecker(int toX, int toY) {
    for (auto& move : possibleMoves) {
        if (move.endX == toX && move.endY == toY) {
            moveChecker(move);
            Checker* checker = findChecker(toX, toY);

            // Перевірка на серійне взяття (мультибиття)
            if (!move.capturedCheckers.empty()) {
                vector<Move> nextCaptures = findMoves(checker, true);
                if (!nextCaptures.empty()) {
                    selectedChecker = checker;
                    possibleMoves = nextCaptures;
                    return false;
                }
            }

            selectedChecker = nullptr;
            possibleMoves.clear();
            return true;
        }
    }
    return false;
}

// Логіка мислення бота
void Board::computerMove() {
    Move bestMove;

    // Якщо бот у процесі серійного побиття фігур
    if (botInMultiJump && botMultiChecker) {
        vector<Move> nextCaptures = findMoves(botMultiChecker, true);
        if (!nextCaptures.empty()) {
            bestMove = nextCaptures[0];
        } else {
            botInMultiJump = false;
            botMultiChecker = nullptr;
            return;
        }
    } else {
        // Звичайний пошук найкращого ходу
        vector<Move> allMoves = findAllMoves(false);
        if (allMoves.empty()) {
            gameOver = true;
            playerWon = true;
            whiteWon = true;
            return;
        }

        // Намагаємося вибрати хід, де поб'ємо найбільше шашок
        bestMove = allMoves[0];
        for (auto& move : allMoves) {
            if (move.capturedCheckers.size() > bestMove.capturedCheckers.size()) {
                bestMove = move;
            }
        }

        // Якщо бити нічого — беремо випадковий хід
        if (bestMove.capturedCheckers.empty()) {
            bestMove = allMoves[rand() % allMoves.size()];
        }
    }

    moveChecker(bestMove);

    // Перевіряємо, чи може бот цією ж шашкою стрибнути ще раз
    Checker* checkerAfterMove = findChecker(bestMove.endX, bestMove.endY);
    if (!bestMove.capturedCheckers.empty() && checkerAfterMove) {
        vector<Move> nextCaptures = findMoves(checkerAfterMove, true);
        if (!nextCaptures.empty()) {
            botInMultiJump = true;
            botMultiChecker = checkerAfterMove;
            return;
        }
    }

    botInMultiJump = false;
    botMultiChecker = nullptr;
}

// Перевірка, чи гра закінчилася (закінчились шашки або ходи)
void Board::checkWinner() {
    bool whiteExists = false;
    bool blackExists = false;

    for (auto& checker : checkers) {
        if (checker.isWhite) whiteExists = true;
        else blackExists = true;
    }

    if (!whiteExists) {
        gameOver = true; playerWon = false; whiteWon = false;
        return;
    }
    if (!blackExists) {
        gameOver = true; playerWon = true; whiteWon = true;
        return;
    }

    if (findAllMoves(true).empty()) {
        gameOver = true;
        playerWon = false;
        whiteWon = false;
    }
    if (findAllMoves(false).empty()) {
        gameOver = true;
        playerWon = true;
        whiteWon = true;
    }
}

// Малюємо все на екран за шарами: дошка -> підсвічування ходів -> шашки
void Board::draw(sf::RenderWindow& window) {
    window.draw(boardSprite);

    // Зелені підказки для ходів
    sf::RectangleShape moveLight(sf::Vector2f(80, 80));
    moveLight.setFillColor(sf::Color(0, 255, 0, 100));
    for (auto& move : possibleMoves) {
        moveLight.setPosition(move.endX * 80, move.endY * 80);
        window.draw(moveLight);
    }

    // Синє виділення обраної шашки
    if (selectedChecker) {
        sf::RectangleShape selectedLight(sf::Vector2f(80, 80));
        selectedLight.setPosition(selectedChecker->posX * 80, selectedChecker->posY * 80);
        selectedLight.setFillColor(sf::Color(0, 0, 255, 100));
        window.draw(selectedLight);
    }

    // Самі шашки (переводимо координати матриці 0-7 у пікселі вікна)
    for (auto& checker : checkers) {
        checker.sprite.setPosition(checker.posX * 80, checker.posY * 80);
        window.draw(checker.sprite);
    }
}
