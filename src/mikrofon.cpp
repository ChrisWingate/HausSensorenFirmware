#include "mikrofon.h"

#include <Arduino.h>
#include <driver/i2s_std.h>
#include <cstdint>

static i2s_chan_handle_t rxKanal = nullptr;


void mikrofonStart() {
    i2s_config_t c = {};
    c.mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX);
    c.sample_rate = 32000;
    c.bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT;
    c.channel_format = I2S_CHANNEL_FMT_ONLY_LEFT;
    c.communication_format = I2S_COMM_FORMAT_STAND_I2S;
    c.dma_buf_count = 4;
    c.dma_buf_len = 256;

    i2s_pin_config_t p = {};
    p.mck_io_num = I2S_PIN_NO_CHANGE;
    p.bck_io_num = 4;
    p.ws_io_num = 5;
    p.data_out_num = I2S_PIN_NO_CHANGE;
    p.data_in_num = 6;

    i2s_driver_install(I2S_NUM_0, &c, 0, nullptr);
    i2s_set_pin(I2S_NUM_0, &p);
}

int mikrofonPegel() {
    int32_t daten[256];
    size_t bytes = 0;

    if (i2s_read(I2S_NUM_0, daten, sizeof(daten), &bytes, pdMS_TO_TICKS(200)) != ESP_OK || bytes == 0)
        return -1;
    
    int minimum = INT32_MAX;
    int maximum = INT32_MIN;

    for (size_t i = 0; i < bytes / 4; i++) {
        int wert = daten[i] >> 14;
        if (wert < minimum) minimum = wert;
        if (wert > maximum) maximum = wert;
    }

    return maximum - minimum;
}
