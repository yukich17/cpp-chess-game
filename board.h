#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include "Checker.h"

using namespace std;

class Board {
private:
    sf::Texture boardTexture;
    sf::Texture whiteTexture;
    sf::Texture blackTexture;
    sf::Texture whiteKingTexture;
    sf::Texture blackKingTexture;
    sf::Sprite boardSprite;

public:
    Board();
    void restart();

    vector<Checker> checkers;
    Checker* selectedChecker = nullptr;
    vector<Move> possibleMoves;

    bool gameOver = false;
    bool playerWon = false;
    bool whiteWon = false; // Хто саме виграв (для 2 гравців)

    // Стан мультибиття для бота
    bool botInMultiJump = false;
    Checker* botMultiChecker = nullptr;

    bool isInsideBoard(int x, int y);
    Checker* findChecker(int x, int y);
    bool cellIsEmpty(int x, int y);
    vector<Move> findMoves(Checker* checker, bool onlyCaptures = false);
    vector<Move> findAllMoves(bool forWhite);
    void showMoves(Checker* checker, bool currentPlayer);
    bool moveChecker(Move move);
    bool moveSelectedChecker(int toX, int toY);
    void computerMove();
    void checkWinner();
    void draw(sf::RenderWindow& window);
};
