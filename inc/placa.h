/*****************************************************************************
 Copyright (c) 2015, Esteban Daniel Volentini <evolentini@herrera.unt.edu.ar>
 Copyright (c) 2015, Laboratorio de Microprocesadores, Universidad Nacional de Tucumán
*****************************************************************************/

#ifndef PLACA_H_
#define PLACA_H_

/** @file placa.h
 ** @brief Abstracción de la placa EDU-CIAA-NXP
 **/

/* === Headers files inclusions ============================================ */

#include "digital.h"

/* === Header for C++ compatibility ======================================== */

#ifdef __cplusplus
extern "C" {
#endif

/* === Public macros definitions =========================================== */

/* === Public data type declarations ====================================== */

typedef struct board_s {

    digital_output_t led_rojo;
    digital_output_t led_verde;
    digital_output_t led_amarillo;

    digital_output_t led_rgb_canal_r;
    digital_output_t led_rgb_canal_g;
    digital_output_t led_rgb_canal_b;

    digital_input_t tecla_prender;
    digital_input_t tecla_apagar;
    digital_input_t tecla_cambiar;
    digital_input_t tecla_probar;

} const * const board_t;

/* === Public variable declarations ======================================= */

/* === Public function declarations ======================================= */

board_t BoardCreate(void);

/* === End of conditional blocks ========================================== */

#ifdef __cplusplus
}
#endif

#endif /* PLACA_H_ */