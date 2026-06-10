/*********************************************************************************************************************
Copyright (c) 2026, Alejandro Romero 

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated
documentation files (the "Software"), to deal in the Software without restriction, including without limitation the
rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit
persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the
Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE
WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

SPDX-License-Identifier: MIT
*********************************************************************************************************************/
#ifndef PLACA_H_
#define PLACA_H_

/** 
 *  @file  placa.h
 *  @brief Abstracción de la placa utilizada por la aplicación.
 */

/* === Headers files inclusions ============================================ */

#include "digital.h"
#include "screen.h"

/* === Header for C++ compatibility ======================================== */

#ifdef __cplusplus
extern "C" {
#endif

/* === Public macros definitions =========================================== */

/* === Public data type declarations ====================================== */

/**
 * @brief Estructura que contiene todos los recursos de la placa.
 */

typedef struct board_s {

    /** @brief LED verde (LED3). */
    digital_output_t led_verde;

    /** @brief Tecla F1 */
    digital_input_t f1;

    /** @brief Tecla F2 */
    digital_input_t f2;

    /** @brief Tecla F3 */
    digital_input_t f3;

    /** @brief Tecla F4 */
    digital_input_t f4;

    /** @brief Tecla Accept */
    digital_input_t accept;

    /** @brief Tecla Cancel */
    digital_input_t cancel;

    /** @brief Salida del buzzer */
    digital_output_t buzzer;

    /** @brief Display de 4 dígitos */
    display_t display;

} const * const board_t;
/* === Public variable declarations ======================================= */

/* === Public function declarations ======================================= */

/**
 * @brief Crea e inicializa la estructura de la placa.
 *
 * @return Referencia a la estructura board_t.
 */
board_t BoardCreate(void);


/* === End of conditional blocks ========================================== */

#ifdef __cplusplus
}
#endif

#endif /* PLACA_H_ */