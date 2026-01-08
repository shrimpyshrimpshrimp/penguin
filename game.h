#ifndef GAME_H
#define GAME_H

#include <raylib.h>

#define WINDOW_WIDTH 670 //320*2+10*3
#define WINDOW_HEIGHT 404 //320+10*2+64
#define TILE_SIZE 32
#define taskbarHeight 64
#define LEVEL_COUNT 10
#define MAX_HEIGHT 50
#define MAX_WIDTH 50

typedef enum {
    STATE_START,
    STATE_HOME_1,
    STATE_HOME_2,
    STATE_PLAYING,
    STATE_WIN
}GameState;

typedef struct {
    Rectangle bounds;
    Texture2D texture;
    int isHovering;
} Button;

typedef struct {
    int width;
    int height;
}Dimensions;

typedef enum {
    TILE_FLOOR = 0,
    TILE_WALL = 1,
    TILE_ICE = 2,
    TILE_WATER = 3
} TileType;

typedef enum {
    OBJECT_EMPTY = 0,
    OBJECT_PENGUIN = 1,
    OBJECT_SUMO = 2,
    OBJECT_ROCK = 3,
    OBJECT_SUSHI = 4,
    OBJECT_SNOW = 5
} ObjectType;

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
    int currentLevelIndex;

    int MAP_WIDTH;
    int MAP_HEIGHT;

    TileType   tileMap[MAX_HEIGHT][MAX_WIDTH];
    ObjectType objectMap[MAX_HEIGHT][MAX_WIDTH];

    Object *objects;
    int RockCount, SushiCount, SnowCount, TotalCount;

    int win;

} Level;

extern const Dimensions ALL_DIMENSIONS[LEVEL_COUNT];
extern const TileType ALL_TILES[LEVEL_COUNT][MAX_HEIGHT][MAX_WIDTH];
extern const ObjectType ALL_OBJECTS[LEVEL_COUNT][MAX_HEIGHT][MAX_WIDTH];
#endif