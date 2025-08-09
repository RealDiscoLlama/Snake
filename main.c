#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>
#include <stdio.h>

// --- Simple SNAKE for Game Boy using GBDK-2020 ---
// 20x18 grid using background tiles (8x8 each).
// Tiles: 0=empty, 1=snake, 2=snake head, 3=food, 4=wall (unused).
// Controls: D-Pad to move, START pause, SELECT restart.
// Score shown as number at top-left (very simple).

#define GRID_W 20
#define GRID_H 18
#define MAX_LEN 200

typedef struct { int8_t x, y; } Seg;

static Seg snake[MAX_LEN];
static uint8_t length = 3;
static int8_t dx = 1, dy = 0;
static uint8_t running = 1;
static uint16_t score = 0;
static Seg food;

// --- 2bpp tile data (8x8). Each tile = 16 bytes ---
// Simple tiles with contrast for DMG
const unsigned char tiledata[] = {
    // 0: empty (black)
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    // 1: snake body (light gray block with border)
    0xFF,0xFF,0x81,0x81,0xBD,0xBD,0xA5,0xA5,0xA5,0xA5,0xBD,0xBD,0x81,0x81,0xFF,0xFF,
    // 2: snake head (white block)
    0xFF,0xFF,0x00,0x00,0xAA,0xAA,0x55,0x55,0x55,0x55,0xAA,0xAA,0x00,0x00,0xFF,0xFF,
    // 3: food (checker)
    0xAA,0xAA,0x55,0x55,0xAA,0xAA,0x55,0x55,0xAA,0xAA,0x55,0x55,0xAA,0xAA,0x55,0x55,
    // 4: wall (not used)
    0xFF,0xFF,0xFF,0xFF,0xC3,0xC3,0xC3,0xC3,0xC3,0xC3,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF
};

// Background map buffer (20x18)
static uint8_t map[GRID_W*GRID_H];

uint8_t rng8() { return (uint8_t)DIV_REG; } // quick&dirty

void clear_map() {
    for(uint8_t y=0;y<GRID_H;y++)
        for(uint8_t x=0;x<GRID_W;x++)
            map[y*GRID_W + x] = 0;
}

void draw_map() {
    set_bkg_tiles(0, 0, GRID_W, GRID_H, map);
}

void put_tile(uint8_t x, uint8_t y, uint8_t t) {
    if(x<GRID_W && y<GRID_H) map[y*GRID_W + x] = t;
}

uint8_t cell(uint8_t x, uint8_t y){
    if(x>=GRID_W || y>=GRID_H) return 4; // out of bounds
    return map[y*GRID_W + x];
}

void place_food(){
    uint8_t x,y;
    do {
        x = rng8() % GRID_W;
        y = (rng8()+3) % GRID_H;
    } while(cell(x,y)!=0);
    food.x = x; food.y = y;
    put_tile(x,y,3);
}

void reset_game(){
    length = 3; dx = 1; dy = 0; score = 0; running = 1;
    snake[0].x = 10; snake[0].y = 9;
    snake[1].x = 9;  snake[1].y = 9;
    snake[2].x = 8;  snake[2].y = 9;
    clear_map();
    for(uint8_t i=0;i<length;i++) put_tile(snake[i].x, snake[i].y, (i==0)?2:1);
    place_food();
    draw_map();
}

void shift_snake(int8_t nx, int8_t ny) {
    // move body
    for(int i=length-1;i>0;i--){ snake[i] = snake[i-1]; }
    snake[0].x = nx; snake[0].y = ny;
}

uint8_t collide_self(int8_t x, int8_t y){
    for(uint8_t i=1;i<length;i++){
        if(snake[i].x==x && snake[i].y==y) return 1;
    }
    return 0;
}

void set_score_digits(){
    // crude: show 3 digits in top-left using tiles 1/0 patterns
    // For simplicity, we won't draw numbers; score is implicit.
    // (Delta overlay shows fps/rom name; keeping HUD minimal.)
}

void step(){
    if(!running) return;

    int8_t nx = snake[0].x + dx;
    int8_t ny = snake[0].y + dy;

    // wrap around edges
    if(nx < 0) nx = GRID_W-1;
    if(ny < 0) ny = GRID_H-1;
    if(nx >= GRID_W) nx = 0;
    if(ny >= GRID_H) ny = 0;

    // collision with self
    if(collide_self(nx, ny)){
        running = 0;
        return;
    }

    // erase tail from map
    Seg tail = snake[length-1];
    put_tile(tail.x, tail.y, 0);

    // move
    shift_snake(nx, ny);

    // eat?
    if(nx == food.x && ny == food.y){
        if(length < MAX_LEN) {
            snake[length] = tail; // extend at tail
            length++;
        }
        score += 10;
        place_food();
    }

    // redraw head/body
    for(uint8_t i=0;i<length;i++){
        put_tile(snake[i].x, snake[i].y, (i==0)?2:1);
    }
    draw_map();
}

void input(){
    uint8_t jp = joypad();
    if(jp & J_START){
        running = !running;
        waitpadup();
    }
    if(jp & J_SELECT){
        reset_game();
        waitpadup();
    }
    if(jp & J_UP){
        if(dy!=1){ dx=0; dy=-1; }
    } else if(jp & J_DOWN){
        if(dy!=-1){ dx=0; dy=1; }
    } else if(jp & J_LEFT){
        if(dx!=1){ dx=-1; dy=0; }
    } else if(jp & J_RIGHT){
        if(dx!=-1){ dx=1; dy=0; }
    }
}

void main(){
    disable_interrupts();
    DISPLAY_OFF;

    // load tiles into background tile set starting at index 0
    set_bkg_data(0, 5, tiledata);
    clear_map();
    draw_map();

    SHOW_BKG; HIDE_WIN; HIDE_SPRITES;
    DISPLAY_ON;
    enable_interrupts();

    reset_game();

    uint8_t speed = 8; // lower is faster (frames between steps)
    uint8_t tick = 0;

    while(1){
        input();
        if(running){
            if(++tick >= speed){
                tick = 0;
                step();
            }
        }
        wait_vbl_done();
    }
}
