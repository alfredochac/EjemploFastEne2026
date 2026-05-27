/******************************************************************
* @subject: Software Embebido
* @project: WorkshopEne2026
* @file: main.c
* @autor: Alfredo Chacon
* @date: 25-abril-2026
* @overview:      CODIGO DE EJEMPLO PARA DISENAR DRIVER DEL GPIO
* @note:  the I/O GPIO pads are 0-19,21-23,25-27,32-39,
* while the output GPIOs are 0-19,21-23,25-27,32-33.
* GPIO pads 34-39 are input only.
*
*
*   ESTE ES UNA PRUEBA DE GIT
* test: 1a PRUEBA DE REPO REMOTO
* 
*
*	ESTA ES UNA PRUEBA PARA LA CLASE
*   DE SOFTWARE EMBEBBIDO ENE2026
*
*********************************************************************/
#include "sdkconfig.h"
#include <stdio.h>
// FUNCION RTOS PARA RETRAZO, NO ES NECESARIO TENER UNA TAREA DE RTOS
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#define HWREG32(x)        (*((volatile uint32_t *)(x)))
/*\\\\\\\\\\\\\\\\\MACROFUNCIONES PARA ACCESO A REGISTROS\\\\\\\\\\*/

#define GPIO_ENABLE 	(HWREG32(0x3FF44020))
#define GPIO_OUT  		(HWREG32(0x3FF44004))
#define GPIO_OUT_W1TS 	(HWREG32(0x3FF44008)) // Registro para encender (SET) GPIO 0-31 output 
#define GPIO_OUT_W1TC 	(HWREG32(0x3FF4400C)) // Registro para apagar (CLEAR) GPIO 0-31
#define GPIO_IN 		(HWREG32(0x3FF4403C)) // Registro para leer entradas en gpios 0-31
#define GPIO_IN1 		(HWREG32(0x3FF44040)) // Registro para leer entradas en gpios 32-39

#define GPIO_PIN18_REG 	(HWREG32(0x3FF440D0))
#define GPIO_PIN19_REG 	(HWREG32(0x3FF440D4))
#define GPIO_OUT  		(HWREG32(0x3FF44004))
#define GPIO_STATUS 	(HWREG32(0x3FF44044)) // Registro de estado de interrupcion GPIO 0-31, 
                                          // Los bits de habilitación en GPIO_STATUS_INTERRUPT, correspondientes a los bits 0-4 en GPIO_PINn_REG, deben establecerse en 1. (R/W)
#define GPIO_STATUS_W1TS 	(HWREG32(0x3FF44048)) // Registro para establecer (SET) el estado de interrupción GPIO 0-31
#define GPIO_STATUS_W1TC 	(HWREG32(0x3FF4404C)) // Registro para limpiar (CLEAR) el estado de interrupción GPIO 0-31

#define IO_MUX_GPIO18_REG  (HWREG32(0x3FF49070))
#define IO_MUX_GPIO19_REG  (HWREG32(0x3FF49074))
#define IO_MUX_GPIO12_REG  (HWREG32(0x3FF49034))
#define IO_MUX_GPIO13_REG  (HWREG32(0x3FF49038))
#define IO_MUX_GPIO14_REG  (HWREG32(0x3FF49030))

/**************************************************************************/
#define PULL_WPU    (1 << 8)   //Pull-up enable
#define PULL_WPD    (1 << 7)   //Pull-down enable
#define FUN_IE      (1 << 9)    //Input enable
#define MCU_SEL     (1 << 12)
#define PIN4 0x10
#define PIN5 0x20
#define PIN18 (1<<18 )// 0x40000
#define PIN19 (1<<19) // 0x80000

