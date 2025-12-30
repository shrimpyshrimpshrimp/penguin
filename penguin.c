#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>

const int WINDOW_WIDTH = 1280, WINDOW_HEIGHT = 720;
const int TILE_SIZE = 32;
const int MAP_WIDTH = 12, MAP_HEIGHT = 9;

typedef enum {
    TILE_FLOOR = 0,
    TILE_WALL = 1,
    TILE_ICE = 2,
} TileType;

TileType tileMap[MAP_HEIGHT][MAP_WIDTH] = {
    {1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,2,1},
    {1,0,0,0,0,0,0,0,0,0,2,1},
    {1,0,0,0,0,0,0,0,0,0,2,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,2,2,2,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,1,1,1,1,1,1,1,1,1,1,1}
};

void DrawTiles(){
    Texture2D texFloor = LoadTexture("assets/floor.png");
    Texture2D texWall  = LoadTexture("assets/wall.png");
    Texture2D texIce   = LoadTexture("assets/ice.png");

    for (int y = 0; y < MAP_HEIGHT; y++){
        for (int x = 0; x < MAP_WIDTH; x++){

            Vector2 pos = { (float)x * TILE_SIZE, (float)y * TILE_SIZE };

            switch (tileMap[y][x]) {
                case TILE_FLOOR: DrawTextureV(texFloor, pos, WHITE); break;
                case TILE_WALL:  DrawTextureV(texWall, pos, WHITE);  break;
                case TILE_ICE:   DrawTextureV(texIce, pos, WHITE);   break;
            }
        }
    }
}


typedef enum{
    OBJECT_EMPTY = 0,
    OBJECT_ROCK = 1,
    OBJECT_SUSHI = 2
}ObjectType;

ObjectType objectMap[MAP_HEIGHT][MAP_WIDTH] = {
    {0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,1,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,2,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0}
};

void DrawObjects(){
    Texture2D texRock = LoadTexture("assets/rock.png");
    Texture2D texSushi = LoadTexture("assets/sushi_salmon.png");

    for (int y = 0; y < MAP_HEIGHT; y++){
        for (int x = 0; x < MAP_WIDTH; x++){

            Vector2 pos = { (float)x * TILE_SIZE, (float)y * TILE_SIZE };

            switch (objectMap[y][x]) {
                case OBJECT_EMPTY: break;
                case OBJECT_ROCK:  DrawTextureV(texRock, pos, WHITE);  break;
                case OBJECT_SUSHI:   DrawTextureV(texSushi, pos, WHITE);   break;
            }
        }
    }
}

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
    int isMoving;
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

int IsWalkable(int x, int y, Player *p) {
    if (x < 0 || x >= MAP_WIDTH || y < 0 || y >= MAP_HEIGHT) return 0;
    if(tileMap[y][x] == TILE_WALL) return 0;
    return 1;
}

int isSlipping(Player *p){
    return p->type == CHAR_SUMO && tileMap[p->gridY][p->gridX] == TILE_ICE;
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
            p->isMoving = 1;
        }
    }
}

void UpdatePlayer(Player *p) {
    if (p->isMoving) {

        if(isSlipping(p)){
            //make it faster
            p->moveProgress += p->moveSpeed * GetFrameTime() * 1.5;
            p->currentFrame = 0;
        }

        else{
            p->moveProgress += p->moveSpeed * GetFrameTime();
        
            if (p->moveProgress < 0.5f) {
                p->currentFrame = 0;
            } else {
                p->currentFrame = 1;
            }
        }

        //for smooth movement
        if (p->moveProgress >= 1.0f) {
            p->moveProgress = 0.0f;
            p->isMoving = 0;
            
            p->gridX += (int)p->moveDir.x;
            p->gridY += (int)p->moveDir.y;

            if (isSlipping(p)) {
                
                // Calculate next tile in the SAME direction
                int nextX = p->gridX + (int)p->moveDir.x;
                int nextY = p->gridY + (int)p->moveDir.y;

                // Check if he can slide into it
                if (IsWalkable(nextX, nextY, p)) {
                    p->isMoving = 1; // FORCE him to keep moving
                }
            }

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
        .moveSpeed = 3.0f,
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
        .isMoving = 0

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
        .isMoving = 0
    };

    while (!WindowShouldClose())
    {
        HandleInput(&penguin);
        HandleInput(&sumo);
        UpdatePlayer(&penguin);
        UpdatePlayer(&sumo);

        BeginDrawing();
        ClearBackground(BLACK);
        DrawTiles();
        DrawObjects();

        DrawPlayer(&penguin);
        DrawPlayer(&sumo);

        EndDrawing();
    }
    CloseWindow();
    return 0;
}