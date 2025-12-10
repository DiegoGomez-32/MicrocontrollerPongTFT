#ifndef CONTROLS_H
#define CONTROLS_H

class Controls {
private:
    // Pines de botones
    int pinUp;      // Boton Subir
    int pinDown;    // Botón bajar

    // Para evitar que un control quede "pegado" si se pierde conexión,
    // usaremos timestamps para último comando recibido por cada lado.
    unsigned long lastCmdLeft = 0;
    unsigned long lastCmdRight = 0;
    const unsigned long CMD_TIMEOUT_MS = 500; // si no llega comando en este tiempo, detener paddle
    
public:
    // Flags de movimiento para las paletas
    volatile bool leftUp = false, leftDown = false;
    volatile bool rightUp = false, rightDown = false;

    Controls(int pinUp, int pinDown); // constructor con pines
    void initControls();
    void readControl();
};

#endif