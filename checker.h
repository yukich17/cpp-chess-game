#pragma once

#include <SFML/Graphics.hpp>
#include <vector>

using namespace std;

struct Checker {

    int posX;
    int posY;

    bool isWhite;

    bool isKing = false;

    sf::Sprite sprite;
};

struct Move {

    int startX;
    int startY;

    int endX;
    int endY;

    vector<pair<int, int>> capturedCheckers;
};
