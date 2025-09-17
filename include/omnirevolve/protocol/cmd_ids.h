#pragma once
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Shared command identifiers used by both MCUs.
typedef enum {
    CMD_INVALID = 0,
    CMD_CALIBRATE = 1,
    CMD_HOME = 2,
    CMD_EMERGENCY_STOP = 3,
    CMD_PEN_UP = 4,
    CMD_PEN_DOWN = 5,
    CMD_SET_COLOR = 6,
    CMD_GET_COLOR = 7,
    CMD_DRAW_BEGIN = 8,
    CMD_DUMMY_ACTIVE_COMMANDS_DELIMITER = 9,
    CMD_HEARTBEAT = 10,
    CMD_GET_STATUS = 11,
    CMD_GET_POSITION = 12,
    CMD_GET_LIMITS = 13,
    CMD_GET_CMD_STATUS = 14,
    CMD_COUNT
} command_id_t;

// Plotter-side command state (reported over GET_CMD_STATUS etc).
typedef enum {
    PLOTTER_CMD_STATE__UNDEFINED = 0,
    PLOTTER_CMD_STATE__RECEIVED  = 1,
    PLOTTER_CMD_STATE__EXECUTING = 2,
    PLOTTER_CMD_STATE__FINISHED  = 3,
    PLOTTER_CMD_STATE__FAILED    = 4
} CmdState_t;

// Size of one SPI streaming chunk (bytes) for drawing data.
#ifndef SPI_CHUNK_SIZE
#define SPI_CHUNK_SIZE 512
#endif

#ifdef __cplusplus
}
#endif
