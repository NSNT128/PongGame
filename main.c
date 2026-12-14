// Defines
#define SCREEN_WIDTH  320
#define SCREEN_HEIGHT 240

//grabs global variables from menu.c
extern int gameState, menuDrawn;
//redefining constants
#define MENU 0 // Menu state
#define PLAYING 1 // playing state
#define GAME_OVER 2 // game over state

//grabs scores from score.c
extern int leftScore, rightScore;

void handle_interrupt(unsigned cause)
{}

//seed for ball direction randomizer
unsigned int seed = 0;

//Functions from other c files
void drawBall(void);
void moveBall(void);
void goal(void);
void updatePaddles(void);
void createWalls(void);
void drawMiddle(void);
void drawPlatforms(void);
void updateScore(int leftScore, int rightScore);
int get_btn(void);
void drawPaddles();
void drawRectangle(int x, int y, int width, int height, unsigned char color);
int readMenuBtn();
void clearScreen();
void init_VGA();
void init_btn();
void menuScreen();
void bufferSwap();
void drawChar(int x, int y, char c, unsigned char color);
void drawText(int x, int y, char *str, unsigned char color);
void gameOverScreen();
void resetBall();
void resetPaddles();
void resetScore();
void counterReset();
void counterPrint();


void gameStart(){
    menuDrawn = 0; // so the menu draws again next time
    gameState = PLAYING;
}

void gameLoop(){
    //updates coordinates
    moveBall();
    updatePaddles();
    goal();

    clearScreen();
    createWalls();
    drawMiddle(); //To repair the erased white lines when ball passes through
    drawPaddles();
    drawBall();
    updateScore(leftScore, rightScore);
}

int main()
{
    init_VGA();
    init_btn();
    gameState = MENU;
    // Gamestate made by Noah Söng

    int framecount = 0;
    int csrprint = 0; //flag for print

    while (1)
    {
    seed += 1; //starts counting as soon as program starts

        if (gameState == MENU){ // If current state is in menu, draw menu and wait for btn press
            menuScreen(); // Draws the menu every frame (needed because of the two buffers)
            if (readMenuBtn() == 1){ // Starts game if button is pressed
                gameStart();
            }
        }

        else if (gameState == PLAYING){ // Playing state
            if ((csrprint == 0) && (framecount == 0)){
                counterReset();
            }
            gameLoop();
            framecount += 1;
            if ((csrprint == 0) && (framecount == 120)){
                counterPrint();
                csrprint = 1;//raises print occured
            }
        }

        else if (gameState == GAME_OVER){
            gameOverScreen(); // draws the win screen every frame
            if (readMenuBtn() == 1){
                resetBall();
                resetPaddles();
                resetScore();
                gameState = MENU;
                
            }
        }
        bufferSwap();

        for (int i = 0; i < 1000000; i++) //taken from lecture 5
            asm volatile("nop");      
    }
}