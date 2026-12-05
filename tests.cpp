#include "game.h"
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <iostream>

int main()
{
    std::mt19937 random{ 123 };
    GameState game = createGame(random);
    std::array<int, 8> counts{};
    for (const Card& card : game.cards)
    {
        assert(card.state == CardState::Hidden);
        assert(card.value >= 0 && card.value < 8);
        ++counts[card.value];
    }
    for (int count : counts) assert(count == 2);

    // Predictable deck for testing the rules.
    for (int i = 0; i < 16; ++i) game.cards[i].value = i / 2;
    assert(!openCard(game, -1));
    assert(!openCard(game, 16));
    assert(openCard(game, 0));
    assert(game.moves == 0);
    assert(!openCard(game, 0));
    assert(openCard(game, 2));
    assert(game.moves == 1);
    assert(!openCard(game, 4));
    updateGame(game, 0.5f);
    assert(game.cards[0].state == CardState::Open);
    updateGame(game, 0.5f);
    assert(game.cards[0].state == CardState::Hidden);
    assert(game.cards[2].state == CardState::Hidden);
    assert(!game.first.has_value() && !game.second.has_value());
    assert(game.pairsFound == 0);

    for (int i = 0; i < 16; i += 2)
    {
        assert(openCard(game, i));
        assert(openCard(game, i + 1));
        assert(game.cards[i].state == CardState::Matched);
        assert(game.cards[i + 1].state == CardState::Matched);
        assert(!openCard(game, i));
    }
    assert(game.moves == 9);
    assert(game.pairsFound == 8);
    assert(isWon(game));
    game = createGame(random);
    assert(game.moves == 0 && game.pairsFound == 0 && !isWon(game));
    assert(!game.first && !game.second && game.closeTimer == 0.0f);
    std::cout << "All tests passed!\n";
}
