#include <GL/freeglut.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include <mmsystem.h>
#include <string>
#include <sstream>

#pragma comment(lib, "winmm.lib")

// =====================================
// WINDOW
// =====================================

int WIDTH = 1000;
int HEIGHT = 700;

// =====================================
// GAME STATES
// =====================================

enum GameState
{
    MENU,
    HELP,
    HIGHSCORE,
    PLAYING,
    PAUSED,
    GAMEOVER,
    WIN
};

GameState gameState = MENU;

// =====================================
// SCORE / GAME
// =====================================

int score = 0;
int highScore = 0;
int lives = 3;
int gameTime = 0;
int level = 1;

// =====================================
// PADDLE
// =====================================

float paddleX = 420;
float paddleY = 40;

float paddleWidth = 140;
float paddleHeight = 20;

// SHOOTING MODE
bool shootingMode = false;

// =====================================
// BALL
// =====================================

float ballX = 500;
float ballY = 350;

float ballRadius = 10;

float ballSpeedX = 5;
float ballSpeedY = 5;

bool fireballMode = false;
bool throughBrick = false;

// =====================================
// BULLETS
// =====================================

struct Bullet
{
    float x, y;
    bool active;
};

Bullet bullets[20];

// =====================================
// BRICKS
// =====================================

struct Brick
{
    float x, y;
    int health;
};

Brick bricks[8][12];

// =====================================
// PERKS
// =====================================

struct Perk
{
    float x, y;
    int type;
    bool active;
};

Perk perk;

// =====================================
// TEXT
// =====================================

void drawText(float x,
              float y,
              const char* text)
{
    glRasterPos2f(x, y);

    for(int i=0; text[i] != '\0'; i++)
    {
        glutBitmapCharacter(
            GLUT_BITMAP_HELVETICA_18,
            text[i]
        );
    }
}

// =====================================
// SOUND (MP3 using MCI)
// =====================================

void playMP3(const char* filePath, bool loop = false)
{
    // Close any currently playing sound to avoid conflicts
    mciSendString("close sound_alias", NULL, 0, NULL);

    std::stringstream ss;
    ss << "open \"" << filePath << "\" type mpegvideo alias sound_alias";
    mciSendString(ss.str().c_str(), NULL, 0, NULL);

    if (loop)
        mciSendString("play sound_alias repeat", NULL, 0, NULL);
    else
        mciSendString("play sound_alias", NULL, 0, NULL);
}

void playSound(const char* effectName)
{
    // Map logical sound names to actual MP3 files
    if (strcmp(effectName, "wall.wav") == 0)
        playMP3("F:\\Downloads\\04. Boing.mp3");
    else if (strcmp(effectName, "dead.wav") == 0)
        playMP3("F:\\Downloads\\05. Byeball.mp3");
    else if (strcmp(effectName, "gameover.wav") == 0)
        playMP3("F:\\Downloads\\02. Bang.mp3");
    else if (strcmp(effectName, "hit.wav") == 0)
        playMP3("F:\\Downloads\\03. Bassdrum.mp3");
    else if (strcmp(effectName, "brick.wav") == 0)
        playMP3("F:\\Downloads\\07. Effect2.mp3");
    else if (strcmp(effectName, "shoot.wav") == 0)
        playMP3("F:\\Downloads\\06. Effect (1).mp3");
    else if (strcmp(effectName, "perk.wav") == 0)
        playMP3("F:\\Downloads\\06. Effect.mp3");
    else if (strcmp(effectName, "level.wav") == 0)
        playMP3("F:\\Downloads\\08. Fanfare.mp3");
    else if (strcmp(effectName, "win.wav") == 0)
        playMP3("F:\\Downloads\\08. Fanfare.mp3");
}

void playMusic()
{
    playMP3("C:\\Users\\arina\\Downloads\\01. Ao-Laser.mp3", true);
}

// =====================================
// INIT BRICKS
// =====================================

void initBricks()
{
    float startX = 60;
    float startY = 620;

    float brickWidth = 65;
    float brickHeight = 25;

    float gap = 10;

    int rows = 2 + level;

    if(rows > 8)
        rows = 8;

    for(int i=0; i<8; i++)
    {
        for(int j=0; j<12; j++)
        {
            if(i < rows)
            {
                bricks[i][j].x =
                    startX +
                    j * (brickWidth + gap);

                bricks[i][j].y =
                    startY -
                    i * (brickHeight + gap);

                bricks[i][j].health =
                    rand()%3 + 1;
            }
            else
            {
                bricks[i][j].health = 0;
            }
        }
    }
}

