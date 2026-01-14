#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <raylib.h>
#include "game.h"

int UpdateButton(Button *btn){
    Vector2 mousePos = GetMousePosition();
    btn->isHovering = CheckCollisionPointRec(mousePos, btn->bounds);

    if(btn->isHovering && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
        return 1;
    }
    return 0;
}

void DrawButton(Button btn){
    Color tint = btn.isHovering ? GRAY : WHITE; // Visual feedback
        
    DrawTexturePro(btn.texture, 
                  (Rectangle){ 0, 0, (float)btn.texture.width, (float)btn.texture.height },
                  btn.bounds, (Vector2){ 0, 0 }, 0.0f, tint);
}

void LoadLevel(Level *lvl,int idx,Texture2D texPenguin[5],
    Texture2D texSumo[8], Texture2D texRock, Texture2D texSushi[2], Texture2D texSnow) {
    //reset
    memset(lvl, 0, sizeof(Level));
    lvl->currentLevelIndex = idx;

    //copy the initial level settings to my current level
    lvl->MAP_WIDTH = ALL_DIMENSIONS[idx].width;
    lvl->MAP_HEIGHT = ALL_DIMENSIONS[idx].height;

    memcpy(lvl->tileMap, ALL_TILES[idx], sizeof(lvl->tileMap));
    memcpy(lvl->objectMap, ALL_OBJECTS[idx], sizeof(lvl->objectMap));

    //initialize win condition
    lvl->win = 0;
    

    //object counter
    int ROCK_COUNT = 0, SUSHI_COUNT = 0, SNOW_COUNT = 0;
    for (int y = 0; y < lvl->MAP_HEIGHT; y++) {
        for (int x = 0; x < lvl->MAP_WIDTH; x++) {
            if (lvl->objectMap[y][x] == OBJECT_ROCK)  ROCK_COUNT++;
            if (lvl->objectMap[y][x] == OBJECT_SUSHI) SUSHI_COUNT++;
            if (lvl->objectMap[y][x] == OBJECT_SNOW) SNOW_COUNT++;
        }
    }

    lvl->RockCount  = ROCK_COUNT;
    lvl->SushiCount = SUSHI_COUNT;
    lvl->SnowCount = SNOW_COUNT;

    int TOTAL_COUNT = 2 + ROCK_COUNT + SUSHI_COUNT + SNOW_COUNT;
    lvl->TotalCount = TOTAL_COUNT;


    //initialize objects
    lvl->objects = malloc(sizeof(Object) * TOTAL_COUNT);
    int ROCK_INDEX = 2, SNOW_INDEX = ROCK_COUNT + 2, SUSHI_INDEX = SNOW_INDEX + SNOW_COUNT;

    for (int y = 0; y < lvl->MAP_HEIGHT; y++){
        for (int x = 0; x < lvl->MAP_WIDTH; x++){
            if(lvl->objectMap[y][x] == OBJECT_PENGUIN){
                lvl->objects[0] = (Object){
                    .gridX = x, 
                    .gridY = y, 
                    .visualPos = (Vector2){ x * TILE_SIZE, y * TILE_SIZE },
                    .type = OBJECT_PENGUIN,
                    .moveSpeed = 3.0f,
                    .currentDir = DIR_DOWN,
                    .currentFrame = 0,
                    .sprites[DIR_UP][0]    = texPenguin[0],
                    .sprites[DIR_UP][1]    = texPenguin[4],
                    .sprites[DIR_DOWN][0]  = texPenguin[1],
                    .sprites[DIR_DOWN][1]    = texPenguin[4],
                    .sprites[DIR_LEFT][0]  = texPenguin[2],
                    .sprites[DIR_LEFT][1]    = texPenguin[4],
                    .sprites[DIR_RIGHT][0] = texPenguin[3],
                    .sprites[DIR_RIGHT][1]    = texPenguin[4],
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
                    .sprites[DIR_UP][0]    = texSumo[0],
                    .sprites[DIR_UP][1]    = texSumo[1],
                    .sprites[DIR_DOWN][0]  = texSumo[2],
                    .sprites[DIR_DOWN][1]  = texSumo[3],
                    .sprites[DIR_LEFT][0]  = texSumo[4],
                    .sprites[DIR_LEFT][1]  = texSumo[5],
                    .sprites[DIR_RIGHT][0] = texSumo[6],
                    .sprites[DIR_RIGHT][1] = texSumo[7],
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

            if(lvl->objectMap[y][x] == OBJECT_SNOW){
                lvl->objects[SNOW_INDEX++] = (Object){
                    .gridX = x, 
                    .gridY = y, 
                    .visualPos = (Vector2){ x * TILE_SIZE, y * TILE_SIZE },
                    .type = OBJECT_SNOW,
                    .moveSpeed = 0.0f,
                    .currentDir = DIR_DOWN,
                    .currentFrame = 0,
                    .sprites[DIR_DOWN][0]  = texSnow,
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

void RestartLevel(Level *lvl, Texture2D texPenguin[5],
    Texture2D texSumo[8], Texture2D texRock, Texture2D texSushi[2], Texture2D texSnow) {
    int idx = lvl->currentLevelIndex;

    UnloadLevel(lvl);

    LoadLevel(lvl, idx, texPenguin, texSumo, texRock, texSushi, texSnow);
}

void DrawTiles(Level *lvl, Texture2D texFloor, Texture2D texWall, Texture2D texIce, Texture2D texWater){

    for (int y = 0; y < lvl->MAP_HEIGHT; y++){
        for (int x = 0; x < lvl->MAP_WIDTH; x++){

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

void ClampCamera(Camera2D *cam, Vector2 targetPos, int mapW_tiles, int mapH_tiles, int viewW, int viewH) {
    // Convert tile dimensions to pixels
    float mapW = (float)mapW_tiles * TILE_SIZE;
    float mapH = (float)mapH_tiles * TILE_SIZE;

    cam->target = targetPos;

    // --- Horizontal Clamping/Centering ---
    if (mapW <= viewW) {
        // Map is smaller than screen: Force camera to the middle of the map
        cam->target.x = mapW / 2.0f;
        cam->offset.x = viewW / 2.0f;
    } else {
        // Map is larger than screen: Standard clamping
        cam->offset.x = viewW / 2.0f;
        if (cam->target.x < viewW / 2.0f) cam->target.x = viewW / 2.0f;
        if (cam->target.x > mapW - viewW / 2.0f) cam->target.x = mapW - viewW / 2.0f;
    }

    // --- Vertical Clamping/Centering ---
    if (mapH <= viewH) {
        // Map is shorter than screen: Force camera to the middle of the map
        cam->target.y = mapH / 2.0f;
        cam->offset.y = viewH / 2.0f;
    } else {
        // Map is taller than screen: Standard clamping
        cam->offset.y = viewH / 2.0f;
        if (cam->target.y < viewH / 2.0f) cam->target.y = viewH / 2.0f;
        if (cam->target.y > mapH - viewH / 2.0f) cam->target.y = mapH - viewH / 2.0f;
    }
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
    if (x < 0 || x >= lvl->MAP_WIDTH || y < 0 || y >= lvl->MAP_HEIGHT) return 0;
    //other object
    if(lvl->objectMap[y][x] != OBJECT_EMPTY) return 0;
    //wall(penguin can dive under wall)
    if(lvl->tileMap[y][x] == TILE_WALL){
        if(p->isDiving) return 1;
        else return 0;
    }

    //water
    if(p->type != OBJECT_PENGUIN && lvl->tileMap[y][x] == TILE_WATER) return 0;
    if(lvl->tileMap[p->gridY][p->gridX] == TILE_WALL && lvl->tileMap[y][x] != TILE_WATER) return 0;

    return 1;
}

int isSlipping(Level *lvl, Object *p){
    if (p->gridX < 0 || p->gridX >= lvl->MAP_WIDTH || p->gridY < 0 || p->gridY >= lvl->MAP_HEIGHT) return 0;

    return (p->type == OBJECT_SUMO || p->type == OBJECT_ROCK) && lvl->tileMap[p->gridY][p->gridX] == TILE_ICE;
}

int CanPush(Level *lvl, int currentX, int currentY, Vector2 dir, int *EndRockX, int *EndRockY){
    int nextX = currentX + (int)dir.x;
    int nextY = currentY + (int)dir.y;

    if (nextX < 0 || nextX >= lvl->MAP_WIDTH || nextY < 0 || nextY >= lvl->MAP_HEIGHT) {
        return 0; // Can't push off the edge of the world
    }

    if (lvl->objectMap[nextY][nextX] == OBJECT_ROCK) return CanPush(lvl, nextX, nextY, dir, EndRockX, EndRockY);
    if (lvl->tileMap[nextY][nextX] == TILE_WALL) return 0;
    if (lvl->tileMap[nextY][nextX] == TILE_WATER) return 0;
    if (lvl->objectMap[nextY][nextX] == OBJECT_PENGUIN) return 0;
    if (lvl->objectMap[nextY][nextX] == OBJECT_SUSHI) return 0;
    if (lvl->objectMap[nextY][nextX] == OBJECT_SNOW) return 0;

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
                
                if(lvl->tileMap[p->gridY][p->gridX] != TILE_WALL){
                    if(lvl->tileMap[p->gridY][p->gridX] == TILE_WATER){
                        p->isDiving = 0;
                    }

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

            if(p->type == OBJECT_PENGUIN && lvl->objectMap[targetY][targetX] == OBJECT_SNOW){
                
                if((lvl->tileMap[p->gridY][p->gridX] != TILE_WATER) && (lvl->tileMap[p->gridY][p->gridX] != TILE_WALL)){
                    Object *targetSnow = GetObjectAt(lvl, targetX, targetY);
                    targetSnow->type = OBJECT_EMPTY;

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

    //each button

    Button StartButton = {
        .bounds = {271, 170, 128, 64},
        .texture = LoadTexture("assets/start.png"),
        .isHovering = 0
    };

    Button HomeButton = {
        .bounds = {542, 340, 48, 48},
        .texture = LoadTexture("assets/home.png"),
        .isHovering = 0
    };

    Button RestartButton = {
        .bounds = {600, 332, 64, 64},
        .texture = LoadTexture("assets/restart.png"),
        .isHovering = 0
    };

    Button LeftArrow = {
        .bounds = {73, 320, 64,64},
        .texture = LoadTexture("assets/leftarrow.png"),
        .isHovering = 0
    };

    Button RightArrow = {
        .bounds = {533, 320, 64,64},
        .texture = LoadTexture("assets/rightarrow.png"),
        .isHovering = 0
    };

    Button Level0Button = {
        .bounds = {73, 64, 128,64},
        .texture = LoadTexture("assets/Level0.png"),
        .isHovering = 0
    };

    Button Level1Button = {
        .bounds = {271, 64, 128,64},
        .texture = LoadTexture("assets/Level1.png"),
        .isHovering = 0
    };

    Button Level2Button = {
        .bounds = {469, 64, 128,64},
        .texture = LoadTexture("assets/Level2.png"),
        .isHovering = 0
    };

    Button Level3Button = {
        .bounds = {73, 192, 128,64},
        .texture = LoadTexture("assets/Level3.png"),
        .isHovering = 0
    };

    Button Level4Button = {
        .bounds = {271, 192, 128,64},
        .texture = LoadTexture("assets/Level4.png"),
        .isHovering = 0
    };

    Button Level5Button = {
        .bounds = {469, 192, 128,64},
        .texture = LoadTexture("assets/Level5.png"),
        .isHovering = 0
    };

    Button Level6Button = {
        .bounds = {73, 64, 128,64},
        .texture = LoadTexture("assets/Level6.png"),
        .isHovering = 0
    };

    Button Level7Button = {
        .bounds = {271, 64, 128,64},
        .texture = LoadTexture("assets/Level7.png"),
        .isHovering = 0
    };

    Button Level8Button = {
        .bounds = {469, 64, 128,64},
        .texture = LoadTexture("assets/Level8.png"),
        .isHovering = 0
    };

    Button Level9Button = {
        .bounds = {73, 192, 128,64},
        .texture = LoadTexture("assets/Level9.png"),
        .isHovering = 0
    };

    //load colors and textures
    Color AONIGREEN = {79, 85, 43, 255};
    Texture2D texFloor = LoadTexture("assets/floor.png");
    Texture2D texWall  = LoadTexture("assets/wall.png");
    Texture2D texIce   = LoadTexture("assets/ice.png");
    Texture2D texWater = LoadTexture("assets/water.png");
    Texture2D texPenguin[5] = {
        LoadTexture("assets/penguin_up.png"),
        LoadTexture("assets/penguin_down.png"),
        LoadTexture("assets/penguin_left.png"),
        LoadTexture("assets/penguin_right.png"),
        LoadTexture("assets/penguin_diving.png")
    };
    Texture2D texSumo[8] = {
        LoadTexture("assets/sumo_up1.png"),
        LoadTexture("assets/sumo_up2.png"),
        LoadTexture("assets/sumo_down1.png"),
        LoadTexture("assets/sumo_down2.png"),
        LoadTexture("assets/sumo_left1.png"),
        LoadTexture("assets/sumo_left2.png"),
        LoadTexture("assets/sumo_right1.png"),
        LoadTexture("assets/sumo_right2.png")
    };
    Texture2D texRock = LoadTexture("assets/rock.png");
    Texture2D texSushi[2] = {
        LoadTexture("assets/sushi_salmon.png"),
        LoadTexture("assets/sushi_shrimp.png")
    };
    Texture2D texSnow = LoadTexture("assets/snow.png");

    Texture2D texlogo1 = LoadTexture("assets/player1logo.png");
    Texture2D texlogo2 = LoadTexture("assets/player2logo.png");
    Texture2D texwin = LoadTexture("assets/win.png");

    //current level. where we actually play
    Level level = {0};  
    level.currentLevelIndex = 0;

    //switch between screens
    GameState state = STATE_START;


    int gameViewHeight = WINDOW_HEIGHT - taskbarHeight;
    
    int bordersize = 10;

    int screenWidth = (WINDOW_WIDTH - bordersize*3)/2;
    int screenHeight = gameViewHeight - bordersize*2;

    //initialize screen
    RenderTexture2D screenPenguin = LoadRenderTexture(screenWidth, screenHeight);
    RenderTexture2D screenSumo    = LoadRenderTexture(screenWidth, screenHeight);

    //initialize camera
    Camera2D camPenguin = { 0 };
    camPenguin.zoom = 1.0f;
    camPenguin.offset = (Vector2){ (screenWidth / 2.0f), screenHeight / 2.0f };
    
    Camera2D camSumo = { 0 };
    camSumo.zoom = 1.0f;
    camSumo.offset = (Vector2){ (screenWidth / 2.0f), screenHeight / 2.0f };

    while (!WindowShouldClose())
    {   
        //logic phase
        switch (state){
            case STATE_START:{
                if (IsKeyPressed(KEY_ENTER) || UpdateButton(&StartButton)) {
                    state = STATE_HOME_1;
                }
            } break;

            case STATE_HOME_1:{
                if (IsKeyPressed(KEY_LEFT) || UpdateButton(&LeftArrow)) {
                    state = STATE_HOME_2;
                }
                if (IsKeyPressed(KEY_RIGHT) || UpdateButton(&RightArrow)) {
                    state = STATE_HOME_2;
                }

                if (UpdateButton(&Level0Button)) {
                    LoadLevel(&level, 0, texPenguin, texSumo, texRock, texSushi, texSnow);
                    state = STATE_PLAYING;
                }
                if (UpdateButton(&Level1Button)) {
                    LoadLevel(&level, 1, texPenguin, texSumo, texRock, texSushi, texSnow);
                    state = STATE_PLAYING;
                }
                if (UpdateButton(&Level2Button)) {
                    LoadLevel(&level, 2, texPenguin, texSumo, texRock, texSushi, texSnow);
                    state = STATE_PLAYING;
                }
                if (UpdateButton(&Level3Button)) {
                    LoadLevel(&level, 3, texPenguin, texSumo, texRock, texSushi, texSnow);
                    state = STATE_PLAYING;
                }
                if (UpdateButton(&Level4Button)) {
                    LoadLevel(&level, 4, texPenguin, texSumo, texRock, texSushi, texSnow);
                    state = STATE_PLAYING;
                }
                if (UpdateButton(&Level5Button)) {
                    LoadLevel(&level, 5, texPenguin, texSumo, texRock, texSushi, texSnow);
                    state = STATE_PLAYING;
                }
            } break;

            case STATE_HOME_2:{
                if (IsKeyPressed(KEY_LEFT) || UpdateButton(&LeftArrow)) {
                    state = STATE_HOME_1;
                }
                if (IsKeyPressed(KEY_RIGHT) || UpdateButton(&RightArrow)) {
                    state = STATE_HOME_1;
                }

                if (UpdateButton(&Level6Button)) {
                    LoadLevel(&level, 6, texPenguin, texSumo, texRock, texSushi, texSnow);
                    state = STATE_PLAYING;
                }
                if (UpdateButton(&Level7Button)) {
                    LoadLevel(&level, 7, texPenguin, texSumo, texRock, texSushi, texSnow);
                    state = STATE_PLAYING;
                }
                if (UpdateButton(&Level8Button)) {
                    LoadLevel(&level, 8, texPenguin, texSumo, texRock, texSushi, texSnow);
                    state = STATE_PLAYING;
                }
                if (UpdateButton(&Level9Button)) {
                    LoadLevel(&level, 9, texPenguin, texSumo, texRock, texSushi, texSnow);
                    state = STATE_PLAYING;
                }
            }break;

            case STATE_PLAYING:{
                //taskbar logic
                if(IsKeyPressed(KEY_R) || UpdateButton(&RestartButton)){
                    RestartLevel(&level, texPenguin, texSumo, texRock, texSushi, texSnow);
                }
                if (IsKeyPressed(KEY_H) || UpdateButton(&HomeButton)) {
                    UnloadLevel(&level);
                    state = STATE_HOME_1;
                    break;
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

                // --- Camera Clamp ---
                ClampCamera(&camPenguin, level.objects[0].visualPos, level.MAP_WIDTH, level.MAP_HEIGHT, screenWidth, screenHeight);
                ClampCamera(&camSumo, level.objects[1].visualPos, level.MAP_WIDTH, level.MAP_HEIGHT, screenWidth, screenHeight);
            } break;

            case STATE_WIN:{
                //taskbar logic
                if(IsKeyPressed(KEY_R) || UpdateButton(&RestartButton)){
                    RestartLevel(&level,texPenguin, texSumo, texRock, texSushi, texSnow);
                    state = STATE_PLAYING;
                }
                if (IsKeyPressed(KEY_H) || UpdateButton(&HomeButton)) {
                    UnloadLevel(&level);
                    state = STATE_HOME_1;
                }
            } break;
        }

        //drawing phase
        if(state == STATE_START){
            BeginDrawing();
            ClearBackground(AONIGREEN);

            DrawButton(StartButton);

            EndDrawing();
        }
        else if (state == STATE_HOME_1){
            BeginDrawing();
            ClearBackground(AONIGREEN);

            DrawButton(LeftArrow);
            DrawButton(RightArrow);

            DrawButton(Level0Button);
            DrawButton(Level1Button);
            DrawButton(Level2Button);
            DrawButton(Level3Button);
            DrawButton(Level4Button);
            DrawButton(Level5Button);

            EndDrawing();
        }
        else if (state == STATE_HOME_2){
            BeginDrawing();
            ClearBackground(AONIGREEN);

            DrawButton(LeftArrow);
            DrawButton(RightArrow);

            DrawButton(Level6Button);
            DrawButton(Level7Button);
            DrawButton(Level8Button);
            DrawButton(Level9Button);

            EndDrawing();
        }
        else if (state == STATE_PLAYING || state == STATE_WIN){
            BeginTextureMode(screenPenguin);
                ClearBackground(BLACK);
                BeginMode2D(camPenguin);
                    DrawTiles(&level, texFloor, texWall, texIce, texWater);
                    for(int i = 0; i < level.TotalCount; i++) DrawObject(&level.objects[i]);
                EndMode2D();
            EndTextureMode();

            // --- 2. Draw Sumo's Side ---
            BeginTextureMode(screenSumo);
                ClearBackground(BLACK);
                BeginMode2D(camSumo);
                    DrawTiles(&level, texFloor, texWall, texIce, texWater);
                    for(int i = 0; i < level.TotalCount; i++) DrawObject(&level.objects[i]);
                EndMode2D();
            EndTextureMode();

            BeginDrawing();
                ClearBackground(AONIGREEN);
        
                // Draw Penguin (Start after the first border)
                DrawTextureRec(screenPenguin.texture, 
                    (Rectangle){ 0, 0, (float)screenWidth, (float)-screenHeight }, 
                    (Vector2){ (float)bordersize, (float)bordersize }, WHITE);

                // Draw Sumo (Start after: border + screen + border)
                DrawTextureRec(screenSumo.texture, 
                    (Rectangle){ 0, 0, (float)screenWidth, (float)-screenHeight }, 
                    (Vector2){ (float)(bordersize * 2 + screenWidth), (float)bordersize }, WHITE);
                
                //UI and text go here.

                //win screen
                if(state == STATE_WIN){
                    DrawTexture(texwin, 20,10, WHITE);
                    DrawTexture(texwin, 360,10, WHITE);
                }
                
                //taskbar
                DrawTexture(texlogo1, 0, 315, WHITE);
                DrawTexture(texlogo2, 330, 315, WHITE);
                DrawButton(HomeButton);
                DrawButton(RestartButton);

            EndDrawing();
        }
    }
    CloseWindow();
    return 0;
}