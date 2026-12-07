#include "mikrofon.h"

#include <Arduino.h>
#include <driver/i2s_std.h>
#include <cstdint>
#include <arduinoFFT.h>

constexpr int FFT_SAMPLES = 512;
constexpr int MIKROFON_FFT_SCHWELLE = 2000;

static float real[FFT_SAMPLES];
static float imag[FFT_SAMPLES];


static ArduinoFFT<float> fft(real, imag, FFT_SAMPLES, 32000.0f);

static float frequenzAktuell = 0;
static float frequenzMaximum = 0;

static i2s_chan_handle_t rxKanal = nullptr;
static int maxPegel = 0;

void mikrofonStart() {
    i2s_chan_config_t kanal = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);

    if (i2s_new_channel(&kanal, nullptr, &rxKanal) != ESP_OK)
    {
        Serial.println("I2S Kanalfehler");
        return;
    }
    
    i2s_std_config_t config = {
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(32000),
        .slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_MONO),
        .gpio_cfg = {
            .mclk = I2S_GPIO_UNUSED,
            .bclk = GPIO_NUM_4,
            .ws = GPIO_NUM_5,
            .dout = I2S_GPIO_UNUSED,
            .din = GPIO_NUM_6
        }
    };

    config.slot_cfg.slot_mask = I2S_STD_SLOT_LEFT;

    if (i2s_channel_init_std_mode( rxKanal, &config) != ESP_OK || i2s_channel_enable(rxKanal) != ESP_OK)
    {
        Serial.println("I2S Initialisierungsfehler");
    }
}

int mikrofonPegel() {
    int32_t daten[FFT_SAMPLES];
    size_t bytes = 0;

    if (rxKanal == nullptr || i2s_channel_read(rxKanal, daten, sizeof(daten), &bytes, 200) != ESP_OK || bytes == 0)
        return -1;
    
    int minimum = INT32_MAX;
    int maximum = INT32_MIN;

    for (size_t i = 0; i < bytes / 4; i++) {
        int wert = daten[i] >> 14;
        if (wert < minimum) minimum = wert;
        if (wert > maximum) maximum = wert;
    }

    if (bytes == sizeof(daten) && maximum - minimum > MIKROFON_FFT_SCHWELLE)
    {
        for (int i = 0; i < FFT_SAMPLES; i++)
        {
            real[i] = daten[i] >> 14;
            imag[i] = 0;
        }

        fft.dcRemoval();
        fft.windowing(FFTWindow::Hamming, FFTDirection::Forward);
        fft.compute(FFTDirection::Forward);
        fft.complexToMagnitude();

        frequenzAktuell = fft.majorPeak();
    }
    else
    {
        frequenzAktuell = 0;
    }

    return maximum - minimum;
}

void mikrofonAktualisieren() {
    static unsigned long fensterStart = millis();
    if (millis() - fensterStart >= 2000)
    {
        maxPegel = 0;
        frequenzMaximum = 0;
        fensterStart = millis();
    }

    static unsigned long startzeit = millis();

    int pegel = mikrofonPegel();
    if (millis() - startzeit < 1000)
        return;

    if (pegel > maxPegel)
    {
        maxPegel = pegel;
        frequenzMaximum = frequenzAktuell;
    }
}

int mikrofonMaximumAbholen()
{
    int wert = maxPegel;
    maxPegel = 0;
    return wert;
}

float mikrofonFrequenzAbholen()
{
    float wert = frequenzMaximum;
    frequenzMaximum = 0;
    return wert;
}