// =====================================
// RESET BALL
// =====================================

void resetBall()
{
    ballX = 500;
    ballY = 350;

    ballSpeedX = 4 + level;
    ballSpeedY = 4 + level;

    paddleX = 420;

    fireballMode = false;
    throughBrick = false;
    shootingMode = false;
}

// =====================================
// DRAW PADDLE
// =====================================

void drawPaddle()
{
    glColor3f(0,1,0);

    glBegin(GL_QUADS);

    glVertex2f(paddleX, paddleY);
    glVertex2f(paddleX + paddleWidth,
               paddleY);

    glVertex2f(paddleX + paddleWidth,
               paddleY + paddleHeight);

    glVertex2f(paddleX,
               paddleY + paddleHeight);

    glEnd();
}

// =====================================
// DRAW BALL
// =====================================

void drawBall()
{
    if(fireballMode)
        glColor3f(1,0.3,0);

    else
        glColor3f(1,1,1);

    glBegin(GL_POLYGON);

    for(int i=0; i<100; i++)
    {
        float angle =
            2 * 3.1416 * i / 100;

        float x =
            ballRadius * cos(angle);

        float y =
            ballRadius * sin(angle);

        glVertex2f(ballX + x,
                   ballY + y);
    }

    glEnd();
}

// =====================================
// DRAW BRICKS
// =====================================

void drawBricks()
{
    float brickWidth = 65;
    float brickHeight = 25;

    for(int i=0; i<8; i++)
    {
        for(int j=0; j<12; j++)
        {
            if(bricks[i][j].health > 0)
            {
                if(bricks[i][j].health == 1)
                    glColor3f(0,1,0);

                if(bricks[i][j].health == 2)
                    glColor3f(1,1,0);

                if(bricks[i][j].health == 3)
                    glColor3f(1,0,0);

                glBegin(GL_QUADS);

                glVertex2f(bricks[i][j].x,
                           bricks[i][j].y);

                glVertex2f(bricks[i][j].x + brickWidth,
                           bricks[i][j].y);

                glVertex2f(bricks[i][j].x + brickWidth,
                           bricks[i][j].y + brickHeight);

                glVertex2f(bricks[i][j].x,
                           bricks[i][j].y + brickHeight);

                glEnd();
            }
        }
    }
}

// =====================================
// DRAW BULLETS
// =====================================

void drawBullets()
{
    glColor3f(1,1,1);

    for(int i=0; i<20; i++)
    {
        if(bullets[i].active)
        {
            glBegin(GL_QUADS);

            glVertex2f(bullets[i].x,
                       bullets[i].y);

            glVertex2f(bullets[i].x + 5,
                       bullets[i].y);

            glVertex2f(bullets[i].x + 5,
                       bullets[i].y + 15);

            glVertex2f(bullets[i].x,
                       bullets[i].y + 15);

            glEnd();
        }
    }
}

// =====================================
// DRAW PERK
// =====================================

void drawPerk()
{
    if(perk.active)
    {
        if(perk.type == 0)
            glColor3f(1,0,1);

        if(perk.type == 1)
            glColor3f(0,1,1);

        if(perk.type == 2)
            glColor3f(1,0.5,0);

        if(perk.type == 3)
            glColor3f(1,0.3,0);

        if(perk.type == 4)
            glColor3f(1,1,1);

        if(perk.type == 5)
            glColor3f(1,0,0);

        if(perk.type == 6)
            glColor3f(0,0,0);

        if(perk.type == 7)
            glColor3f(0,0,1);

        glBegin(GL_QUADS);

        glVertex2f(perk.x, perk.y);
        glVertex2f(perk.x + 20, perk.y);

        glVertex2f(perk.x + 20,
                   perk.y + 20);

        glVertex2f(perk.x,
                   perk.y + 20);

        glEnd();
    }
}

// =====================================
// UPDATE
// =====================================

