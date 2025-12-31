#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <raylib.h>

const int WINDOW_WIDTH = 320, WINDOW_HEIGHT = 384;
const int TILE_SIZE = 32;
const int MAP_WIDTH = 20, MAP_HEIGHT = 20;
const int taskbarHeight = 64;

const int LEVEL_COUNT = 10;

typedef enum {
    STATE_START,
    STATE_HOME,
    STATE_PLAYING,
    STATE_WIN
}GameState;

void DrawStartButton(){
    return;
}

typedef enum {
    TILE_FLOOR = 0,
    TILE_WALL = 1,
    TILE_ICE = 2,
    TILE_WATER = 3
} TileType;

const TileType ALL_TILES[LEVEL_COUNT][MAP_HEIGHT][MAP_WIDTH];

typedef enum {
    OBJECT_EMPTY = 0,
    OBJECT_PENGUIN = 1,
    OBJECT_SUMO = 2,
    OBJECT_ROCK = 3,
    OBJECT_SUSHI = 4
} ObjectType;

const ObjectType ALL_OBJECTS[LEVEL_COUNT][MAP_HEIGHT][MAP_WIDTH];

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

typedef struct {
    TileType   tileMap[MAP_HEIGHT][MAP_WIDTH];
    ObjectType objectMap[MAP_HEIGHT][MAP_WIDTH];

    Object *objects;
    int RockCount, SushiCount, TotalCount;

    int win;

} Level;

