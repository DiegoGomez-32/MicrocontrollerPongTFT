#include <Arduino.h>
#include "controls.h"
#include "TFTDisplay.h"
#include "Game.h"


// Objetos globales
Controls controls(32, 33); 
TFTDisplay display;
Game game(display, controls);

// Wrappers estáticos para las tasks
void taskControls(void *pvParameters) {
    for (;;) {
        controls.readControl();   // actualiza leftUp / leftDown
        vTaskDelay(20 / portTICK_PERIOD_MS); // cada 20 ms
    }
}

void taskLogic(void *pvParameters) {
    for (;;) {
        game.update();            // lógica del juego (paletas, pelota, colisiones)
        vTaskDelay(30 / portTICK_PERIOD_MS); // cada 30 ms
    }
}

void taskDraw(void *pvParameters) {
    for (;;) {
        game.draw();              // dibuja en la TFT
        vTaskDelay(30 / portTICK_PERIOD_MS); // cada 30 ms
    }
}

// ---------- setup ----------
void setup() {
  Serial.begin(115200);
  controls.initControls();
  display.initTFTDisplay();
  game.initGame();

  // Crear las tasks en núcleos del ESP32
  xTaskCreatePinnedToCore(taskControls, "ControlsTask", 4096, NULL, 1, NULL, 1);
  xTaskCreatePinnedToCore(taskLogic,    "LogicTask",    4096, NULL, 1, NULL, 1);
  xTaskCreatePinnedToCore(taskDraw,     "DrawTask",     4096, NULL, 1, NULL, 1);
}

// ---------- loop ----------
void loop() {
  //Todo corre en task
}