void update(int value)
{
    if(gameState == PLAYING)
    {
        ballX += ballSpeedX;
        ballY += ballSpeedY;

        // WALL
        if(ballX + ballRadius > WIDTH ||
           ballX - ballRadius < 0)
        {
            ballSpeedX *= -1;

            playSound("wall.wav");
        }

        if(ballY + ballRadius > HEIGHT)
        {
            ballSpeedY *= -1;
        }

        // MISS
        if(ballY < 0)
        {
            lives--;

            playSound("dead.wav");

            resetBall();

            if(lives <= 0)
            {
                if(score > highScore)
                    highScore = score;

                gameState = GAMEOVER;

                playSound("gameover.wav");
            }
        }

        // PADDLE
        if(ballY - ballRadius <=
           paddleY + paddleHeight &&
           ballX >= paddleX &&
           ballX <= paddleX + paddleWidth)
        {
            float center =
                paddleX + paddleWidth / 2;

            float distance =
                ballX - center;

            ballSpeedX =
                distance * 0.1;

            ballSpeedY =
                fabs(ballSpeedY);

            playSound("hit.wav");
        }

        // BRICKS
        float brickWidth = 65;
        float brickHeight = 25;

        for(int i=0; i<8; i++)
        {
            for(int j=0; j<12; j++)
            {
                if(bricks[i][j].health > 0)
                {
                    float bx = bricks[i][j].x;
                    float by = bricks[i][j].y;

                    // BALL COLLISION
                    if(ballX + ballRadius >= bx &&
                       ballX - ballRadius <= bx + brickWidth &&
                       ballY + ballRadius >= by &&
                       ballY - ballRadius <= by + brickHeight)
                    {
                        bricks[i][j].health--;

                        playSound("brick.wav");

                        if(!fireballMode &&
                           !throughBrick)
                        {
                            ballSpeedY *= -1;
                        }

                        if(bricks[i][j].health <= 0)
                        {
                            score += 10;

                            perk.x = bx;
                            perk.y = by;

                            perk.type =
                                rand()%8;

                            perk.active = true;
                        }

                        if(!throughBrick)
                            break;
                    }

                    // BULLET COLLISION
                    for(int b=0; b<20; b++)
                    {
                        if(bullets[b].active)
                        {
                            if(bullets[b].x >= bx &&
                               bullets[b].x <= bx + brickWidth &&
                               bullets[b].y >= by &&
                               bullets[b].y <= by + brickHeight)
                            {
                                bullets[b].active = false;

                                bricks[i][j].health--;

                                playSound("shoot.wav");

                                if(bricks[i][j].health <= 0)
                                {
                                    score += 10;
                                }
                            }
                        }
                    }
                }
            }
        }

        // BULLETS MOVE
        for(int i=0; i<20; i++)
        {
            if(bullets[i].active)
            {
                bullets[i].y += 10;

                if(bullets[i].y > HEIGHT)
                    bullets[i].active = false;
            }
        }

        // PERKS
        if(perk.active)
        {
            perk.y -= 3;

            if(perk.y <= paddleY + paddleHeight &&
               perk.x >= paddleX &&
               perk.x <= paddleX + paddleWidth)
            {
                // EXTRA LIFE
                if(perk.type == 0)
                    lives++;

                // FAST BALL
                if(perk.type == 1)
                {
                    ballSpeedX *= 1.2;
                    ballSpeedY *= 1.2;
                }

                // WIDE PADDLE
                if(perk.type == 2)
                    paddleWidth += 40;

                // FIREBALL
                if(perk.type == 3)
                    fireballMode = true;

                // THROUGH BRICK
                if(perk.type == 4)
                    throughBrick = true;

                // SHRINK
                if(perk.type == 5)
                {
                    paddleWidth -= 40;

                    if(paddleWidth < 60)
                        paddleWidth = 60;
                }

                // INSTANT DEATH
                if(perk.type == 6)
                {
                    lives = 0;
                    gameState = GAMEOVER;
                }

                // SHOOTING MODE
                if(perk.type == 7)
                    shootingMode = true;

                playSound("perk.wav");

                perk.active = false;
            }

            if(perk.y < 0)
                perk.active = false;
        }

        // WIN CHECK
        bool allBroken = true;

        for(int i=0; i<8; i++)
        {
            for(int j=0; j<12; j++)
            {
                if(bricks[i][j].health > 0)
                    allBroken = false;
            }
        }

        if(allBroken)
        {
            level++;

            playSound("level.wav");

            if(level > 10)
            {
                gameState = WIN;

                playSound("win.wav");
            }
            else
            {
                initBricks();
                resetBall();
            }
        }
    }

    glutPostRedisplay();

    glutTimerFunc(16, update, 0);
}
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
