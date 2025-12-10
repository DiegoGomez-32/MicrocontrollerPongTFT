#ifndef GAME_H
#define GAME_H

#include "TFTDisplay.h"
#include "Controls.h"

// Declaración adelantada
class TFTDisplay;

class Game {
private:
    const int WIDTH = 480;       // jugar con valores pequeños para pantallas pequeñas (ajustable)
    const int HEIGHT = 320;
    const int PADDLE_WIDTH = 14;
    const int PADDLE_HEIGHT = 50;
    const int BALL_SIZE = 15;
    const int PADDLE_SPEED = 15;
    const int BALL_SPEED = 15;
    const int BUZZER_PIN = 26;

    // Sistema de puntuacion
    int puntuacionLeft;
    int puntuacionRight;
    const int LIMITE_PUNTOS = 5;
    bool gameOver = false;

    struct Paddle {
    int x, y;
    };

    struct Ball {
    int x, y;
    int dx, dy;
    };

    // Estado global del juego
    Paddle leftPaddle;
    Paddle rightPaddle;
    Ball ball;

    // Apuntadores a display y controles
    TFTDisplay &display;
    Controls &controls;

public:
    Game(TFTDisplay &display, Controls &controls);
    void initGame();
    void draw();
    void readControls();
    void playTone(int frequency, int duration);
    void updatePaddles();
    void updateRightPaddleAuto();
    void updateBall();
    bool checkCollision(const Paddle &p);
    void update(); 
};

#endif