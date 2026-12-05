#pragma once
#include <array>
#include <optional>
#include <random>

enum class CardState { Hidden, Open, Matched };

struct Card
{
    int value{};
    CardState state{ CardState::Hidden };
};

struct GameState
{
    std::array<Card, 16> cards{};
    std::optional<int> first;
    std::optional<int> second;
    int moves{};
    int pairsFound{};
    float closeTimer{};
};

GameState createGame(std::mt19937& random);
bool openCard(GameState& game, int index);
void updateGame(GameState& game, float deltaTime);
bool isWon(const GameState& game);
