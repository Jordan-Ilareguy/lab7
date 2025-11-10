#ifndef FS_HELPERS_H
#define FS_HELPERS_H

#include <stdbool.h>
#include <stddef.h>
#include "cJSON.h"

// Filenames on SPIFFS
#define CFG_PATH     "/spiffs/config.json"
#define STATUS_PATH  "/spiffs/status.json"

// SPIFFS helpers
void fs_mount_or_die();
void fs_print_file(const char *path);

// JSON file helpers
bool read_small_file(const char *path, char *buf, size_t bufsz);
bool save_json(const char *path, cJSON *root);

#endif // FS_HELPERS_H
