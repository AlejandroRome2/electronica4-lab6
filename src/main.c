/**
 * @file  main.c
 * @brief Programa principal de control del display, teclado y salidas digitales.
 *
 * Implementa la interacción entre teclado, display
 * multiplexado y salidas digitales de la EDU-CIAA-NXP.
 *
 * Copyright (c) 2026 Alejandro Romero
 */
/* === Headers files inclusions =============================================================== */

#ifndef EDU_CIAA_NXP
#error "This program can only be compiled for the EDU-CIAA-NXP board"
#endif

#include "placa.h"

/* === Macros definitions ====================================================================== */

/* === Private data type declarations ========================================================== */

/* === Private variable declarations =========================================================== */

/* === Private function declarations =========================================================== */

/* === Public variable definitions ============================================================= */

/* === Private variable definitions ============================================================ */

/* === Private function implementation ========================================================= */

/* === Public function implementation ========================================================== */

/**
 * @brief Función principal de la aplicación.
 *
 * Gestiona las entradas digitales del usuario,
 * actualiza el contenido del display y controla
 * el parpadeo de los puntos decimales.
 */

int main(void) {

    uint8_t entrada[4] = {4, 2, 3, 1};
    bool parpadeo_puntos = false;
    bool puntos_encendidos = false;
    uint16_t contador_puntos = 0;

    board_t placa = BoardCreate();

    DisplayWriteBCD(placa->display, entrada, sizeof(entrada));

    while (true) {

        if (DigitalInputHasActivated(placa->accept)) {

        parpadeo_puntos = !parpadeo_puntos;

            if (!parpadeo_puntos) {

        if (puntos_encendidos) {
            DisplayToggleDots(placa->display, 0, 3);
        }   

            puntos_encendidos = false;
            contador_puntos = 0;
}
        }

        if (DigitalInputHasActivated(placa->cancel)) {

        DigitalOutputToggle(placa->led_verde);

        }

        if (DigitalInputHasActivated(placa->f1)) {

            entrada[3] = (entrada[3] + 1) % 10;

            DisplayWriteBCD(placa->display, entrada, sizeof(entrada));
        }

        if (DigitalInputHasActivated(placa->f2)) {

            entrada[2] = (entrada[2] + 1) % 10;

            DisplayWriteBCD(placa->display, entrada, sizeof(entrada));
        }

        if (DigitalInputHasActivated(placa->f3)) {

            entrada[1] = (entrada[1] + 1) % 10;

            DisplayWriteBCD(placa->display, entrada,sizeof(entrada));
        }

        if (DigitalInputHasActivated(placa->f4)) {

            entrada[0] = (entrada[0] + 1) % 10;

            DisplayWriteBCD(placa->display, entrada, sizeof(entrada));
        }

        contador_puntos++;

        if (parpadeo_puntos && contador_puntos >= 20) {

            contador_puntos = 0;

            DisplayToggleDots(placa->display, 0,3);

            puntos_encendidos = !puntos_encendidos;
        }

        for (int index = 0; index < 50; index++) {

            for (int delay = 0; delay < 10000; delay++) {
                __asm("NOP");
            }

            DisplayRefresh(placa->display);
        }
    }

    return 0;
}

/* === End of documentation ==================================================================== */

/** @} End of module definition for doxygen */
