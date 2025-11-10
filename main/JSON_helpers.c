#include <stdio.h>
#include <string.h>
#include "esp_err.h"
#include "esp_log.h"
#include "esp_spiffs.h"
#include "cJSON.h"
#include "fs_helpers.h"

static const char *TAG = "FS_HELPERS";

void fs_mount_or_die() {
    esp_vfs_spiffs_conf_t conf = {
        .base_path = "/spiffs",
        .partition_label = NULL,
        .max_files = 8,
        .format_if_mount_failed = true
    };
    ESP_ERROR_CHECK(esp_vfs_spiffs_register(&conf));

    size_t total = 0, used = 0;
    ESP_ERROR_CHECK(esp_spiffs_info(NULL, &total, &used));
    ESP_LOGI(TAG, "SPIFFS mounted. total=%u bytes, used=%u bytes",
             (unsigned)total, (unsigned)used);
}

void fs_print_file(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) { printf("[-] open for read failed: %s\n", path); return; }

    printf("[*] contents of %s:\n", path);
    char line[160];
    while (fgets(line, sizeof line, f)) {
        printf("%s", line);
    }
    printf("\n");
    fclose(f);
}


/* -------------------------------------------------------------
 * Function: read_small_file()
 * Purpose:
 *  - Reads the entire content of a small text file into a buffer.
 *  - Commonly used here to load JSON text from SPIFFS into memory.
 * Parameters:
 *  - path: full path to the file (e.g., "/spiffs/config.json")
 *  - buf:  character array (buffer) where the file content will be stored
 *  - bufsz: size of the buffer (in bytes)
 * Returns:
 *  - true  → if file read successfully and contains data
 *  - false → if file doesn't exist or is empty
 * ------------------------------------------------------------- */
bool read_small_file(const char *path, char *buf, size_t bufsz) {
    FILE *f = fopen(path, "r");
    if (!f) return false;

    // Read up to (bufsz - 1) bytes into the buffer
    // fread() returns the number of bytes successfully read
    size_t n = fread(buf, 1, bufsz - 1, f);
    fclose(f);
    buf[n] = '\0';   // Null-terminate the buffer (make it a valid C string)
    return n > 0;    // Return true if we read something (n > 0)
}

/* -------------------------------------------------------------
 * Function: save_json()
 * Purpose:
 *  - Converts a cJSON object into text and saves it as a file.
 *  - Used to store configuration or sensor data in SPIFFS.
 * Parameters:
 *  - path:  full path to save file (e.g., "/spiffs/demo_status.json")
 *  - root:  pointer to the root cJSON object to save
 * Returns:
 *  - true  → if the JSON file was successfully written
 *  - false → if writing or memory allocation failed
 * ------------------------------------------------------------- */
bool save_json(const char *path, cJSON *root) {
    char *txt = cJSON_Print(root);                  // Convert cJSON object → formatted JSON string
    if (!txt) return false;                         // If conversion failed, return false

    FILE *f = fopen(path, "w");
    if (!f) { cJSON_free(txt); return false; }      // ...free the JSON string and return false
    fprintf(f, "%s\n", txt);
    fclose(f);
    cJSON_free(txt);                                // Free the temporary JSON string memory
    return true;                                    // Indicate success
}
