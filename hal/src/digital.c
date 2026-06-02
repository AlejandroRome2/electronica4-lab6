/**
 * @file digital.c
 * @brief Implementación de la biblioteca para gestión de entradas y salidas digitales.
 *
 * Copyright (c) 2026 Alejandro Romero
 */

/* === Headers files inclusions ================================================================ */

#include "digital.h"
#include "chip.h"
#include <stdlib.h>
#include <stdbool.h>

/* === Macros definitions ====================================================================== */

/* === Private data type declarations ========================================================== */

struct digital_output_s {

    uint8_t gpio;
    uint8_t bit;
    bool inverted;
};

struct digital_input_s { 

    uint8_t gpio; 
    uint8_t bit;
    bool inverted;
    bool last_state;
};


/* === Private function declarations =========================================================== */

/* === Private variable definitions ============================================================ */

/* === Public variable definition  ============================================================= */

/* === Private function definitions ============================================================ */

/* === Public function implementation ========================================================== */

/**
 * @brief Crea una salida digital.
 *
 * @param gpio Puerto GPIO.
 * @param bit Bit GPIO.
 * @param inverted Indica si la salida es activa baja.
 *
 * @return Salida digital creada.
 */

digital_output_t DigitalOutputCreate(uint8_t gpio, uint8_t bit, bool inverted){ 

    digital_output_t self;
    self = malloc(sizeof(struct digital_output_s ));
    if(self){
        Chip_GPIO_SetPinDIR(LPC_GPIO_PORT, gpio, bit, true);
        self->gpio = gpio;
        self->bit = bit;
        self->inverted = inverted;
        DigitalOutputDeactivate(self);
        
    }
    return self;
}

/**
 * @brief Activa una salida digital.
 *
 * @param self Salida digital.
 */

void DigitalOutputActivate(digital_output_t self){
    Chip_GPIO_SetPinState(LPC_GPIO_PORT, self->gpio, self->bit, !self->inverted);
}

/**
 * @brief Desactiva una salida digital.
 *
 * @param self Salida digital.
 */

void DigitalOutputDeactivate(digital_output_t self){
    Chip_GPIO_SetPinState(LPC_GPIO_PORT, self->gpio, self->bit, self->inverted);
}

/**
 * @brief Conmuta el estado de una salida digital.
 *
 * @param self Salida digital.
 */

void DigitalOutputToggle(digital_output_t self){ 
    Chip_GPIO_SetPinToggle(LPC_GPIO_PORT, self->gpio, self->bit);
}

/**
 * @brief Obtiene el estado de una salida digital.
 *
 * @param self Salida digital.
 *
 * @return true si está activa.
 * @return false si está inactiva.
 */

bool DigitalOutputGetState(digital_output_t self){
    return (Chip_GPIO_ReadPortBit(LPC_GPIO_PORT,self->gpio,self->bit) == 0) == self->inverted;
}

/**
 * @brief Crea una entrada digital.
 *
 * @param gpio Puerto GPIO.
 * @param bit Bit GPIO.
 * @param inverted Indica si la entrada es activa baja.
 *
 * @return Entrada digital creada.
 */


digital_input_t DigitalInputCreate(uint32_t gpio, uint8_t bit, bool inverted){ 

    digital_input_t self;
    self = malloc(sizeof(struct digital_input_s));
    if (self){ 
        Chip_GPIO_SetPinDIR(LPC_GPIO_PORT, gpio, bit, false);
        self->gpio = gpio;
        self->bit = bit;
        self->inverted = inverted;
        self->last_state = DigitalInputGetState(self);
    }
    return self;
}

/**
 * @brief Obtiene el estado actual de una entrada digital.
 *
 * @param self Entrada digital.
 *
 * @return true si la entrada está activa.
 * @return false si la entrada está inactiva.
 */
bool DigitalInputGetState(digital_input_t self){

    bool state;

    state = Chip_GPIO_ReadPortBit(LPC_GPIO_PORT, self->gpio, self->bit);

    if (self->inverted){
        state = !state;
    }

    return state;
}

/**
 * @brief Detecta cambios de estado en una entrada digital.
 *
 * @param self Entrada digital.
 *
 * @return ACTIVATE_EVENT si se activó.
 * @return DEACTIVATE_EVENT si se desactivó.
 * @return 0 si no hubo cambios.
 */

int DigitalInputHasChanged(digital_input_t self){
    int resultado = 0;
    bool actual = DigitalInputGetState(self);
    if (actual && !self->last_state){
        resultado = ACTIVATE_EVENT;
    } else if (!actual && self->last_state){
        resultado = DEACTIVATE_EVENT;
    }  
    self->last_state = actual;
    return resultado;

}

/**
 * @brief Detecta la activación de una entrada digital.
 *
 * @param self Entrada digital.
 *
 * @return true si se activó.
 */

bool DigitalInputHasActivated(digital_input_t self){ 
    return DigitalInputHasChanged(self) == ACTIVATE_EVENT;         
}

/**
 * @brief Detecta la desactivación de una entrada digital.
 *
 * @param self Entrada digital.
 *
 * @return true si se desactivó.
 */
 
bool DigitalInputHasDeactivated(digital_input_t self){ 
    return DigitalInputHasChanged(self) == DEACTIVATE_EVENT;
}

/* === End of documentation ==================================================================== */