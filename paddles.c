//code by Plumberboy25
extern volatile unsigned char *VGA;
extern volatile int *VGA_CTRL;

void drawRectangle(int x, int y, int width, int height, unsigned char color);

//initializing paddle 1 position
int paddle1x = 10; 
int paddle1y = 107;
int paddle2x = 306;
int paddle2y = 107;

//defining attributes
#define PADHEIGHT 40
#define PADWIDTH 4

void init_btn(void){
    volatile int *dir = (volatile int*) 0x040000e4;
    //sets gpio direction 1,3,5,7 to input
    *dir &= ~(1 << 1) | (1 << 3) | (1 << 5) | (1 << 7);

}

int get_btn(void){
    volatile int *gpio = (volatile int*) 0x040000e0;

    int btn1 = (*gpio >> 1) & 1; //links the gpio[1] to button
    int btn2 = (*gpio >> 3) & 1; //links the gpio[3] to button
    int btn3 = (*gpio >> 5) & 1; //links the gpio[5] to button
    int btn4 = (*gpio >> 7) & 1; //links the gpio[7] to button

    return (btn4 << 3) | (btn3 << 2) | (btn2 << 1) | btn1;
}

void drawPaddles(){
    //left paddle, paddle 1
    drawRectangle(paddle1x, paddle1y, PADWIDTH, PADHEIGHT, 0xFF);

    //right paddle, paddle 2
    drawRectangle(paddle2x, paddle2y, PADWIDTH, PADHEIGHT, 0xFF);
}

void resetPaddles(){
    //reset left paddle
    paddle1y = 107;
    //reset right paddle
    paddle2y = 107;
}


void updatePaddles(){

    int btns = get_btn();
    //btn1 p2 up
    if ((btns & 1) && (paddle2y > 24)){ 
    paddle2y -= 5;    
    }
    //btn2 p2 down
    if ((btns & (1 << 1)) && (paddle2y + PADHEIGHT < 220)){
    paddle2y += 5;
    }
    //btn3 p1 up
    if ((btns & (1 << 2)) && (paddle1y > 24)){//up player1
    paddle1y -= 5;
    }
    //btn4 p1 down
    if ((btns & (1 << 3) ) && (paddle1y + PADHEIGHT < 220)){//down player1
    paddle1y += 5;
    }
    drawPaddles();
}
