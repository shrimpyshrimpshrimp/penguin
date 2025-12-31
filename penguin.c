#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>

const int WINDOW_WIDTH = 1280, WINDOW_HEIGHT = 720;
const int TILE_SIZE = 32;
const int MAP_WIDTH = 12, MAP_HEIGHT = 9;

typedef enum {
    STATE_HOME,
    STATE_PLAYING,
    STATE_WIN
}GameState;

typedef enum {
    TILE_FLOOR = 0,
    TILE_WALL = 1,
    TILE_ICE = 2,
    TILE_WATER = 3
} TileType;

TileType tileMap[MAP_HEIGHT][MAP_WIDTH] = {
    {1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,2,1},
    {1,0,0,0,3,1,3,0,0,0,2,1},
    {1,0,0,0,3,0,0,0,0,0,2,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,2,2,2,3,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,1},
    {1,1,1,1,1,1,1,1,1,1,1,1}
};

void DrawTiles(Texture2D texFloor, Texture2D texWall, Texture2D texIce, Texture2D texWater){

    for (int y = 0; y < MAP_HEIGHT; y++){
        for (int x = 0; x < MAP_WIDTH; x++){

            Vector2 pos = { (float)x * TILE_SIZE, (float)y * TILE_SIZE };

            switch (tileMap[y][x]) {
                case TILE_FLOOR: DrawTextureV(texFloor, pos, WHITE); break;
                case TILE_WALL:  DrawTextureV(texWall, pos, WHITE);  break;
                case TILE_ICE:   DrawTextureV(texIce, pos, WHITE);   break;
                case TILE_WATER: DrawTextureV(texWater, pos, WHITE); break;
            }
        }
    }
}

typedef enum {
    OBJECT_EMPTY = 0,
    OBJECT_PENGUIN = 1,
    OBJECT_SUMO = 2,
    OBJECT_ROCK = 3,
    OBJECT_SUSHI = 4
} ObjectType;

ObjectType objectMap[MAP_HEIGHT][MAP_WIDTH] = {
    {0,0,0,0,0,0,0,0,0,0,0,0},
    {0,1,0,0,0,0,0,0,0,4,0,0},
    {0,2,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,3,3,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,4,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0}
    
};

typedef enum {
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
} Direction;

typedef struct Object {

    ObjectType type;

    // Grid-based position
    int gridX;
    int gridY;

    // Visual position
    Vector2 visualPos;
    
    // Movement state
    int isMoving;
    int isDiving;
    Vector2 moveDir;
    
    float moveProgress; // 0.0 to 1.0 (used to animate between tiles)
    float moveSpeed;

    Texture2D sprites[4][2];
    Direction currentDir;
    int currentFrame;

} Object;

void DrawObject(Object *p){
    if(p->type == OBJECT_SUMO) DrawTextureV(p->sprites[p->currentDir][p->currentFrame], p->visualPos, WHITE);
    else if(p->type == OBJECT_PENGUIN) DrawTextureV(p->sprites[p->currentDir][p->isDiving], p->visualPos, WHITE);
    else if(p->type != OBJECT_EMPTY) DrawTextureV(p->sprites[DIR_DOWN][0], p->visualPos, WHITE);
}

Object* GetObjectAt(int x, int y, Object* allObjects, int count) {
    for (int i = 0; i < count; i++) {
        if (allObjects[i].gridX == x && allObjects[i].gridY == y) {
            return &allObjects[i];
        }
    }
    return NULL;
}

int isWalkable(int x, int y, Object *p) {
    //boundary
    if (x < 0 || x >= MAP_WIDTH || y < 0 || y >= MAP_HEIGHT) return 0;
    //other object
    if(objectMap[y][x] != OBJECT_EMPTY) return 0;
    //wall(penguin can dive under wall)
    if(tileMap[y][x] == TILE_WALL){
        if(p->isDiving) return 1;
        else return 0;
    }
    if(tileMap[p->gridY][p->gridX] == TILE_WALL && tileMap[y][x] != TILE_WATER) return 0;

    //water
    if(p->type != OBJECT_PENGUIN && tileMap[y][x] == TILE_WATER) return 0;
    return 1;
}

