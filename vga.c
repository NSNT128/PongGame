//code by Plumberboy25
#define SCREEN_WIDTH  320
#define SCREEN_HEIGHT 240
#define BUFFER_1_ADD 0x08000000
#define BUFFER_2_ADD (0x08000000 + SCREEN_HEIGHT * SCREEN_WIDTH )


//VGA and DMA VGA address
volatile unsigned char *VGA = (volatile unsigned char *)0x08000000; 
volatile int *VGA_CTRL = (volatile int *)0x04000100; 

void clearScreen(){
    volatile unsigned int *vgaptr = (volatile unsigned int *)VGA;
    for (int i = 0; i < SCREEN_HEIGHT*SCREEN_WIDTH/4; i++){ 
    //clears 4 pixels at the time
    vgaptr[i] = 0x00000000;
    }
}


void bufferSwap(){
    *(VGA_CTRL + 1) = (unsigned int)VGA;//tells controller where back buffer is
    *(VGA_CTRL + 0) = 0; //requests swap
    while ((*(VGA_CTRL+3) & 1) != 0){
    //waits until the status is ready
    }
    //swaps buffer
    if ((unsigned int)VGA == BUFFER_1_ADD){
        VGA = (volatile unsigned char*) BUFFER_2_ADD;
    } 
    else if ((unsigned int)VGA == BUFFER_2_ADD){
        VGA = (volatile unsigned char*) BUFFER_1_ADD;
    }
}

void init_VGA(){
    //clears buffers
    VGA = (volatile unsigned char *)BUFFER_1_ADD;
    clearScreen();
    VGA = (volatile unsigned char *)BUFFER_2_ADD;
    clearScreen();
    
    *(VGA_CTRL + 1) = BUFFER_1_ADD; //displays buffer1
    *(VGA_CTRL + 0) = 0;

    //waits until swap i ready
    while ((*(VGA_CTRL + 3) & 1) != 0){}
    //
    VGA = (volatile unsigned char *)BUFFER_2_ADD;
}
