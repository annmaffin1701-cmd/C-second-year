#include "game.h"
#include <algorithm>

GameState createGame(std::mt19937& random)
{
    GameState game{};
    for (int i = 0; i < 16; ++i)
    {
        game.cards[i].value = i / 2;
    }
    std::shuffle(game.cards.begin(), game.cards.end(), random);
    return game;
}

bool openCard(GameState& game, int index)
{
    if (index < 0 || index >= static_cast<int>(game.cards.size()))
        return false;
    if (isWon(game) || game.second.has_value())
        return false;

    Card& card = game.cards[index];
    if (card.state != CardState::Hidden)
        return false;

    card.state = CardState::Open;
    if (!game.first.has_value())
    {
        game.first = index;
        return true;
    }

    game.second = index;
    ++game.moves;
    Card& firstCard = game.cards[*game.first];
    if (firstCard.value == card.value)
    {
        firstCard.state = CardState::Matched;
        card.state = CardState::Matched;
        ++game.pairsFound;
        game.first.reset();
        game.second.reset();
    }
    else
    {
        game.closeTimer = 1.0f;
    }
    return true;
}

void updateGame(GameState& game, float deltaTime)
{
    if (!game.second.has_value())
        return;

    game.closeTimer -= deltaTime;
    if (game.closeTimer <= 0.0f)
    {
        game.cards[*game.first].state = CardState::Hidden;
        game.cards[*game.second].state = CardState::Hidden;
        game.first.reset();
        game.second.reset();
        game.closeTimer = 0.0f;
    }
}

bool isWon(const GameState& game)
{
    return game.pairsFound == 8;
}