int isSlipping(Object *p){
    if (p->gridX < 0 || p->gridX >= MAP_WIDTH || p->gridY < 0 || p->gridY >= MAP_HEIGHT) return 0;

    return (p->type == OBJECT_SUMO || p->type == OBJECT_ROCK) && tileMap[p->gridY][p->gridX] == TILE_ICE;
}

int CanPush(int currentX, int currentY, Vector2 dir, int *EndRockX, int *EndRockY){
    int nextX = currentX + (int)dir.x;
    int nextY = currentY + (int)dir.y;

    if (nextX < 0 || nextX >= MAP_WIDTH || nextY < 0 || nextY >= MAP_HEIGHT) {
        return 0; // Can't push off the edge of the world
    }

    if (objectMap[nextY][nextX] == OBJECT_ROCK) return CanPush(nextX, nextY, dir, EndRockX, EndRockY);
    if (tileMap[nextY][nextX] == TILE_WALL) return 0;
    if (objectMap[nextY][nextX] == OBJECT_PENGUIN) return 0;
    if (objectMap[nextY][nextX] == OBJECT_SUSHI) return 0;
    *EndRockX = currentX;
    *EndRockY = currentY;
    return 1;
}

void PushRocks(int currentX, int currentY, Vector2 dir, int goalX, int goalY, Object allObjects[], int count){
    if (currentX == goalX && currentY == goalY) return;

    Object *targetRock = GetObjectAt(currentX, currentY, allObjects, count);

    if(targetRock != NULL && !targetRock->isMoving){
        //update objectMap
        objectMap[currentY][currentX] = OBJECT_EMPTY;
        objectMap[currentY + (int)dir.y][currentX + (int)dir.x] = OBJECT_ROCK;

        //proceed with the actual moving
        targetRock->moveDir = dir;
        targetRock->moveProgress = 0.0f;
        targetRock->isMoving = 1;
    }


    return PushRocks(currentX - dir.x, currentY - dir.y, dir, goalX, goalY, allObjects, count);
}

