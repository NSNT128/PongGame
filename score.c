// Made by Noah Söng

extern int leftScore, rightScore;

void set_displays(int display_number, int value){ //This function set_displays is copied from the Lab 3 assignment earlier in this course iS1500
  volatile int *segm7 = (volatile int*) 0x04000050;
  segm7 = segm7 + display_number*4; //Display number can go up to 5 maximum

  switch (value){ // The 7 segments are now flipped upside down because the board is upside down

  case 0:
    *segm7 = 64;
    break;
  case 1:
  *segm7 = 79;
    break;
  case 2:
  *segm7 = 36;
    break;
  case 3:
  *segm7 = 6;
    break;
  case 4:
  *segm7 = 11;
    break;
  case 5:
  *segm7 = 18;
    break;
  case 6:
  *segm7 = 16;
    break;
  case 7:
  *segm7 = 71;
    break;
  case 8:
  *segm7 = 0;
    break;
  case 9:
  *segm7 = 2;
    break;
  case 39:
  *segm7 = 255;
    break;
  }
}

void resetScore(){
  leftScore = 0;
  rightScore = 0;
}

void updateScore(int leftScore, int rightScore){ //Updates the left and right score on the leds on dtekv board
    set_displays(0, leftScore / 10);
    set_displays(1, leftScore % 10);
    set_displays(2, 39); // 39 to blank the middle
    set_displays(3, rightScore / 10);
    set_displays(4, rightScore % 10);
    set_displays(5, 39); //39 to blank the display


}