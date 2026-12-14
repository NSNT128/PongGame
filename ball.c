    //Coded by Noah Söng

    //Defines
    #define SCREEN_WIDTH 320
    #define SCREEN_HEIGHT 240
    #define BALL_SIZE 6
    #define PADDLE_WIDTH 4  
    #define PADDLE_HEIGHT 40
    #define WIN_SCORE 11 //Win score
    #define GAME_OVER 2 // Game over state with value 2

    //Variables from other c files
    extern int paddle1x, paddle1y, paddle2x, paddle2y; //Declare the paddle coordinates
    extern int gameState; // Gamestate from main.c to handle GAME_OVER State
    extern int seed;

    //Functions from other c files
    void updateScore(int leftScore, int rightScore); // prototype for updatescore function in score.c
    void drawRectangle(int x, int y, int width, int height, unsigned char color);
    void resetPaddles();


    //Ball starts in the middle
    int xpos = 160;
    int ypos = 120;

    //Test with a given speed
    int xspeed = 5;
    int yspeed = -5;

    //Counter that speeds up ball
    int counter = 0;

    //Scores
    int leftScore = 0;
    int rightScore = 0;

    int winner = 0; // 1 = left won, 2 = right won

    void drawBall(void){
        drawRectangle(xpos, ypos, BALL_SIZE, BALL_SIZE, 0xFF);   // Draw ball
    }

    void ballCollision(void){
        if (ypos <= 24){ //Top wall collision
            yspeed = (-yspeed); //inverts y speed making the ball bounce on the walls.
            ypos = 24;
            counter ++;
        }

        if (ypos + BALL_SIZE >= 220){ // Bottom wall collision, ball size added
            yspeed = (-yspeed); //inverts y speed making the ball bounce on the walls.
            ypos = 220 - BALL_SIZE;
            counter ++;    
        }
        

        if (xpos <= paddle1x + PADDLE_WIDTH && xspeed <0 && ypos >= paddle1y && ypos <= paddle1y + PADDLE_HEIGHT){ //Left paddle collision
            xspeed = (-xspeed); //inverts x speed making the ball bounce on the paddles.
            xpos = paddle1x + PADDLE_WIDTH; //sets ball at the paddle edge due to bug in higher xspeed
            counter ++;
            
        }

        if(xpos + BALL_SIZE >= paddle2x && xspeed >0 && ypos >= paddle2y && ypos <= paddle2y + PADDLE_HEIGHT){ //Right paddle collision
            xspeed = (-xspeed); //inverts x speed making the ball bounce on the paddles.
            xpos = paddle2x - BALL_SIZE; //sets ball at the paddle edge due to bug in higher xspeed
            counter ++;
        }
    }

    void moveBall(void){

        xpos = xpos + (xspeed * (1 + (counter/2)));
        ypos = ypos + yspeed * (1 + (counter/5));
        
        ballCollision();
    }

    void randBall(){
    //func by Plumberboy25
    //psuedo randomizes start x direction
        if (seed % 2 == 0){
            xspeed = 5;
        }
        else{
            xspeed = -5;
        }
        //samething for start y
        if (seed % 3 == 0){
            yspeed = 5;
        }
        else{
            yspeed = -5;
        }
    }

    void resetBall(){
        randBall();
        xpos = 160;
        ypos = 120;

        counter = 0; //Reset collisioncounter
    }

    void playerWins(){

    }

    void goal(void){ // Goal function to check if ball passes left or right wall and updating score. Also resseting ballpos
            if (xpos + BALL_SIZE < paddle1x && xspeed <0){ // Goal on left side
                rightScore ++;
                updateScore(leftScore, rightScore);

                resetBall();
                resetPaddles();

            }

            if (xpos > paddle2x + PADDLE_WIDTH && xspeed >0) // Goal on right side
            {
                leftScore ++; 
                updateScore(leftScore, rightScore);

                resetBall();
                resetPaddles();
            }

            if (leftScore == WIN_SCORE){ // Checks if theres a left winner with 11 points
                winner = 1;
                resetBall();
                resetPaddles();
                
                gameState = GAME_OVER;
            }

            if (rightScore == WIN_SCORE){ // Checks if theres a right winner with 11 points
                winner = 2;
                resetBall();
                resetPaddles();
                
                gameState = GAME_OVER;
            }
    }

