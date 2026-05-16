
// =====================================
// TIMER
// =====================================

void timer(int value)
{
    if(gameState == PLAYING)
        gameTime++;

    glutTimerFunc(1000, timer, 0);
}

// =====================================
// SHOOT BULLETS
// =====================================

void shootBullet()
{
    for(int i=0; i<20; i++)
    {
        if(!bullets[i].active)
        {
            bullets[i].active = true;

            bullets[i].x =
                paddleX + paddleWidth / 2;

            bullets[i].y =
                paddleY + paddleHeight;

            break;
        }
    }
}

// =====================================
// KEYBOARD
// =====================================

void keyboard(unsigned char key,
              int x,
              int y)
{
    if(gameState == MENU)
    {
        if(key == '1')
            gameState = PLAYING;

        if(key == '2')
            gameState = HELP;

        if(key == '3')
            gameState = HIGHSCORE;

        if(key == '4')
            exit(0);
    }

    if(gameState == HELP ||
       gameState == HIGHSCORE)
    {
        if(key == 'b')
            gameState = MENU;
    }

    // SHOOT
    if(key == ' ')
    {
        if(shootingMode)
            shootBullet();
    }

    // PAUSE
    if(key == 'p')
    {
        if(gameState == PLAYING)
            gameState = PAUSED;

        else if(gameState == PAUSED)
            gameState = PLAYING;
    }

    // RESTART
    if(key == 'r')
    {
        score = 0;
        lives = 3;
        gameTime = 0;
        level = 1;

        paddleWidth = 140;

        initBricks();

        resetBall();

        gameState = PLAYING;
    }

    // MENU
    if(key == 'm')
    {
        score = 0;
        lives = 3;
        gameTime = 0;
        level = 1;

        initBricks();

        resetBall();

        gameState = MENU;
    }

    if(key == 27)
        exit(0);
}

// =====================================
// SPECIAL KEYS
// =====================================

void specialKeys(int key,
                 int x,
                 int y)
{
    if(gameState == PLAYING)
    {
        if(key == GLUT_KEY_LEFT)
        {
            paddleX -= 25;

            if(paddleX < 0)
                paddleX = 0;
        }

        if(key == GLUT_KEY_RIGHT)
        {
            paddleX += 25;

            if(paddleX + paddleWidth > WIDTH)
                paddleX =
                    WIDTH - paddleWidth;
        }
    }
}

// =====================================
// MOUSE
// =====================================

void mouseMotion(int x, int y)
{
    if(gameState == PLAYING)
    {
        paddleX =
            x - paddleWidth / 2;

        if(paddleX < 0)
            paddleX = 0;

        if(paddleX + paddleWidth > WIDTH)
            paddleX =
                WIDTH - paddleWidth;
    }
}

// =====================================
// DISPLAY
// =====================================

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // MENU
    if(gameState == MENU)
    {
        glColor3f(1,1,1);

        drawText(430, 600,
                 "DX BALL");

        drawText(350, 500,
                 "1. START GAME");

        drawText(350, 450,
                 "2. HELP");

        drawText(350, 400,
                 "3. HIGH SCORE");

        drawText(350, 350,
                 "4. EXIT");
    }

    // HELP
    else if(gameState == HELP)
    {
        glColor3f(1,1,1);

        drawText(430, 620,
                 "HELP");

        drawText(100, 550,
                 "Mouse / Arrow Keys = Move");

        drawText(100, 500,
                 "P = Pause");

        drawText(100, 450,
                 "R = Restart");

        drawText(100, 400,
                 "M = Menu");

        drawText(100, 350,
                 "SPACE = Shoot");

        drawText(100, 300,
                 "Orange Ball = Fireball");

        drawText(100, 250,
                 "White = Through Brick");
        drawText(100, 200,
                 "Red = shorten the paddle");

        drawText(100, 150,
                 "Blue = Shooting Mode");

        drawText(100, 100,
                 "Black = Instant Death");

        drawText(100, 50,
                 "Press B to go back");
    }

    // HIGH SCORE
    else if(gameState == HIGHSCORE)
    {
        glColor3f(1,1,1);

        char text[100];

        sprintf(text,
                "HIGH SCORE : %d",
                highScore);

        drawText(350, 350,
                 text);

        drawText(300, 250,
                 "Press B to go back");
    }

    // GAME
    else
    {
        drawPaddle();

        drawBall();

        drawBricks();

        drawPerk();

        drawBullets();

        glColor3f(1,1,1);

        char scoreText[50];
        sprintf(scoreText,
                "Score : %d",
                score);

        drawText(20, 20,
                 scoreText);

        char levelText[50];
        sprintf(levelText,
                "Level : %d / 10",
                level);

        drawText(420, 20,
                 levelText);

        char lifeText[50];
        sprintf(lifeText,
                "Lives : %d",
                lives);

        drawText(850, 20,
                 lifeText);

        char timeText[50];
        sprintf(timeText,
                "Time : %d",
                gameTime);

        drawText(450, 650,
                 timeText);

        if(gameState == PAUSED)
        {
            glColor3f(1,1,0);

            drawText(450, 350,
                     "PAUSED");
        }

        if(gameState == GAMEOVER)
        {
            glColor3f(1,0,0);

            drawText(430, 380,
                     "GAME OVER");

            drawText(350, 320,
                     "Press R to Restart");

            drawText(350, 280,
                     "Press M for Menu");
        }

        if(gameState == WIN)
        {
            glColor3f(0,1,0);

            drawText(450, 380,
                     "YOU WIN!");

            drawText(350, 320,
                     "Press R to Restart");

            drawText(350, 280,
                     "Press M for Menu");
        }
    }

    glutSwapBuffers();
}

// =====================================
// INIT
// =====================================

void init()
{
    glClearColor(0.05,
                 0.05,
                 0.15,
                 1);

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    gluOrtho2D(0,
               WIDTH,
               0,
               HEIGHT);
}

// =====================================
// MAIN
// =====================================

int main(int argc, char** argv)
{
    srand(time(0));

    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(WIDTH,
                       HEIGHT);

    glutCreateWindow("DX BALL");

    init();

    initBricks();

    playMusic();

    glutDisplayFunc(display);

    glutKeyboardFunc(keyboard);

    glutSpecialFunc(specialKeys);

    glutPassiveMotionFunc(mouseMotion);

    glutTimerFunc(16,
                  update,
                  0);

    glutTimerFunc(1000,
                  timer,
                  0);

    glutMainLoop();

    return 0;
}
