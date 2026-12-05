#include "ui.h"
#include "raylib.h"
#include <string>

Rectangle cardRectangle(int index)
{
    int row = index / 4;
    int col = index % 4;
    return { 82.0f + col * 112.0f, 150.0f + row * 112.0f,
             100.0f, 100.0f };
}

Rectangle restartRectangle()
{
    return { 430, 30, 140, 44 };
}

void drawCentered(const char* text, Rectangle rect, int size, Color color)
{
    int width = MeasureText(text, size);
    DrawText(text,
             static_cast<int>(rect.x + (rect.width - width) / 2),
             static_cast<int>(rect.y + (rect.height - size) / 2),
             size, color);
}

void handleInput(GameState& game, std::mt19937& random)
{
    if (IsKeyPressed(KEY_R))
    {
        game = createGame(random);
        return;
    }
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        return;

    Vector2 mouse = GetMousePosition();
    if (CheckCollisionPointRec(mouse, restartRectangle()))
    {
        game = createGame(random);
        return;
    }
    for (int i = 0; i < static_cast<int>(game.cards.size()); ++i)
    {
        if (CheckCollisionPointRec(mouse, cardRectangle(i)))
        {
            openCard(game, i);
            return;
        }
    }
}

void drawGame(const GameState& game)
{
    Color background{ 21, 30, 53, 255 };
    Color hidden{ 48, 69, 111, 255 };
    Color matched{ 32, 75, 64, 255 };
    Color face{ 241, 243, 250, 255 };
    const std::array<Color, 8> palette{
        Color{ 220, 145, 35, 255 }, Color{ 218, 82, 109, 255 },
        Color{ 132, 103, 211, 255 }, Color{ 57, 140, 205, 255 },
        Color{ 43, 163, 117, 255 }, Color{ 229, 115, 53, 255 },
        Color{ 187, 78, 154, 255 }, Color{ 64, 107, 205, 255 }
    };

    ClearBackground(background);
    DrawText("MEMORY GAME", 30, 34, 30, RAYWHITE);
    Rectangle restart = restartRectangle();
    DrawRectangleRounded(restart, 0.25f, 8, hidden);
    drawCentered("Restart", restart, 20, RAYWHITE);

    std::string moves = "Moves: " + std::to_string(game.moves);
    std::string pairs = "Pairs: " + std::to_string(game.pairsFound) + " / 8";
    DrawText(moves.c_str(), 82, 108, 24, RAYWHITE);
    DrawText(pairs.c_str(), 338, 108, 24, RAYWHITE);

    for (int i = 0; i < static_cast<int>(game.cards.size()); ++i)
    {
        const Card& card = game.cards[i];
        Rectangle rect = cardRectangle(i);
        Color fill = hidden;
        if (card.state == CardState::Open) fill = face;
        if (card.state == CardState::Matched) fill = matched;
        DrawRectangleRounded(rect, 0.18f, 8, fill);

        if (card.state == CardState::Hidden)
        {
            drawCentered("?", rect, 48, RAYWHITE);
        }
        else
        {
            char symbol[]{ static_cast<char>('A' + card.value), '\0' };
            Color textColor = card.state == CardState::Matched
                ? RAYWHITE : palette[card.value];
            drawCentered(symbol, rect, 48, textColor);
        }
    }

    const char* message = "Choose a card";
    if (isWon(game)) message = "You win! All pairs found.";
    else if (game.second.has_value()) message = "Not a match!";
    else if (game.first.has_value()) message = "Choose the second card";
    drawCentered(message, { 0, 610, 600, 34 }, 24,
                 isWon(game) ? GREEN : RAYWHITE);
    drawCentered("Click a card | R to restart", { 0, 653, 600, 24 },
                 18, LIGHTGRAY);
}
