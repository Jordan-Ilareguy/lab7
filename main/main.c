#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_vfs.h"
#include "fs_helpers.h"
#include "cJSON.h"

static const char *TAG = "JSON_SIMPLE_DEMO";

// We'll save our data for JSON here
#define DEMO_JSON_PATH   "/spiffs/demo_status.json"

/* -------------------------------------------------------------
 * Function: json_get_int()
 * Purpose:
 *  - Retrieve an integer value from a JSON object by key.
 *  - If the key doesn't exist or isn't an integer, return a default
 *    value set at function call.
 * ------------------------------------------------------------- */
int json_get_int(cJSON *obj, const char *key, int defval)
{
    cJSON *it = cJSON_GetObjectItem(obj, key);
    if (it != NULL && cJSON_IsNumber(it)) {
        return it->valueint;
    } else {
        return defval;
    }
}

/* -------------------------------------------------------------
 * Function: json_get_str()
 * Purpose:
 *  - Retrieve a string value from a JSON object by key.
 *  - If the key doesn't exist or isn't a string, return a default
 *    value set at function call.
 * ------------------------------------------------------------- */
const char *json_get_str(cJSON *obj, const char *key, const char *defval)
{
    cJSON *it = cJSON_GetObjectItem(obj, key);
    if (it != NULL && cJSON_IsString(it)) {
        return it->valuestring;
    } else {
        return defval;
    }
}

/* -------------------------------------------------------------
 * Function: app_main()
 * Purpose:
 *  - Simple one-shot demo of cJSON using fake sensor data.
 *  - Steps:
 *      1) Mount SPIFFS.
 *      2) Create JSON object with pot, temperature, humidity, status.
 *      3) Save it using save_json().
 *      4) Read file back and parse it.
 *      5) Print values using helper functions.
 * ------------------------------------------------------------- */
void app_main()
{
    // STEP 1: Mount SPIFFS
    fs_mount_or_die();

    // STEP 2: Create JSON object with fake sensor data
    // Example JSON:
    // {
    //   "device": "S3-Env-Demo",
    //   "pot_raw": 2500,
    //   "temperature_c": 23,
    //   "humidity_percent": 45,
    //   "status": "OK"
    // }
    cJSON *root = cJSON_CreateObject();
    if (root == NULL) {
        ESP_LOGE(TAG, "Failed to create cJSON root");
        return;
    }

    // Fake sensor readings
    int pot_raw = 2500;          // pretend potentiometer value
    int temperature_c = 23;      // pretend 23°C
    int humidity_percent = 45;   // pretend 45% RH

    cJSON_AddStringToObject(root, "device", "S3-Env-Demo");
    cJSON_AddNumberToObject(root, "pot_raw", pot_raw);
    cJSON_AddNumberToObject(root, "temperature_c", temperature_c);
    cJSON_AddNumberToObject(root, "humidity_percent", humidity_percent);
    cJSON_AddStringToObject(root, "status", "OK");

    // STEP 3: Save JSON to file using your helper
    save_json(DEMO_JSON_PATH, root);

    // JSON object is no longer needed after saving
    cJSON_Delete(root);

    ESP_LOGI(TAG, "Wrote demo JSON to %s", DEMO_JSON_PATH);
    fs_print_file(DEMO_JSON_PATH);   // Print JSON file to terminal

    // STEP 4: Read JSON file back into a buffer
    char buffer[256] = {0};
    if (!read_small_file(DEMO_JSON_PATH, buffer, sizeof(buffer))) {
        ESP_LOGE(TAG, "Failed to read back %s", DEMO_JSON_PATH);
        return;
    }

    ESP_LOGI(TAG, "Raw JSON read back: %s", buffer);

    // STEP 5: Parse JSON string into cJSON object
    cJSON *parsed = cJSON_Parse(buffer);
    if (parsed == NULL) {
        ESP_LOGE(TAG, "Failed to parse JSON from %s", DEMO_JSON_PATH);
        return;
    }


    // STEP 6: Read values using helper functions

    // Note: Program looks for the key inside the JSON.
    // If it’s there and it’s a number, gives its value.
    // Otherwise, gives a safe backup/default value instead.
    const char *device = json_get_str(parsed, "device", "unknown");
    pot_raw = json_get_int(parsed, "pot_raw", -1);
    temperature_c = json_get_int(parsed, "temperature_c", -100);
    humidity_percent = json_get_int(parsed, "humidity_percent", -1);
    const char *status = json_get_str(parsed, "status", "UNKNOWN");

    // STEP 7: Print values to serial monitor
    ESP_LOGI(TAG, "Device           : %s", device);
    ESP_LOGI(TAG, "Pot raw          : %d", pot_raw);
    ESP_LOGI(TAG, "Temperature (C)  : %d", temperature_c);
    ESP_LOGI(TAG, "Humidity (%%)     : %d", humidity_percent);
    ESP_LOGI(TAG, "Status           : %s", status);

    // Clean up parsed JSON object
    cJSON_Delete(parsed);

    vTaskDelay(pdMS_TO_TICKS(1000));
}
