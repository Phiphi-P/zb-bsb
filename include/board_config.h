#pragma once

#include <cstdint>
#include "driver/gpio.h"
#include "driver/uart.h"

namespace zb_bsb {
namespace board {

// ============================================================================
// Brochage matériel — ESP32-C6-WROOM-1 (adaptation du projet prévu pour XIAO)
// ============================================================================

// Interface UART BSB (4800 bauds, 8 bits, Parité IMPAIRE, 1 bit de stop)
static constexpr uart_port_t BSB_UART_PORT = UART_NUM_1;
static constexpr gpio_num_t  BSB_RX_PIN    = GPIO_NUM_2;
static constexpr gpio_num_t  BSB_TX_PIN    = GPIO_NUM_10;
static constexpr int         BSB_BAUD_RATE = 4800;

// Adresses sur le bus BSB
static constexpr uint8_t BSB_DEFAULT_SRC_ADDR = 0x42;
static constexpr uint8_t BSB_DEFAULT_DST_ADDR = 0x00;

// ============================================================================
// Paramètres Zigbee OTA (Over-The-Air Firmware Upgrade — Cluster 0x0019)
// ============================================================================
#ifndef ZB_BSB_OTA_FILE_VERSION
#define ZB_BSB_OTA_FILE_VERSION      0x01010000UL
#endif

#ifndef ZB_BSB_OTA_MANUFACTURER_CODE
#define ZB_BSB_OTA_MANUFACTURER_CODE 0x131B
#endif

#ifndef ZB_BSB_OTA_IMAGE_TYPE
#define ZB_BSB_OTA_IMAGE_TYPE        0x0001
#endif

#ifndef ZB_BSB_OTA_HW_VERSION
#define ZB_BSB_OTA_HW_VERSION        0x0001
#endif

#ifndef ZB_BSB_OTA_MAX_DATA_SIZE
#define ZB_BSB_OTA_MAX_DATA_SIZE     223
#endif

#ifndef ZB_BSB_OTA_QUERY_INTERVAL_MIN
#define ZB_BSB_OTA_QUERY_INTERVAL_MIN 60
#endif

// LED d'état (active à l'état BAS). Pas de LED simple sur ce module :
// la broche est conservée, elle ne sert que si tu ajoutes une LED externe.
static constexpr gpio_num_t PIN_USER_LED = GPIO_NUM_15;

// Bouton BOOT de la carte (actif à l'état BAS)
// - Appui 3 à 8 s : relance l'auto-découverte de la PAC
// - Appui > 8 s   : réinitialisation usine Zigbee + re-découverte
static constexpr gpio_num_t PIN_BOOT_BUTTON = GPIO_NUM_9;

// Pas de commutateur d'antenne sur le module WROOM-1 (antenne imprimée) :
// ces broches ne sont plus utilisées.
static constexpr gpio_num_t PIN_RF_SWITCH_EN  = GPIO_NUM_3;
static constexpr gpio_num_t PIN_RF_SWITCH_SEL = GPIO_NUM_14;

// Sans objet sur cette carte : ne fait rien.
inline void set_xiao_rf_antenna(bool use_external_antenna) {
    (void)use_external_antenna;
}

// Sans objet sur cette carte : ne fait rien.
inline void init_xiao_rf_antenna(bool use_external_antenna = false) {
    (void)use_external_antenna;
}

inline void init_user_io() {
    gpio_config_t led_conf = {};
    led_conf.intr_type    = GPIO_INTR_DISABLE;
    led_conf.mode         = GPIO_MODE_OUTPUT;
    led_conf.pin_bit_mask = (1ULL << PIN_USER_LED);
    gpio_config(&led_conf);
    gpio_set_level(PIN_USER_LED, 1);

    gpio_config_t btn_conf = {};
    btn_conf.intr_type    = GPIO_INTR_DISABLE;
    btn_conf.mode         = GPIO_MODE_INPUT;
    btn_conf.pin_bit_mask = (1ULL << PIN_BOOT_BUTTON);
    btn_conf.pull_up_en   = GPIO_PULLUP_ENABLE;
    gpio_config(&btn_conf);
}

inline void set_status_led(bool on) {
    gpio_set_level(PIN_USER_LED, on ? 0 : 1);
}

} // namespace board
} // namespace zb_bsb
