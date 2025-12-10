#include "TFTDisplay.h"
#include <Arduino.h>

TFTDisplay::TFTDisplay() : tft(TFT_eSPI()) {}

void TFTDisplay::initTFTDisplay() {
    tft.init();
    tft.setRotation(3);
    clear();
}

void TFTDisplay::clear() {
    tft.fillScreen(TFT_BLACK);
}

void TFTDisplay::drawPaddles(int LeftX, int LeftY, int RightX, int RightY){
    // Dibujar las paletas
    tft.fillRect(LeftX, LeftY, PADDLE_WIDTH, PADDLE_HEIGHT, TFT_BLUE);
    tft.fillRect(RightX, RightY, PADDLE_WIDTH, PADDLE_HEIGHT, TFT_RED);
}

void TFTDisplay::drawBall(int x, int y){
    // Dibujar pelota redonda
    tft.fillCircle(x, y, BALL_SIZE/2, TFT_WHITE);
}

void TFTDisplay::drawScore(int leftScore, int rightScore) {
    String texto = String(leftScore) + " - " + String(rightScore);
    tft.setTextDatum(TC_DATUM); // centrado arriba
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.drawString(texto, tft.width()/2, 10, 4);

    /* Mostrar puntuación
    String texto = String(puntuacionLeft) + " - " + String(puntuacionRight);
    int textWidth = tft.textWidth(texto, 2); // usa la misma fuente que drawString

    tft.setTextColor(TFT_WHITE, TFT_BLACK);  // color texto y fondo
    tft.drawString(texto, posX, posY, 2);    // dibujar texto con fuente 2
    */
}
