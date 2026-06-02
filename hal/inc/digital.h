
#ifndef DIGITAL_H_
#define DIGITAL_H_

/**
 * @file digital.h
 * @brief Declaraciones de la biblioteca para gestión de entradas y salidas digitales.
 *
 * Copyright (c) 2026 Alejandro Romero
 */

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* === Public macros definitions ========================================== */

#define ACTIVATE_EVENT      1
#define DEACTIVATE_EVENT   -1

/* === Public data type declarations ====================================== */

typedef struct digital_output_s * digital_output_t;
typedef struct digital_input_s * digital_input_t;

/* === Public function declarations ======================================= */

/**
 * @brief Crea una salida digital.
 *
 * @param gpio Puerto GPIO.
 * @param bit Bit del puerto GPIO.
 * @param inverted Indica si la salida es activa baja.
 *
 * @return Salida digital creada.
 */
digital_output_t DigitalOutputCreate(uint8_t gpio, uint8_t bit, bool inverted);

/**
 * @brief Activa una salida digital.
 *
 * @param output Salida digital.
 */
void DigitalOutputActivate(digital_output_t output);

/**
 * @brief Desactiva una salida digital.
 *
 * @param output Salida digital.
 */
void DigitalOutputDeactivate(digital_output_t output);

/**
 * @brief Conmuta el estado de una salida digital.
 *
 * @param output Salida digital.
 */
void DigitalOutputToggle(digital_output_t output);

/**
 * @brief Obtiene el estado de una salida digital.
 *
 * @param output Salida digital.
 *
 * @return true si está activa.
 * @return false si está inactiva.
 */
bool DigitalOutputGetState(digital_output_t output);

/**
 * @brief Crea una entrada digital.
 *
 * @param gpio Puerto GPIO.
 * @param bit Bit del puerto GPIO.
 * @param inverted Indica si la entrada es activa baja.
 *
 * @return Entrada digital creada.
 */
digital_input_t DigitalInputCreate(uint32_t gpio, uint8_t bit, bool inverted);

/**
 * @brief Obtiene el estado actual de una entrada digital.
 *
 * @param input Entrada digital.
 *
 * @return true si la entrada está activa.
 * @return false si la entrada está inactiva.
 */
bool DigitalInputGetState(digital_input_t input);

/**
 * @brief Detecta cambios de estado en una entrada digital.
 *
 * @param input Entrada digital.
 *
 * @return ACTIVATE_EVENT si se activó.
 * @return DEACTIVATE_EVENT si se desactivó.
 * @return 0 si no hubo cambios.
 */
int DigitalInputHasChanged(digital_input_t input);

/**
 * @brief Detecta la activación de una entrada digital.
 *
 * @param input Entrada digital.
 *
 * @return true si se activó.
 */
bool DigitalInputHasActivated(digital_input_t input);

/**
 * @brief Detecta la desactivación de una entrada digital.
 *
 * @param input Entrada digital.
 *
 * @return true si se desactivó.
 */
bool DigitalInputHasDeactivated(digital_input_t input);

#ifdef __cplusplus
}
#endif

#endif /* DIGITAL_H_ */