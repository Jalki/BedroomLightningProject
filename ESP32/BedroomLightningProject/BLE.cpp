//This code is used to handle the Bluetooth Low Energy (BLE) functionality of the ESP32 microcontroller. It allows the device to communicate with other BLE-enabled devices, such as smartphones or tablets, to control the bedroom lighting system. The code is written in C++ and uses the Arduino framework for ESP32 development.
#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

extern "C" {
    #include "esp_system.h"
    #include "esp_log.h"
    #include "nvs_flash.h"

    #include "esp_bt.h"
    #include "esp_gap_ble_api.h"
    #include "esp_gatts_api.h"
    #include "esp_bt_main.h"
    #include "esp_gatt_common_api.h"
}

static const char* TAG = "BLE_SERVER";

// =============================
// UUIDs (Customize These)
// =============================
#define SERVICE_UUID        0x00FF
#define CHAR_UUID           0xFF01
#define DEVICE_NAME         "ESP32_LIGHTNING"

// =============================
// Globals
// =============================
static uint16_t gatts_if_global = 0;
static uint16_t conn_id_global = 0;
static esp_gatt_srvc_id_t service_id;
static uint16_t char_handle;

// =============================
// GAP Callback
// =============================
void gap_event_handler(esp_gap_ble_cb_event_t event, esp_ble_gap_cb_param_t *param) {
    switch (event) {
        case ESP_GAP_BLE_ADV_START_COMPLETE_EVT:
            ESP_LOGI(TAG, "Advertising started");
            break;

        default:
            break;
    }
}

// =============================
// GATT Event Handler
// =============================
void gatts_event_handler(esp_gatts_cb_event_t event,
                         esp_gatt_if_t gatts_if,
                         esp_ble_gatts_cb_param_t *param) {

    switch (event) {

        case ESP_GATTS_REG_EVT:
            ESP_LOGI(TAG, "GATT Server Registered");

            gatts_if_global = gatts_if;

            service_id.is_primary = true;
            service_id.id.inst_id = 0;
            service_id.id.uuid.len = ESP_UUID_LEN_16;
            service_id.id.uuid.uuid.uuid16 = SERVICE_UUID;

            esp_ble_gatts_create_service(gatts_if, &service_id, 4);
            break;

        case ESP_GATTS_CREATE_EVT:
            ESP_LOGI(TAG, "Service Created");

            esp_ble_gatts_start_service(param->create.service_handle);

            esp_bt_uuid_t char_uuid;
            char_uuid.len = ESP_UUID_LEN_16;
            char_uuid.uuid.uuid16 = CHAR_UUID;

            esp_ble_gatts_add_char(
                param->create.service_handle,
                &char_uuid,
                ESP_GATT_PERM_READ | ESP_GATT_PERM_WRITE,
                ESP_GATT_CHAR_PROP_BIT_READ |
                ESP_GATT_CHAR_PROP_BIT_WRITE |
                ESP_GATT_CHAR_PROP_BIT_NOTIFY,
                NULL,
                NULL
            );
            break;

        case ESP_GATTS_ADD_CHAR_EVT:
            ESP_LOGI(TAG, "Characteristic Added");
            char_handle = param->add_char.attr_handle;
            break;

        case ESP_GATTS_CONNECT_EVT:
            ESP_LOGI(TAG, "Device Connected");
            conn_id_global = param->connect.conn_id;
            break;

        case ESP_GATTS_DISCONNECT_EVT:
            ESP_LOGI(TAG, "Device Disconnected");

            esp_ble_gap_start_advertising(&(esp_ble_adv_params_t){
                .adv_int_min = 0x20,
                .adv_int_max = 0x40,
                .adv_type = ADV_TYPE_IND,
                .own_addr_type = BLE_ADDR_TYPE_PUBLIC,
                .channel_map = ADV_CHNL_ALL,
                .adv_filter_policy = ADV_FILTER_ALLOW_SCAN_ANY_CON_ANY
            });
            break;

        case ESP_GATTS_READ_EVT:
            ESP_LOGI(TAG, "Read Request");

            esp_gatt_rsp_t rsp;
            memset(&rsp, 0, sizeof(rsp));

            rsp.attr_value.handle = param->read.handle;
            rsp.attr_value.len = 4;
            memcpy(rsp.attr_value.value, "OK!", 4);

            esp_ble_gatts_send_response(
                gatts_if,
                param->read.conn_id,
                param->read.trans_id,
                ESP_GATT_OK,
                &rsp
            );
            break;

        case ESP_GATTS_WRITE_EVT:
            ESP_LOGI(TAG, "Write Received, len=%d", param->write.len);

            // Print received data
            printf("Data: ");
            for (int i = 0; i < param->write.len; i++) {
                printf("%c", param->write.value[i]);
            }
            printf("\n");

            // 👉 YOUR CONTROL LOGIC GOES HERE
            // Example:
            if (param->write.len > 0) {
                switch (param->write.value[0]) {
                    case '1':
                        ESP_LOGI(TAG, "Lightning ON");
                        break;
                    case '0':
                        ESP_LOGI(TAG, "Lightning OFF");
                        break;
                }
            }

            break;

        default:
            break;
    }
}

// =============================
// Main Entry
// =============================
extern "C" void app_main() {

    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES) {
        nvs_flash_erase();
        nvs_flash_init();
    }

    esp_bt_controller_config_t bt_cfg = BT_CONTROLLER_INIT_CONFIG_DEFAULT();

    esp_bt_controller_init(&bt_cfg);
    esp_bt_controller_enable(ESP_BT_MODE_BLE);

    esp_bluedroid_init();
    esp_bluedroid_enable();

    esp_ble_gap_register_callback(gap_event_handler);
    esp_ble_gatts_register_callback(gatts_event_handler);

    esp_ble_gatts_app_register(0);

    esp_ble_gap_set_device_name(DEVICE_NAME);

    esp_ble_gap_start_advertising(&(esp_ble_adv_params_t){
        .adv_int_min = 0x20,
        .adv_int_max = 0x40,
        .adv_type = ADV_TYPE_IND,
        .own_addr_type = BLE_ADDR_TYPE_PUBLIC,
        .channel_map = ADV_CHNL_ALL,
        .adv_filter_policy = ADV_FILTER_ALLOW_SCAN_ANY_CON_ANY
    });

    ESP_LOGI(TAG, "BLE Initialized");
}