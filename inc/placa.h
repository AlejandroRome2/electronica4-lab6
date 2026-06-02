/**
 * @file placa.h
 * @brief Abstracción de la placa EDU-CIAA-NXP.
 *
 * Copyright (c) 2026 Alejandro Romero
 */

#ifndef PLACA_H_
#define PLACA_H_

/* === Headers files inclusions ============================================ */

#include "digital.h"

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

    /** @brief LED rojo (LED1). */
    digital_output_t led_rojo;

    /** @brief LED verde (LED3). */
    digital_output_t led_verde;

    /** @brief LED amarillo (LED2). */
    digital_output_t led_amarillo;

    /** @brief Canal rojo del LED RGB. */
    digital_output_t led_rgb_canal_r;

    /** @brief Canal verde del LED RGB. */
    digital_output_t led_rgb_canal_g;

    /** @brief Canal azul del LED RGB. */
    digital_output_t led_rgb_canal_b;

    /** @brief Tecla TEC1. */
    digital_input_t tecla_prender;

    /** @brief Tecla TEC2. */
    digital_input_t tecla_apagar;

    /** @brief Tecla TEC3. */
    digital_input_t tecla_cambiar;

    /** @brief Tecla TEC4. */
    digital_input_t tecla_probar;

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