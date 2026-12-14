#include "font8x8_basic.h" //This code is used from Daniel Hepper, github repo for vga text link at: https://github.com/dhepper/font8x8.

void drawRectangle(int x, int y, int width, int height, unsigned char color);

void drawChar(int x, int y, char c, unsigned char color){ //Draws char one by one
    for (int row = 0; row <= 7; row++){
        int bits = font8x8_basic[(int)c][row];

        for (int col = 0; col <= 7; col++){
            if ( (bits >> col) & 1 ){
            drawRectangle( x + col , y + row , 1, 1, color);
            }
        }    
    }
}

void drawText(int x, int y, char *str, unsigned char color){ // Draws an array of chars "string" with while loop until it reaches end
    int i = 0;
    while (str[i] != '\0'){
        drawChar( x + 8*i , y, str[i], color);
        i++;
    }
}
