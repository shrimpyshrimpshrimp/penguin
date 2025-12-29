#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <raylib.h>

const int WINDOW_WIDTH = 1280, WINDOW_HEIGHT = 720;
const int TILE_SIZE = 32;
const int MAP_WIDTH = 12, MAP_HEIGHT = 9;

typedef enum {
    TILE_FLOOR = 0,
    TILE_WALL = 1,
    TILE_ICE = 2,
    TILE_ROCK = 3
} TileType;

TileType worldMap[MAP_HEIGHT][MAP_WIDTH] = {
    {1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,2,2,2,2,2,2,0,3,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,1,1,1,1,1,1,1,1,1,1,1}
};

typedef enum {
    CHAR_PENGUIN,
    CHAR_SUMO
} CharacterType;

typedef enum {
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
} Direction;

typedef struct Player {

    CharacterType type;

    // Grid-based position
    int gridX;
    int gridY;

    // Visual position
    Vector2 visualPos;
    
    // Movement state
    bool isMoving;
    Vector2 moveDir;
    
    float moveProgress; // 0.0 to 1.0 (used to animate between tiles)
    float moveSpeed;

    Texture2D sprites[4][2];
    Direction currentDir;
    int currentFrame;

} Player;

void DrawPlayer(Player *p){
    DrawTextureV(p->sprites[p->currentDir][p->currentFrame], p->visualPos, WHITE);
}

bool IsWalkable(int x, int y, Player *p) {
    if (x < 0 || x >= MAP_WIDTH || y < 0 || y >= MAP_HEIGHT) return false;
    if (worldMap[y][x] == TILE_WALL) return false;
    return true;
}

void HandleInput(Player *p) {
    // Only accept new input if the player isn't currently moving or sliding
    if (p->isMoving) return;

    Vector2 dir = { 0, 0 };

    if (p ->type == CHAR_PENGUIN) {
        // Penguin uses WASD
        if (IsKeyDown(KEY_W)){
            dir.y = -1;
            p->currentDir = DIR_UP;
        }
        else if (IsKeyDown(KEY_S)){
            dir.y = 1;
            p->currentDir = DIR_DOWN;
        }
        else if (IsKeyDown(KEY_A)){
            dir.x = -1;
            p->currentDir = DIR_LEFT;
        }
        else if (IsKeyDown(KEY_D)){
            dir.x = 1;
            p->currentDir = DIR_RIGHT;
        }
    } 
    else if (p->type == CHAR_SUMO) {
        // Sumo uses Arrow Keys
        if (IsKeyDown(KEY_UP)){
            dir.y = -1;
            p->currentDir = DIR_UP;
        }
        else if (IsKeyDown(KEY_DOWN)){
            dir.y = 1;
            p->currentDir = DIR_DOWN;
        }
        else if (IsKeyDown(KEY_LEFT)){
            dir.x = -1;
            p->currentDir = DIR_LEFT;
        }
        else if (IsKeyDown(KEY_RIGHT)){
            dir.x = 1;
            p->currentDir = DIR_RIGHT;
        }
    }

    if (dir.x != 0 || dir.y != 0) {
        int targetX = p->gridX + (int)dir.x;
        int targetY = p->gridY + (int)dir.y;

        if (IsWalkable(targetX, targetY, p)) {
            p->moveDir = dir;
            p->moveProgress = 0.0f;
            p->isMoving = true;
        }
    }
}

void UpdatePlayer(Player *p) {
    if (p->isMoving) {
        p->moveProgress += p->moveSpeed * GetFrameTime();
        
        //switch between frames for sumo animation
        if (p->moveProgress > 0.5f) {
            p->currentFrame = 1;
        } else {
            p->currentFrame = 0;
        }

        //for smooth movement
        if (p->moveProgress >= 1.0f) {
            p->moveProgress = 0.0f;
            p->isMoving = false;
            
            p->gridX += (int)p->moveDir.x;
            p->gridY += (int)p->moveDir.y;

            p->currentFrame = 0;
        }
    
        // Calculate visual position
        // Start Point: Current Grid * Tile Size
        // Destination: (Current Grid + Direction) * Tile Size
        float startX = p->gridX * TILE_SIZE;
        float startY = p->gridY * TILE_SIZE;
        float destX = (p->gridX + p->moveDir.x) * TILE_SIZE;
        float destY = (p->gridY + p->moveDir.y) * TILE_SIZE;
        
        // "Lerp" moves the visualPos between start and destination based on progress
        p->visualPos.x = startX + (destX - startX) * p->moveProgress;
        p->visualPos.y = startY + (destY - startY) * p->moveProgress;
        }
        else {
        // If not moving, keep the visual position snapped to the grid
        p->visualPos.x = p->gridX * TILE_SIZE;
        p->visualPos.y = p->gridY * TILE_SIZE;
    }
}


int main(void)
{
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Penguin");
    SetTargetFPS(60);
    
    Player penguin = {
        .gridX = 2, 
        .gridY = 2, 
        .visualPos = (Vector2){ 2 * TILE_SIZE, 2 * TILE_SIZE },
        .type = CHAR_PENGUIN,
        .moveSpeed = 4.0f,
        .currentDir = DIR_DOWN,
        .currentFrame = 0,
        .sprites[DIR_UP][0]    = LoadTexture("assets/penguin_up.png"),
        .sprites[DIR_UP][1]    = LoadTexture("assets/penguin_up.png"),
        .sprites[DIR_DOWN][0]  = LoadTexture("assets/penguin_down.png"),
        .sprites[DIR_DOWN][1]  = LoadTexture("assets/penguin_down.png"),
        .sprites[DIR_LEFT][0]  = LoadTexture("assets/penguin_left.png"),
        .sprites[DIR_LEFT][1]  = LoadTexture("assets/penguin_left.png"),
        .sprites[DIR_RIGHT][0] = LoadTexture("assets/penguin_right.png"),
        .sprites[DIR_RIGHT][1] = LoadTexture("assets/penguin_right.png"),
        .isMoving = false

    };
    
    Player sumo = {
        .gridX = 5, 
        .gridY = 2, 
        .visualPos = (Vector2){ 5 * TILE_SIZE, 2 * TILE_SIZE },
        .type = CHAR_SUMO,
        .moveSpeed = 1.0f,
        .currentDir = DIR_DOWN,
        .currentFrame = 0,
        .sprites[DIR_UP][0]    = LoadTexture("assets/sumo_up1.png"),
        .sprites[DIR_UP][1]    = LoadTexture("assets/sumo_up2.png"),
        .sprites[DIR_DOWN][0]  = LoadTexture("assets/sumo_down1.png"),
        .sprites[DIR_DOWN][1]  = LoadTexture("assets/sumo_down2.png"),
        .sprites[DIR_LEFT][0]  = LoadTexture("assets/sumo_left1.png"),
        .sprites[DIR_LEFT][1]  = LoadTexture("assets/sumo_left2.png"),
        .sprites[DIR_RIGHT][0] = LoadTexture("assets/sumo_right1.png"),
        .sprites[DIR_RIGHT][1] = LoadTexture("assets/sumo_right2.png"),
        .isMoving = false
    };

    while (!WindowShouldClose())
    {
        HandleInput(&penguin);
        HandleInput(&sumo);
        UpdatePlayer(&penguin);
        UpdatePlayer(&sumo);

        BeginDrawing();
        ClearBackground(BLACK);

        DrawPlayer(&penguin);
        DrawPlayer(&sumo);

        EndDrawing();
    }
    CloseWindow();
    return 0;
}