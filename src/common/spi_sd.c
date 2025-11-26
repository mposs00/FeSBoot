#include "spi_sd.h"
#include "memory.h"

struct sd_card {
    sd_host_if_t host;

    sd_card_type_t type;
    uint32_t block_size;
    uint64_t block_count;

    uint32_t ocr;
    uint32_t rca;
    uint8_t  csd[16];
    uint8_t  cid[16];

    bool initialized;
    bool high_capacity;

    // internal state flags
    uint8_t last_r1;
};

sd_result_t sd_card_create(const sd_host_if_t *host, sd_card_t **out_card) {
    sd_card_t *card = malloc(sizeof(struct sd_card));
    if (!card) return SD_ERR_IO;

    memset(card, 0, sizeof(*card));
    card->host = *host;

    *out_card = card;
    return SD_OK;
}

sd_result_t sd_card_init(sd_card_t *card) {

}

void sd_card_destroy(sd_card_t *card) {
    free(card);
}

sd_result_t sd_control(sd_card_t *card, sd_control_cmd_t cmd, void *in_out_arg) {
    
}

sd_result_t sd_card_get_info(sd_card_t *card, sd_card_info_t *out_info) {
    
}

sd_result_t sd_read_blocks(sd_card_t *card, uint32_t lba, uint32_t block_count, void *buffer) {

}

sd_result_t sd_write_blocks(sd_card_t *card, uint32_t lba, uint32_t block_count, const void *buffer) {

}