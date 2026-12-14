//code by Noah Söng
#define MENU 0 // Menu state
#define PLAYING 1 // playing state
#define GAME_OVER 2 // game over state

void clearScreen();
void drawRectangle(int x, int y, int width, int height, unsigned char color);
void drawText(int x, int y, char *str, unsigned char color);

extern int winner;

// Global variables
int gameState = MENU; // State starts at MENU
int menuDrawn = 0;   // drawing menu first


// This function is taken from the lab 3 asignment with read button (sw)
int readMenuBtn(void){ // function to read the button on the DTEKV Board
    volatile int *btn = (volatile int*) 0x040000d0; // Dtek V button adress
    return *btn & 1;
    }

void menuScreen(){
    clearScreen();
    drawRectangle(100, 60, 120, 30, 0xFF); //White box
    drawRectangle(40, 140, 240, 20, 0x1C); //Green box
    drawText(144, 71, "PONG", 0x00);
    drawText(48, 146, "PRESS DTEK-V BUTTON TO START", 0x00);
    menuDrawn = 1;
    }

void gameOverScreen(){
    clearScreen();
    if (winner == 1){
        drawRectangle(10, 24, 150, 196, 0x1C); // green on the left
        drawText(40, 110, "LEFT WINS", 0xFF);
    }
    else {
        drawRectangle(160, 24, 150, 196, 0xE0); // red on the right
        drawText(190, 110, "RIGHT WINS", 0xFF);
    }
}
