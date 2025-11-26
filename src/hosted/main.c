// main.c
// Only used in hosted build for testing - not compiled into 'real' binary
#include <stdio.h>
#include "spi_sd.h"

int main() {
    printf("Hello, world!\n");

    sd_result_t res;
    sd_host_if_t sd_host_if;
    sd_card_t* sd_card;

    res = sd_card_create(&sd_host_if, &sd_card);
    if (res != SD_OK) {
        printf("SD card error %d", res);
        goto cleanup;
    }

cleanup:
    sd_card_destroy(sd_card);
    return 0;
}