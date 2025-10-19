#include <iostream>
#include <raylib.h>
#include <deque>
#include <raymath.h>

using namespace std;

Color background = {230, 240, 230, 255}; // light minty white-background
Color snakeColor = {60, 120, 80, 255};   // deep background
// Color grenn = {173, 204, 0, 255};
// Color darkGreen = {43, 51, 24, 255};

int cellSize = 30;
int cellCount = 25;
int offset = 75;
double lastUpdateTime = 0;

bool ElementInDeque(Vector2 element, deque<Vector2> deq)
{
    for (unsigned i = 0; i < deq.size(); i++)
    {
        if (Vector2Equals(element, deq[i]))
        {
            return true;
        }
    }
    return false;
}

bool eventTriggered(double interval)
{
    double currentTime = GetTime();
    if ((currentTime - lastUpdateTime) > interval)
    {
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}

class Snake
{
public:
    deque<Vector2> body = {Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}};
    Vector2 direction = {1, 0}; // moving right initially
    bool addSegment = false;

    void Draw()
    {
        for (unsigned i = 0; i < body.size(); i++)
        {
            float x = body[i].x;
            float y = body[i].y;
            Rectangle segment = Rectangle{offset + x * cellSize, offset + y * cellSize, (float)cellSize, (float)cellSize};
            DrawRectangleRounded(segment, 0.5, 6, snakeColor);
        }
    }

    void Update()
    {
        body.push_front(Vector2Add(body[0], direction));
        if (addSegment == true)
        {
            addSegment = false;
        }
        else
        {
            body.pop_back();
        }
    }

    void Reset()
    {
        body = {Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}};
        direction = {1, 0};
    }
};

class Food
{
public:
    Vector2 position;

    // Texture2D is a Raylib type that stores an image in GPU memory
    Texture2D texture;

    Food(deque<Vector2> snakeBody)
    {
        // Load the apple image from the file (loads into system RAM)
        Image image = LoadImage("apple.png");

        // Create a GPU texture from that image (for fast drawing)
        texture = LoadTextureFromImage(image);
        // Free the system-memory copy, since the texture is now on GPU
        UnloadImage(image);
        position = GenerateRandomPos(snakeBody);
    }

    ~Food()
    {
        UnloadTexture(texture);
    }

    void Draw()
    {
        // DrawTexture(texture, xPos, yPos, tintColor);
        // Convert grid coords to pixel coords by multiplying with cellSize
        // WHITE = no tint, draws the image with its normal colors
        DrawTextureEx(texture, {offset + position.x * cellSize, offset + position.y * cellSize}, 0, (float)cellSize / texture.width, WHITE);
    }

    Vector2 GenerateRandomCall()
    {
        float x = GetRandomValue(0, cellCount - 1);
        float y = GetRandomValue(0, cellCount - 1);
        return {x, y};
    }

    Vector2 GenerateRandomPos(deque<Vector2> snakeBody)
    {
        Vector2 position = GenerateRandomCall();
        while (ElementInDeque(position, snakeBody))
        {
            position = GenerateRandomCall();
        }
        return position;
    }
};

class Game
{
public:
    Snake snake = Snake();
    Food food = Food(snake.body);
    bool running = true;
    int score = 0;
    int bestScore = 0;
    string message = "Goodluck";
    Sound eatSound;
    Sound wallSound;

    Game()
    {
        InitAudioDevice();
        eatSound = LoadSound("assets/music_move.mp3");
        wallSound = LoadSound("assets/music_gameover.mp3");
    }

    ~Game()
    {
        UnloadSound(eatSound);
        UnloadSound(wallSound);
        CloseAudioDevice();
    }

    void DisplayMessage(string msg)
    {
        message = msg;
        if (score > 4)
        {
            message = "Focused";
        }
        if (score > 9)
        {
            message = "Fearless";
        }
        if (score > 14)
        {
            message = "Blazing";
        }
        if (score > 19)
        {
            message = "Awesome";
        }
        if (score > 24)
        {
            message = "Excellent";
        }
        if (score > 29)
        {
            message = "Dominant";
        }
        if (score > 34)
        {
            message = "Insane";
        }
        if (score > 39)
        {
            message = "Legendary";
        }
        if (score > 49)
        {
            message = "Immortal";
        }
    }

    void Draw()
    {
        food.Draw();
        snake.Draw();
    }

    void Update()
    {
        if (running)
        {
            snake.Update();
            CheckCollisionWithFood();
            CheckCollisionWithWalls();
            CheckCollisionWithSelf();
        }
    }

    void CheckCollisionWithFood()
    {
        if (Vector2Equals(snake.body[0], food.position))
        {
            food.position = food.GenerateRandomPos(snake.body);
            snake.addSegment = true;
            score++;
            PlaySound(eatSound);
            DisplayMessage("");
        }
    }

    void CheckCollisionWithSelf()
    {
        for (unsigned i = 1; i < snake.body.size(); i++)
        {
            if (Vector2Equals(snake.body[0], snake.body[i]))
            {
                GameOver();
            }
        }
    }

    void CheckCollisionWithWalls()
    {
        if (snake.body[0].x == cellCount || snake.body[0].x < 0)
        {
            GameOver();
        }
        else if (snake.body[0].y == cellCount || snake.body[0].y == -1)
        {
            GameOver();
        }
    }

    void GameOver()
    {
        snake.Reset();
        food.position = food.GenerateRandomPos(snake.body);
        running = false;
        if (score > bestScore)
        {
            bestScore = score;
        }
        score = 0;
        PlaySound(wallSound);
        message = "Try Again";
    }
};

int main()
{

    cout << "Starting Game...." << endl;
    InitWindow(2 * offset + cellSize * cellCount, 2 * offset + cellSize * cellCount, "Abdis Snake Game");
    SetTargetFPS(60);

    Game game = Game();

    while (WindowShouldClose() == false)
    {
        BeginDrawing();

        if (eventTriggered(0.2))
        {
            game.Update();
        }

        if (IsKeyPressed(KEY_UP) && game.snake.direction.y != 1)
        {
            game.snake.direction = {0, -1};
            game.running = true;
        }
        else if (IsKeyPressed(KEY_DOWN) && game.snake.direction.y != -1)
        {
            game.snake.direction = {0, 1};
            game.running = true;
        }
        else if (IsKeyPressed(KEY_LEFT) && game.snake.direction.x != 1)
        {
            game.snake.direction = {-1, 0};
            game.running = true;
        }
        else if (IsKeyPressed(KEY_RIGHT) && game.snake.direction.x != -1)
        {
            game.snake.direction = {1, 0};
            game.running = true;
        }

        // Drawing
        ClearBackground(background);
        DrawRectangleLinesEx(Rectangle{(float)offset - 5, (float)offset - 5, (float)cellSize * cellCount + 10, (float)cellSize * cellCount + 10}, 5, snakeColor); // rect, thickness, color
        DrawText("Abdis Snake Game", offset - 5, 20, 30, snakeColor);
        // text, posX, posY, fontSize, color
        game.Draw();
        DrawText(TextFormat("Score: %d", game.score), 700, 25, 30, snakeColor);
        DrawText(TextFormat("Best Score: %d", game.bestScore), offset - 5, 845, 30, snakeColor);
        DrawText(game.message.c_str(), 670, 845, 30, snakeColor);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}