// VARIABLES GLOBALES
bool led_state [] = {false, true};      // ESTADOS DEL LED PARA APAGADO Y ENCENDIDO
bool state_pin18        = true;
bool state_pin18_old    = true;
bool evento             = false;
static void IRAM_ATTR gpio_isr(void *arg)
{
    if (GPIO_STATUS & PIN18) {

        // acción rápida
        GPIO_OUT_W1TS |= PIN4;
        GPIO_OUT_W1TC |= PIN5;

        // limpiar interrupción
        GPIO_STATUS_W1TC |= PIN18;
    }
}
// APLICACION
intr_handle_t handle = NULL;
void app_main(void)
{
    // ===================== CONFIG. HARDWARE =================================================
	GPIO_ENABLE   |= (PIN4 |PIN5);        //HABILITACION DEL PIN 4 Y 5 PARA SALIDA "LEDs"
	GPIO_OUT 	  |= (PIN4 |PIN5);  
    // ================== PARA CONFIGURAR LOS PINES CoMO ENTRADA ==============================
    GPIO_ENABLE  &= ~(PIN18 | PIN19);      // DESHABILITAMOS EL PIN 18 Y 19 COMO SALIDA
    
    IO_MUX_GPIO18_REG |= FUN_IE;              // HABILITAMOS EL PIN 18 COMO ENTRADA
    IO_MUX_GPIO18_REG &= ~(1<<12 | 1<<14);    // PARA SELECCIONAR LA FUNCION 2 del PIN18 EN MCU_SEL
    IO_MUX_GPIO18_REG |=  (1<<13);  
    IO_MUX_GPIO18_REG |= PULL_WPU;            // HABILITAMOS PULL-UP EN PIN18
    //IO_MUX_GPIO18_REG &= ~(PULL_WPD);       // DESHABILITAMOS PULL-DOWN EN PIN18

    IO_MUX_GPIO19_REG |= FUN_IE;              // HABILITAMOS EL PIN 19 COMO ENTRADA
    IO_MUX_GPIO19_REG &= ~(1<<12 | 1<<14);    // PARA SELECCIONAR LA FUNCION 2 del PIN19 EN MCU_SEL
    IO_MUX_GPIO19_REG |=  (1<<13);
    IO_MUX_GPIO19_REG |= PULL_WPU;            // HABILITAMOS PULL-UP EN PIN19

    // CONFIGURACION DE INTERRUPCIONES EN PIN19
    // Limpiar configuración previa
    GPIO_PIN19_REG &= ~(0xF << 7);     // limpia INT_TYPE
    // Flanco descendente
    GPIO_PIN19_REG |= (2 << 7);        // INT_TYPE = 2 para flanco descendente
    // Habilitar interrupción
    GPIO_PIN19_REG |= (1 << 13); // INT_ENA
    
    esp_intr_alloc(
        ETS_GPIO_INTR_SOURCE,   // fuente: GPIO
        ESP_INTR_FLAG_IRAM,     // ISR en IRAM
        gpio_isr,               // handler
        NULL,
        &handle
    );
    // =========================================================================================
    printf("===== ENE2026 - \"Software Embebido\" ======\n@project: IO_POINTER_ENE2026\n@author: Alfredo Chacon\n@date: 2026-01-15\n");
    printf("Iniciando sistema MACROS...\n");
    printf("Presiona el boton conectado al pin 18 para cambiar el estado de los LEDs\n");
    printf("LED1: GPIO4, LED2: GPIO5\n==============================================\n");
    
    while(true){
        state_pin18 = GPIO_IN & PIN18;  //LECTURA DEL PIN18
        //state_pin18 = ((*gpio_in & PIN18) != 0); // FORZAMOS A QUE SEA 0 o 1 ESTRICTAMENTE
        if ((state_pin18 == false) && (state_pin18_old == true)) { // DETECCION DE FLANCO DESCENDENTE EN PIN18
            printf("Boton 1 presionado\n");
            led_state[0] = !led_state[0]; // CAMBIO DE ESTADO DEL LED1
            led_state[1] = !led_state[1]; // CAMBIO DE ESTADO DEL LED2
            evento = true;
        }
        state_pin18_old = state_pin18;

        if (!(GPIO_IN & PIN19)) { // LECTURA DEL PIN19
            printf("Boton 2 presionado\n");
            led_state[0] = !led_state[0]; // CAMBIO DE ESTADO DEL LED1
            led_state[1] = !led_state[1]; // CAMBIO DE ESTADO DEL LED2
            evento = true;
            vTaskDelay(pdMS_TO_TICKS(90)); // RETRASO PARA EVITAR REBOTES EN EL BOTON 2
        }
		// ACTUALIZACION DE LOS ESTADOS DE LOS LED
        /*NOTA: Los registros W1TS y W1TC son de solo escritura (write-only) para efectos de activación. 
                Al leerlos, suelen devolver 0 o basura.*/
        if (led_state[0]) {
            GPIO_OUT_W1TS |= PIN4; // ENCENDIDO DEL LED1
            if (evento) {
                printf("LED1 encendido\n");
                evento = false;
            }
        } else {
            GPIO_OUT_W1TC |= PIN4; // APAGADO DEL LED1
        }
        if (led_state[1]) {
            GPIO_OUT_W1TS |= PIN5; // ENCENDIDO DEL LED2
            if (evento) {
                printf("LED2 encendido\n");
                evento = false;
            }
        } else {
            GPIO_OUT_W1TC |= PIN5; // APAGADO DEL LED2
        }
		//usleep(10000); // RETRASO DE 10ms PARA EVITAR REBOTES EN LOS BOTONES
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}