#include <Arduino.h>
#include "Game.h"
#include "TFTDisplay.h"

Game::Game(TFTDisplay &display, Controls &controls): display(display), controls(controls) {
    initGame();
}

void Game::initGame() {
    pinMode(BUZZER_PIN, OUTPUT);
    digitalWrite(BUZZER_PIN, LOW); // Apagado al inicio

    leftPaddle.x = 4;
    leftPaddle.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    rightPaddle.x = WIDTH - PADDLE_WIDTH - 4;
    rightPaddle.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;

    ball.x = WIDTH / 2 - BALL_SIZE / 2;
    ball.y = HEIGHT / 2 - BALL_SIZE / 2;
    ball.dx = (rand() % 2 == 0 ? BALL_SPEED : -BALL_SPEED);
    ball.dy = (rand() % 2 == 0 ? BALL_SPEED : -BALL_SPEED);
}

void Game::update() {
    if (!gameOver){ //termina el juego
        updateRightPaddleAuto(); 
        updatePaddles();    //leer y actualizar paddle izquierdo
        updateBall(); 
    }
}

void Game::draw() {
    display.clear();

    // Dibujar paletas
    display.drawPaddles(leftPaddle.x, leftPaddle.y, rightPaddle.x, rightPaddle.y);

    // Dibujar pelota redonda
    display.drawBall(ball.x + BALL_SIZE/2, ball.y + BALL_SIZE/2);

    // Dibujar puntuación
    display.drawScore(puntuacionLeft, puntuacionRight);
}


void Game::playTone(int frequency, int duration) {
    // Usamos la función tone() de Arduino
    ledcAttachPin(BUZZER_PIN, 0);       // Canal 0
    ledcWriteTone(0, frequency);        // Frecuencia en Hz
    delay(duration);                    // Duración en ms
    ledcWriteTone(0, 0);                // Apagar tono
}


void Game::updatePaddles() {
    controls.readControl();

    // Usamos las banderas de controls para validar el momvimiento
    if (controls.leftUp && leftPaddle.y > 0) leftPaddle.y -= PADDLE_SPEED;
    if (controls.leftDown && (leftPaddle.y + PADDLE_HEIGHT) < HEIGHT) leftPaddle.y += PADDLE_SPEED;
    if (controls.rightUp && rightPaddle.y > 0) rightPaddle.y -= PADDLE_SPEED;
    if (controls.rightDown && (rightPaddle.y + PADDLE_HEIGHT) < HEIGHT) rightPaddle.y += PADDLE_SPEED;

    // Asegurar límites
    if (leftPaddle.y < 0) leftPaddle.y = 0;
    if (leftPaddle.y + PADDLE_HEIGHT > HEIGHT) leftPaddle.y = HEIGHT - PADDLE_HEIGHT;
    if (rightPaddle.y < 0) rightPaddle.y = 0;
    if (rightPaddle.y + PADDLE_HEIGHT > HEIGHT) rightPaddle.y = HEIGHT - PADDLE_HEIGHT;
}

void Game::updateRightPaddleAuto() {
    int paddleCenter = rightPaddle.y + PADDLE_HEIGHT / 2;
    int ballCenter = ball.y + BALL_SIZE / 2;

    if (ballCenter < paddleCenter - 4 && rightPaddle.y > 0) {
        rightPaddle.y -= PADDLE_SPEED;
    } else if (ballCenter > paddleCenter + 4 && rightPaddle.y + PADDLE_HEIGHT < HEIGHT) {
        rightPaddle.y += PADDLE_SPEED;
    }

    if (rightPaddle.y < 0) rightPaddle.y = 0;
    if (rightPaddle.y + PADDLE_HEIGHT > HEIGHT) rightPaddle.y = HEIGHT - PADDLE_HEIGHT;
}

void Game::updateBall() {
    ball.x += ball.dx;
    ball.y += ball.dy;

    if (ball.y <= 0) {
        ball.y = 0;
        ball.dy = -ball.dy;
    } else if (ball.y + BALL_SIZE >= HEIGHT) {
        ball.y = HEIGHT - BALL_SIZE;
        ball.dy = -ball.dy;
    }

    if (checkCollision(leftPaddle)) {
        ball.x = leftPaddle.x + PADDLE_WIDTH;
        ball.dx = abs(ball.dx);
        int hitPos = (ball.y + BALL_SIZE / 2) - (leftPaddle.y + PADDLE_HEIGHT / 2);
        ball.dy = constrain(hitPos / 6, -BALL_SPEED * 2, BALL_SPEED * 2);
        playTone(1000, 100); // Sonido de rebote

    } else if (checkCollision(rightPaddle)) {
        ball.x = rightPaddle.x - BALL_SIZE;
        ball.dx = -abs(ball.dx);
        int hitPos = (ball.y + BALL_SIZE / 2) - (rightPaddle.y + PADDLE_HEIGHT / 2);
        ball.dy = constrain(hitPos / 6, -BALL_SPEED * 2, BALL_SPEED * 2);
        playTone(1200, 100); // Sonido diferente para la derecha
    }

    // Reinicio pelota y puntuacion
    if (ball.x <= 0) {
        puntuacionRight++;
        playTone(400, 300);
        if (puntuacionRight >= LIMITE_PUNTOS) {
            gameOver = true;
            return;               // Detener actualización del juego
        }
        ball.x = WIDTH / 2 - BALL_SIZE / 2;
        ball.y = HEIGHT / 2 - BALL_SIZE / 2;
        ball.dx = (ball.dx > 0) ? -BALL_SPEED : BALL_SPEED;
        ball.dy = (rand() % 2 == 0 ? BALL_SPEED : -BALL_SPEED);
    } else if (ball.x + BALL_SIZE >= WIDTH) {
        puntuacionLeft++;   
        playTone(400, 300);
        if (puntuacionLeft >= LIMITE_PUNTOS) {
            gameOver = true;
            return;               // Detener actualización del juego
        }

        ball.x = WIDTH / 2 - BALL_SIZE / 2;
        ball.y = HEIGHT / 2 - BALL_SIZE / 2;
        ball.dx = (ball.dx > 0) ? -BALL_SPEED : BALL_SPEED;
        ball.dy = (rand() % 2 == 0 ? BALL_SPEED : -BALL_SPEED);
    }
}

bool Game::checkCollision(const Paddle& p) {
    return (ball.x < p.x + PADDLE_WIDTH) &&
           (ball.x + BALL_SIZE > p.x) &&
           (ball.y < p.y + PADDLE_HEIGHT) &&
           (ball.y + BALL_SIZE > p.y);
}