void LoadLevel(Level *lvl, const TileType tileMap[MAP_HEIGHT][MAP_WIDTH],
    const ObjectType objectMap[MAP_HEIGHT][MAP_WIDTH], Texture2D texRock, Texture2D texSushi[2]) {
    
    //copy the initial level settings to my current level
    memcpy(lvl->tileMap, tileMap, sizeof(lvl->tileMap));
    memcpy(lvl->objectMap, objectMap, sizeof(lvl->objectMap));

    //initialize win condition
    lvl->win = 0;
    

    //object counter
    int ROCK_COUNT = 0, SUSHI_COUNT = 0;
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (lvl->objectMap[y][x] == OBJECT_ROCK)  ROCK_COUNT++;
            if (lvl->objectMap[y][x] == OBJECT_SUSHI) SUSHI_COUNT++;
        }
    }

    lvl->RockCount  = ROCK_COUNT;
    lvl->SushiCount = SUSHI_COUNT;

    int TOTAL_COUNT = 2 + ROCK_COUNT + SUSHI_COUNT;
    lvl->TotalCount = TOTAL_COUNT;


    //initialize objects
    lvl->objects = malloc(sizeof(Object) * TOTAL_COUNT);
    int ROCK_INDEX = 2, SUSHI_INDEX = ROCK_COUNT + 2;

    for (int y = 0; y < MAP_HEIGHT; y++){
        for (int x = 0; x < MAP_WIDTH; x++){
            if(lvl->objectMap[y][x] == OBJECT_PENGUIN){
                lvl->objects[0] = (Object){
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
            if(lvl->objectMap[y][x] == OBJECT_SUMO){
                lvl->objects[1] = (Object){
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
            if(lvl->objectMap[y][x] == OBJECT_ROCK){
                lvl->objects[ROCK_INDEX++] = (Object){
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

            if(lvl->objectMap[y][x] == OBJECT_SUSHI){
                lvl->objects[SUSHI_INDEX] = (Object){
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
                lvl->objects[SUSHI_INDEX].sprites[DIR_DOWN][0]  = 
                (SUSHI_INDEX == TOTAL_COUNT - 1)? texSushi[0]: texSushi[1];

                SUSHI_INDEX++;
            }
        }
    }     

}

void UnloadLevel(Level *lvl) {
    free(lvl->objects);
    lvl->objects = NULL;
}

void RestartLevel(Level *lvl, const TileType tileMap[MAP_HEIGHT][MAP_WIDTH],
    const ObjectType objectMap[MAP_HEIGHT][MAP_WIDTH], Texture2D texRock, Texture2D texSushi[2]) {
    UnloadLevel(lvl);
    LoadLevel(lvl, tileMap, objectMap, texRock, texSushi);
}

void DrawTiles(Level *lvl, Texture2D texFloor, Texture2D texWall, Texture2D texIce, Texture2D texWater){

    for (int y = 0; y < MAP_HEIGHT; y++){
        for (int x = 0; x < MAP_WIDTH; x++){

            Vector2 pos = { (float)x * TILE_SIZE, (float)y * TILE_SIZE };

            switch (lvl->tileMap[y][x]) {
                case TILE_FLOOR: DrawTextureV(texFloor, pos, WHITE); break;
                case TILE_WALL:  DrawTextureV(texWall, pos, WHITE);  break;
                case TILE_ICE:   DrawTextureV(texIce, pos, WHITE);   break;
                case TILE_WATER: DrawTextureV(texWater, pos, WHITE); break;
            }
        }
    }
}

void DrawObject(Object *p){
    if(p->type == OBJECT_SUMO) DrawTextureV(p->sprites[p->currentDir][p->currentFrame], p->visualPos, WHITE);
    else if(p->type == OBJECT_PENGUIN) DrawTextureV(p->sprites[p->currentDir][p->isDiving], p->visualPos, WHITE);
    else if(p->type != OBJECT_EMPTY) DrawTextureV(p->sprites[DIR_DOWN][0], p->visualPos, WHITE);
}

Object* GetObjectAt(Level *lvl, int x, int y) {
    for (int i = 0; i < lvl->TotalCount; i++) {
        if (lvl->objects[i].gridX == x && lvl->objects[i].gridY == y) {
            return &lvl->objects[i];
        }
    }
    return NULL;
}

int isWalkable(Level *lvl, int x, int y, Object *p) {
    //boundary
    if (x < 0 || x >= MAP_WIDTH || y < 0 || y >= MAP_HEIGHT) return 0;
    //other object
    if(lvl->objectMap[y][x] != OBJECT_EMPTY) return 0;
    //wall(penguin can dive under wall)
    if(lvl->tileMap[y][x] == TILE_WALL){
        if(p->isDiving) return 1;
        else return 0;
    }
    if(lvl->tileMap[p->gridY][p->gridX] == TILE_WALL && lvl->tileMap[y][x] != TILE_WATER) return 0;

    //water
    if(p->type != OBJECT_PENGUIN && lvl->tileMap[y][x] == TILE_WATER) return 0;
    return 1;
}

int isSlipping(Level *lvl, Object *p){
    if (p->gridX < 0 || p->gridX >= MAP_WIDTH || p->gridY < 0 || p->gridY >= MAP_HEIGHT) return 0;

    return (p->type == OBJECT_SUMO || p->type == OBJECT_ROCK) && lvl->tileMap[p->gridY][p->gridX] == TILE_ICE;
}

int CanPush(Level *lvl, int currentX, int currentY, Vector2 dir, int *EndRockX, int *EndRockY){
    int nextX = currentX + (int)dir.x;
    int nextY = currentY + (int)dir.y;

    if (nextX < 0 || nextX >= MAP_WIDTH || nextY < 0 || nextY >= MAP_HEIGHT) {
        return 0; // Can't push off the edge of the world
    }

    if (lvl->objectMap[nextY][nextX] == OBJECT_ROCK) return CanPush(lvl, nextX, nextY, dir, EndRockX, EndRockY);
    if (lvl->tileMap[nextY][nextX] == TILE_WALL) return 0;
    if (lvl->tileMap[nextY][nextX] == TILE_WATER) return 0;
    if (lvl->objectMap[nextY][nextX] == OBJECT_PENGUIN) return 0;
    if (lvl->objectMap[nextY][nextX] == OBJECT_SUSHI) return 0;
    *EndRockX = currentX;
    *EndRockY = currentY;
    return 1;
}

void PushRocks(Level *lvl, int currentX, int currentY, Vector2 dir, int goalX, int goalY){
    if (currentX == goalX && currentY == goalY) return;

    Object *targetRock = GetObjectAt(lvl, currentX, currentY);

    if(targetRock != NULL && !targetRock->isMoving){
        //update objectMap
        lvl->objectMap[currentY][currentX] = OBJECT_EMPTY;
        lvl->objectMap[currentY + (int)dir.y][currentX + (int)dir.x] = OBJECT_ROCK;

        //proceed with the actual moving
        targetRock->moveDir = dir;
        targetRock->moveProgress = 0.0f;
        targetRock->isMoving = 1;
    }


    return PushRocks(lvl, currentX - dir.x, currentY - dir.y, dir, goalX, goalY);
}

void HandleInput(Level *lvl, Object *p) {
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

        if (isWalkable(lvl, targetX, targetY, p)) {
            if(p->type == OBJECT_PENGUIN){
                if((lvl->tileMap[p->gridY][p->gridX] ==  TILE_FLOOR ||lvl->tileMap[p->gridY][p->gridX] ==  TILE_ICE)
                    && lvl->tileMap[targetY][targetX] == TILE_WATER){
                    p->isDiving = 1;
                }

                if(lvl->tileMap[p->gridY][p->gridX] ==  TILE_WATER &&
                (lvl->tileMap[targetY][targetX] ==  TILE_FLOOR || lvl->tileMap[targetY][targetX] ==  TILE_ICE)){
                p->isDiving = 0;
            }
            }

            //update objectMap
            lvl->objectMap[p->gridY][p->gridX] = OBJECT_EMPTY;
            lvl->objectMap[targetY][targetX] = p->type;

            //proceed with the actual moving
            p->moveDir = dir;
            p->moveProgress = 0.0f;
            p->isMoving = 1;
        }

        else{
            if(p->type == OBJECT_SUMO
                && lvl->objectMap[targetY][targetX] == OBJECT_ROCK
                && lvl->tileMap[p->gridY][p->gridX] != TILE_ICE){
                int EndRockX, EndRockY;
                if(CanPush(lvl, targetX, targetY, dir, &EndRockX, &EndRockY)){
                    PushRocks(lvl, EndRockX, EndRockY, dir, p->gridX, p->gridY);
                    //update objectMap
                    lvl->objectMap[p->gridY][p->gridX] = OBJECT_EMPTY;
                    lvl->objectMap[targetY][targetX] = p->type;

                    //proceed with the actual moving
                    p->moveDir = dir;
                    p->moveProgress = 0.0f;
                    p->isMoving = 1;
                }
            }

            if(p->type != OBJECT_ROCK && lvl->objectMap[targetY][targetX] == OBJECT_SUSHI){
                (lvl->win)++;

                Object *targetSushi = GetObjectAt(lvl, targetX, targetY);
                targetSushi->type = OBJECT_EMPTY;

                //update objectMap
                lvl->objectMap[p->gridY][p->gridX] = OBJECT_EMPTY;
                lvl->objectMap[targetY][targetX] = p->type;

                //proceed with the actual moving
                p->moveDir = dir;
                p->moveProgress = 0.0f;
                p->isMoving = 1;
            }
        }


    }
}

void UpdateObject(Level *lvl, Object *p) {
    if (p->isMoving) {

        //moving logic
        if(isSlipping(lvl, p)){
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
            if (isSlipping(lvl, p)) {
                // Calculate next tile in the SAME direction
                int nextX = p->gridX + (int)p->moveDir.x;
                int nextY = p->gridY + (int)p->moveDir.y;

                // Check if he can slide into it
                if (isWalkable(lvl, nextX, nextY, p)) {

                    lvl->objectMap[p->gridY][p->gridX] = OBJECT_EMPTY;
                    
                    p->isMoving = 1; // FORCE him to keep moving
                }
                else{
                    lvl->objectMap[p->gridY][p->gridX] = p->type;
                }
            }
            else{
                lvl->objectMap[p->gridY][p->gridX] = p->type;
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

    //load textures
    Texture2D texFloor = LoadTexture("assets/floor.png");
    Texture2D texWall  = LoadTexture("assets/wall.png");
    Texture2D texIce   = LoadTexture("assets/ice.png");
    Texture2D texWater = LoadTexture("assets/water.png");
    Texture2D texRock = LoadTexture("assets/rock.png");
    Texture2D texSushi[2];
    texSushi[0] = LoadTexture("assets/sushi_salmon.png");
    texSushi[1] = LoadTexture("assets/sushi_shrimp.png");

    //current level. where we actually play
    Level level = {0};  
    
    //current level number tracker
    int currentLevel = 0;

    //switch between screens
    GameState state = STATE_START;

    //initialize camera
    int gameViewHeight = WINDOW_HEIGHT - taskbarHeight;
    Camera2D camera = { 0 };
    camera.target = (Vector2){ 0, 0 };
    camera.offset = (Vector2){ WINDOW_WIDTH/2.0f, gameViewHeight/2.0f };
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    //for changing camera perspective
    int cameraFocusIndex = 0; // 0 for Penguin, 1 for Sumo

    while (!WindowShouldClose())
    {   
        //logic phase
        switch (state){
            case STATE_START:{
                if (IsKeyPressed(KEY_ENTER)) {
                    state = STATE_HOME;
                }
            } break;

            case STATE_HOME:{
                if (IsKeyPressed(KEY_ENTER)) {
                    LoadLevel(&level, ALL_TILES[currentLevel], ALL_OBJECTS[currentLevel], texRock, texSushi);
                    state = STATE_PLAYING;
                }
            } break;

            case STATE_PLAYING:{
                //taskbar logic
                if(IsKeyPressed(KEY_R)){
                    RestartLevel(&level, ALL_TILES[currentLevel], ALL_OBJECTS[currentLevel], texRock, texSushi);
                }
                if (IsKeyPressed(KEY_ENTER)) {
                    UnloadLevel(&level);
                    state = STATE_HOME;
                }

                //check win
                if (level.win == level.SushiCount){
                    state = STATE_WIN;
                }

                //penguin and sumo are the only ones that take keyboard inputs
                HandleInput(&level, &level.objects[0]);
                HandleInput(&level, &level.objects[1]);

                //sushi is static so it doesn't need updates
                for(int i = 0; i < 2+level.RockCount; i++){
                    UpdateObject(&level, &level.objects[i]);
                }

                //camera perspective
                if (IsKeyPressed(KEY_ONE)) cameraFocusIndex = 0;
                if (IsKeyPressed(KEY_TWO)) cameraFocusIndex = 1;
                camera.target = level.objects[cameraFocusIndex].visualPos;

                // Limit Left/Top
                if (camera.target.x < WINDOW_WIDTH/2) camera.target.x = gameViewHeight/2;
                if (camera.target.y < gameViewHeight/2) camera.target.y = gameViewHeight/2;

                // Limit Right/Bottom
                int mapPixelWidth = MAP_WIDTH * TILE_SIZE;
                int mapPixelHeight = MAP_HEIGHT * TILE_SIZE;

                if (camera.target.x > mapPixelWidth - WINDOW_WIDTH/2) {
                    camera.target.x = mapPixelWidth - WINDOW_WIDTH/2;
                }
                if (camera.target.y > mapPixelHeight - gameViewHeight/2) {
                    camera.target.y = mapPixelHeight - gameViewHeight/2;
                }
            } break;

            case STATE_WIN:{
                //taskbar logic
                if(IsKeyPressed(KEY_R)){
                    RestartLevel(&level, ALL_TILES[currentLevel], ALL_OBJECTS[currentLevel], texRock, texSushi);
                    state = STATE_PLAYING;

                }
                if (IsKeyPressed(KEY_ENTER)) {
                    UnloadLevel(&level);
                    state = STATE_HOME;
                }
            } break;
        }

        //drawing phase
        if(state == STATE_START){
            BeginDrawing();
            ClearBackground(WHITE);

            EndDrawing();
        }
        else if (state == STATE_HOME){
            BeginDrawing();
            ClearBackground(BLACK);

            EndDrawing();
        }
        else if (state == STATE_PLAYING || state == STATE_WIN){
            BeginDrawing();
            ClearBackground(BLACK);

            BeginMode2D(camera);

            DrawTiles(&level, texFloor, texWall, texIce, texWater);

            for(int i = 0; i < level.TotalCount; i++){
                DrawObject(&level.objects[i]);
            }
            EndMode2D();

            //UI and text go here.
            if(state == STATE_WIN) DrawText("YOU WIN", 80, gameViewHeight/2-20,30, RED);
            
            //taskbar
            DrawRectangle(0, gameViewHeight, WINDOW_WIDTH, taskbarHeight, WHITE);


            EndDrawing();
        }
    }
    CloseWindow();
    return 0;
}

const TileType ALL_TILES[LEVEL_COUNT][MAP_HEIGHT][MAP_WIDTH] = {
    {//level 0
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,3,1,3,0,0,0,0,0,0,0,0,0,0,0,2,1},
        {1,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,2,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,2,3,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    },

    {//level 1
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    },

    {//level 2
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    },

    {//level 3
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    },

    {//level 4
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    },

    {//level 5
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    },

    {//level 6
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    },

    {//level 7
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    },

    {//level 8
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    },

    {//level 9
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    }
};

const ObjectType ALL_OBJECTS[LEVEL_COUNT][MAP_HEIGHT][MAP_WIDTH] = {
    {//level 0
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,3,3,0,0,3,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
    },

    {//level 1
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,1,2,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
    },

    {//level 2
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,1,2,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
    },

    {//level 3
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,1,2,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
    },

    {//level 4
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,1,2,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
    },

    {//level 5
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,1,2,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
    },

    {//level 6
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,1,2,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
    },

    {//level 7
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,1,2,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
    },

    {//level 8
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,1,2,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
    },

    {//level 9
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,1,2,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
    }
};