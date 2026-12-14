//code by Plumberboy25
#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240
//VGA and VGA DMA Adress
extern unsigned char *VGA;
extern int *VGA_CTRL;



void drawPixel(int x, int y, char color){
    if(x >= 0 && x <= 319 && y >= 0 && y <= 479)
        VGA[y * 320 + x] = color;
        

}

void drawRectangle(int x, int y, int width, int height, unsigned char color) { 
    for (int dy = 0; dy < height; dy++) {
        for (int dx = 0; dx < width; dx++) {
            drawPixel(x + dx, y + dy, color);
        }
    }
}

void createWalls(){
    drawRectangle(10,20,300,4,0xFF); //upper wall
    drawRectangle(10,220,300,4,0xFF); //lower wall
}

void drawMiddle(){
    for (int y = 29; y < 220; y+=12) // For loop with offset in y to draw the dashed line
    {
        drawRectangle(159, y, 2, 6, 0xFF);
    }
}