void HandleInput(Object *p, Object allObjects[], int count, int *win) {
    // Only accept new input if the player isn't currently moving or sliding
    if (p->isMoving) return;

    Vector2 dir = { 0, 0 };

    if (p ->type == OBJECT_PENGUIN) {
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
    else if (p->type == OBJECT_SUMO) {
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

        if (isWalkable(targetX, targetY, p)) {
            if(p->type == OBJECT_PENGUIN){
                if((tileMap[p->gridY][p->gridX] ==  TILE_FLOOR || tileMap[p->gridY][p->gridX] ==  TILE_ICE)
                    && tileMap[targetY][targetX] == TILE_WATER){
                    p->isDiving = 1;
                }

                if(tileMap[p->gridY][p->gridX] ==  TILE_WATER &&
                (tileMap[targetY][targetX] ==  TILE_FLOOR || tileMap[targetY][targetX] ==  TILE_ICE)){
                p->isDiving = 0;
            }
            }

            //update objectMap
            objectMap[p->gridY][p->gridX] = OBJECT_EMPTY;
            objectMap[targetY][targetX] = p->type;

            //proceed with the actual moving
            p->moveDir = dir;
            p->moveProgress = 0.0f;
            p->isMoving = 1;
        }

        else{
            if(p->type == OBJECT_SUMO
                && objectMap[targetY][targetX] == OBJECT_ROCK
                && tileMap[p->gridY][p->gridX] != TILE_ICE){
                int EndRockX, EndRockY;
                if(CanPush(targetX, targetY, dir, &EndRockX, &EndRockY)){
                    PushRocks(EndRockX, EndRockY, dir, p->gridX, p->gridY, allObjects, count);
                    //update objectMap
                    objectMap[p->gridY][p->gridX] = OBJECT_EMPTY;
                    objectMap[targetY][targetX] = p->type;

                    //proceed with the actual moving
                    p->moveDir = dir;
                    p->moveProgress = 0.0f;
                    p->isMoving = 1;
                }
            }

            if(p->type != OBJECT_ROCK && objectMap[targetY][targetX] == OBJECT_SUSHI){
                (*win)++;

                Object *targetSushi = GetObjectAt(targetX, targetY, allObjects, count);
                targetSushi->type = OBJECT_EMPTY;

                //update objectMap
                objectMap[p->gridY][p->gridX] = OBJECT_EMPTY;
                objectMap[targetY][targetX] = p->type;

                //proceed with the actual moving
                p->moveDir = dir;
                p->moveProgress = 0.0f;
                p->isMoving = 1;
            }
        }


    }
}

void UpdateObject(Object *p) {
    if (p->isMoving) {

        //moving logic
        if(isSlipping(p)){
            //make it faster
            p->moveProgress += p->moveSpeed * GetFrameTime() * 1.5;
            p->currentFrame = 0;
        }
        else{
            p->moveProgress += p->moveSpeed * GetFrameTime();
            
            if(p->type == OBJECT_SUMO){
                if (p->moveProgress < 0.5f) {
                    p->currentFrame = 0;
                } else {
                    p->currentFrame = 1;
                }
            }
        }

        //for smooth movement
        if (p->moveProgress >= 1.0f) {
            p->moveProgress = 0.0f;
            p->isMoving = 0;
            
            p->gridX += (int)p->moveDir.x;
            p->gridY += (int)p->moveDir.y;

            //slipping logic
            if (isSlipping(p)) {
                // Calculate next tile in the SAME direction
                int nextX = p->gridX + (int)p->moveDir.x;
                int nextY = p->gridY + (int)p->moveDir.y;

                // Check if he can slide into it
                if (isWalkable(nextX, nextY, p)) {

                    objectMap[p->gridY][p->gridX] = OBJECT_EMPTY;
                    
                    p->isMoving = 1; // FORCE him to keep moving
                }
                else{
                    objectMap[p->gridY][p->gridX] = p->type;
                }
            }
            else{
                objectMap[p->gridY][p->gridX] = p->type;
            }

            p->currentFrame = 0;
        }
    
        // Calculate visual position
        //start point
        float startX = p->gridX * TILE_SIZE;
        float startY = p->gridY * TILE_SIZE;
        //destination point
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

    //tile texture
    Texture2D texFloor = LoadTexture("assets/floor.png");
    Texture2D texWall  = LoadTexture("assets/wall.png");
    Texture2D texIce   = LoadTexture("assets/ice.png");
    Texture2D texWater = LoadTexture("assets/water.png");

    //object counter
    int ROCK_COUNT = 0, SUSHI_COUNT = 0;
    for (int y = 0; y < MAP_HEIGHT; y++){
        for (int x = 0; x < MAP_WIDTH; x++){
            if(objectMap[y][x] == OBJECT_ROCK) ROCK_COUNT++;
            if(objectMap[y][x] == OBJECT_SUSHI) SUSHI_COUNT++;
        }
    }
    int TOTAL_COUNT = 2 + ROCK_COUNT + SUSHI_COUNT;    


    //object initialization
    Object objects[TOTAL_COUNT];
    int ROCK_INDEX = 2, SUSHI_INDEX = ROCK_COUNT + 2;
    Texture2D texRock = LoadTexture("assets/rock.png");
    Texture2D texSushi[2];
    texSushi[0] = LoadTexture("assets/sushi_salmon.png");
    texSushi[1] = LoadTexture("assets/sushi_shrimp.png");
    for (int y = 0; y < MAP_HEIGHT; y++){
        for (int x = 0; x < MAP_WIDTH; x++){
            if(objectMap[y][x] == OBJECT_PENGUIN){
                objects[0] = (Object){
                    .gridX = x, 
                    .gridY = y, 
                    .visualPos = (Vector2){ x * TILE_SIZE, y * TILE_SIZE },
                    .type = OBJECT_PENGUIN,
                    .moveSpeed = 3.0f,
                    .currentDir = DIR_DOWN,
                    .currentFrame = 0,
                    .sprites[DIR_UP][0]    = LoadTexture("assets/penguin_up.png"),
                    .sprites[DIR_UP][1]    = LoadTexture("assets/penguin_diving.png"),
                    .sprites[DIR_DOWN][0]  = LoadTexture("assets/penguin_down.png"),
                    .sprites[DIR_DOWN][1]    = LoadTexture("assets/penguin_diving.png"),
                    .sprites[DIR_LEFT][0]  = LoadTexture("assets/penguin_left.png"),
                    .sprites[DIR_LEFT][1]    = LoadTexture("assets/penguin_diving.png"),
                    .sprites[DIR_RIGHT][0] = LoadTexture("assets/penguin_right.png"),
                    .sprites[DIR_RIGHT][1]    = LoadTexture("assets/penguin_diving.png"),
                    .isMoving = 0,
                    .isDiving = 0
                };
            }
            if(objectMap[y][x] == OBJECT_SUMO){
                objects[1] = (Object){
                    .gridX = x, 
                    .gridY = y, 
                    .visualPos = (Vector2){ x * TILE_SIZE, y * TILE_SIZE },
                    .type = OBJECT_SUMO,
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
                    .isMoving = 0,
                    .isDiving = 0
                };
            }
            if(objectMap[y][x] == OBJECT_ROCK){
                objects[ROCK_INDEX++] = (Object){
                    .gridX = x, 
                    .gridY = y, 
                    .visualPos = (Vector2){ x * TILE_SIZE, y * TILE_SIZE },
                    .type = OBJECT_ROCK,
                    .moveSpeed = 1.0f,
                    .currentDir = DIR_DOWN,
                    .currentFrame = 0,
                    .sprites[DIR_DOWN][0]  = texRock,
                    .isMoving = 0,
                    .isDiving = 0
                };
            }

            if(objectMap[y][x] == OBJECT_SUSHI){
                objects[SUSHI_INDEX] = (Object){
                    .gridX = x, 
                    .gridY = y, 
                    .visualPos = (Vector2){ x * TILE_SIZE, y * TILE_SIZE },
                    .type = OBJECT_SUSHI,
                    .moveSpeed = 0.0f,
                    .currentDir = DIR_DOWN,
                    .currentFrame = 0,
                    .isMoving = 0,
                    .isDiving = 0
                };
                if (SUSHI_INDEX == TOTAL_COUNT-1) objects[SUSHI_INDEX].sprites[DIR_DOWN][0]  = texSushi[0];
                else objects[SUSHI_INDEX].sprites[DIR_DOWN][0] = texSushi[1];
                SUSHI_INDEX++;
            }
        }
    }       


    //switch between screens
    GameState state = STATE_PLAYING;

    //win condition
    int win = 0;

    while (!WindowShouldClose())
    {
        if (state == STATE_PLAYING){
            //check win
            if (win == SUSHI_COUNT) state = STATE_WIN;

            //penguin and sumo are the only ones that take keyboard inputs
            HandleInput(&objects[0], objects, TOTAL_COUNT, &win);
            HandleInput(&objects[1], objects, TOTAL_COUNT, &win);

            //sushi is static so it doesn't need updates
            for(int i = 0; i < 2+ROCK_COUNT; i++){
                UpdateObject(&objects[i]);
            }

            BeginDrawing();
            ClearBackground(BLACK);
            DrawTiles(texFloor, texWall, texIce, texWater);

            for(int i = 0; i < TOTAL_COUNT; i++){
                DrawObject(&objects[i]);
            }

            EndDrawing();
        }

        else if (state == STATE_WIN){
            BeginDrawing();
            ClearBackground(BLACK);
            DrawTiles(texFloor, texWall, texIce, texWater);

            for(int i = 0; i < TOTAL_COUNT; i++){
                DrawObject(&objects[i]);
            }
            
            DrawText("YOU WIN", MAP_WIDTH/2*TILE_SIZE, MAP_HEIGHT/2*TILE_SIZE,10, RED);

            EndDrawing();
        }
    }
    CloseWindow();
    return 0;
}