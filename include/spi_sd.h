#pragma once

#include "defs.h"

typedef enum {
    SD_CARD_TYPE_UNKNOWN = 0,
    SD_CARD_TYPE_SDSC,
    SD_CARD_TYPE_SDHC,
    SD_CARD_TYPE_SDXC
} sd_card_type_t;

typedef struct {
    sd_card_type_t type;
    uint32_t       block_size_bytes;   // always 512 in practice
    uint64_t       block_count;        // total number of logical blocks
    uint32_t       max_bus_khz;        // max supported SPI freq after init
    uint32_t       erase_block_blocks; // erase granularity in logical blocks
    bool           supports_trim;
    bool           supports_4bit;
} sd_card_info_t;

typedef enum {
    SD_OK = 0,
    SD_ERR_TIMEOUT,
    SD_ERR_CRC,
    SD_ERR_BUSY,
    SD_ERR_PARAM,
    SD_ERR_IO,
    SD_ERR_NOCARD,
    SD_ERR_UNSUPPORTED,
    SD_ERR_STATE
} sd_result_t;

typedef enum {
    SD_CTRL_GET_ERASE_SIZE,   // returns erase granularity in blocks
    SD_CTRL_TRIM,             // argument: sd_trim_args_t*
    SD_CTRL_SET_POWER_STATE,  // sleep/wake
    SD_CTRL_GET_STATUS,       // R1/R2-like status word
    SD_CTRL_REINIT,           // restart init sequence
} sd_control_cmd_t;

typedef struct {
    uint32_t lba_start;
    uint32_t block_count;
} sd_trim_args_t;

typedef struct sd_card sd_card_t; // opaque to the API user

typedef struct {
    void (*delay_ms)(uint32_t ms);

    sd_result_t (*spi_init)(void);
    sd_result_t (*spi_set_clock_khz)(uint32_t khz);
    sd_result_t (*spi_txrx)(const uint8_t *tx, uint8_t *rx, size_t len);
    sd_result_t (*spi_cs)(bool asserted);  // true = CS low
} sd_host_if_t;

sd_result_t sd_card_create(const sd_host_if_t *host, sd_card_t **out_card);
sd_result_t sd_card_init(sd_card_t *card);
void        sd_card_destroy(sd_card_t *card);

sd_result_t sd_control(sd_card_t *card,
                       sd_control_cmd_t cmd,
                       void *in_out_arg);

sd_result_t sd_card_get_info(sd_card_t *card, sd_card_info_t *out_info);

sd_result_t sd_read_blocks(sd_card_t *card,
                           uint32_t    lba,
                           uint32_t    block_count,
                           void       *buffer);

sd_result_t sd_write_blocks(sd_card_t *card,
                            uint32_t    lba,
                            uint32_t    block_count,
                            const void *buffer);