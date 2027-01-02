#pragma once

#include <stdint.h>

#define SOSHO_MAX_TAP_DANCES 8
/* The macro RPC carries tap dance definitions under these ids. */
#define SOSHO_TAP_DANCE_RPC_BASE 100
/* 'T', index, term (LE16), then {kind, param (LE32)} for 1, 2, 3 taps and hold. */
#define SOSHO_TAP_DANCE_BLOB_SIZE 24

int sosho_tap_dance_set(uint8_t id, const uint8_t *data, uint16_t length);
int sosho_tap_dance_get(uint8_t id, uint8_t *dst, uint16_t capacity, uint16_t *length);
int sosho_tap_dance_delete(uint8_t id);
