#ifndef TFTDISPLAY_H
#define TFTDISPLAY_H

#include <TFT_eSPI.h>

class TFTDisplay{
private:
    TFT_eSPI tft;
    const int WIDTH = 480;       // jugar con valores pequeños para pantallas pequeñas (ajustable)
    const int HEIGHT = 320;
    const int PADDLE_WIDTH = 14;
    const int PADDLE_HEIGHT = 50;
    const int BALL_SIZE = 15;
    const int PADDLE_SPEED = 15;
    const int BALL_SPEED = 15;
    
public:
    TFTDisplay();
    void initTFTDisplay();
    void clear();
    void drawPaddles(int LeftX, int LeftY, int RightX, int RightY);
    void drawBall(int x, int y);
    void drawScore(int leftScore, int rightScore);
};

#endif