#include <stdio.h>
#include "raylib.h"

#define SCREEN_WIDTH 600
#define SCREEN_HEIGH 600

#define COLS 12
#define ROWS 12

const int TILE_WIDTH = SCREEN_WIDTH / COLS;
const int TILE_HEIGH = SCREEN_HEIGH / ROWS;

typedef struct {
    int x;
    int y;
    bool isMine;
    bool isRevealed;
    bool isFlagged;
    int nearbyMineCount;
} sTile;

sTile grid[COLS][ROWS];
int revealedTilesCount;
int minesPresentCount;

void GameStartUp();
void GameUpdate();
void GameRender();
void GameShutDown();
void GameReset();
void ResetTiles(void);
void RenderTiles(void);
int CountNearbyMines(int, int);
bool IsTileIndexValid(int, int);
void RevealTile(int, int);

bool IsTileIndexValid(int col, int row){
    return col >= 0 && col < COLS && row > 0 && row < ROWS;
}

void RevealTile(int col, int row){
    if (grid[col][row].isFlagged || grid[col][row].isRevealed){
        return;
    }
    
    grid[col][row].isRevealed = true;
    
    if (grid[col][row].isMine){
        // game is over
    }
}

int CountNearbyMines(int col, int row){
    int count = 0;
    for (int col0ffset = -1; col0ffset <= 1; col0ffset++){
        for (int row0ffset = -1; row0ffset <= 1; row0ffset++){
            if (col0ffset == 0 && row0ffset == 0){
                continue;
            }
            
            if (grid[col + col0ffset][row + row0ffset].isMine){
                count++;
            }
        }
    }
    return count;
}

void ResetTiles(void) {
    for (int i = 0; i < COLS; i++) {
        for (int j = 0; j < ROWS; j++) {
            grid[i][j] = (sTile)
            {
                .x = i,
                .y = j,
                .isMine = false,
                .isRevealed = false,
                .isFlagged = false,
                .nearbyMineCount = -1
            };
        }
    }
    minesPresentCount = (int)(ROWS * COLS * 0.1f);
    int minesToPlace = minesPresentCount;
    
    while(minesToPlace > 0){
        int col = GetRandomValue(0, COLS);
        int row = GetRandomValue(0, ROWS);
        
        if (!grid[col][row].isMine){
            grid[col][row].isMine = true;
            minesToPlace--;
        }
    }
    
    for (int i = 0; i < COLS; i++){
        for (int j = 0; j < ROWS; j++){
            if (!grid[i][j].isMine){
                grid[i][j].nearbyMineCount = CountNearbyMines(i, j);
            }
        }
    }
}


void RenderTiles() {
    for (int i = 0; i < COLS; i++) {
        for (int j = 0; j < ROWS; j++) {
            int posX = grid[i][j].x * TILE_WIDTH;
            int posY = grid[i][j].y * TILE_HEIGH;
            
            DrawRectangleLines(posX, posY, TILE_WIDTH, TILE_HEIGH, WHITE);
            
           if (grid[i][j].isRevealed){
            
              if (grid[i][j].isMine){
                DrawRectangle(posX, posY, TILE_WIDTH, TILE_HEIGH, RED);
             } else if (grid[i][j].nearbyMineCount > 0){
                DrawText(
                    TextFormat("%d", grid[i][j].nearbyMineCount),
                    posX + 13,
                    posY + 4,
                    TILE_HEIGH - 8,
                    BLACK
                );
            }
           
          }
        }
    }
}

void GameStartUp() {
    InitAudioDevice();
    
    GameReset();
}

void GameUpdate(){
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        Vector2 mousePos = GetMousePosition();
        int col = (int)(mousePos.x / TILE_WIDTH);
        int row = (int)(mousePos.y / TILE_HEIGH);   
        
        if (IsTileIndexValid(col, row)){
            RevealTile(col, row);
        }
    }
}

void GameRender() {
    
    RenderTiles();
}

void GameReset() {
    ResetTiles();
}

void GameShutDown() {
    
    CloseAudioDevice();
}

int main()
{
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGH, "Minesweeper");
  SetTargetFPS(60);
  GameStartUp();

  while(!WindowShouldClose())
  {
     GameUpdate();

     BeginDrawing();
     ClearBackground(DARKBLUE);

     GameRender();
     
     EndDrawing();
  }

  GameShutDown();
  CloseWindow();

  return 0;
}