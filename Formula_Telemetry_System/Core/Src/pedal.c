/**
 * @file    pedal.c
 * @brief   APPS pedal sensorleri icin 8 orneklik hareketli ortalama filtresi ve normalizasyon.
 */

#include "pedal.h"
#include <string.h>

#define PEDAL_CHANNEL_COUNT 2U /* Kanal 0: APPS1, Kanal 1: APPS2 */

static uint16_t ma_buffer[PEDAL_CHANNEL_COUNT][PEDAL_MOVING_AVG_LEN];
static uint32_t ma_sum[PEDAL_CHANNEL_COUNT];
static uint8_t  ma_index[PEDAL_CHANNEL_COUNT];
static uint8_t  ma_count[PEDAL_CHANNEL_COUNT];

/**
 * @brief  APPS1 ve APPS2 kanallarinin hareketli ortalama (Moving Average)
 *         dairesel tamponlarini, toplamlarini ve indekslerini sifirlar.
 */
void Pedal_Init(void)
{
    memset(ma_buffer, 0, sizeof(ma_buffer));
    memset(ma_sum, 0, sizeof(ma_sum));
    memset(ma_index, 0, sizeof(ma_index));
    memset(ma_count, 0, sizeof(ma_count));
}

/**
 * @brief  Belirtilen pedal kanali icin PEDAL_MOVING_AVG_LEN (8) orneklik
 *         O(1) hareketli ortalama (Moving Average) filtresi uygular.
 * @param  raw_sample: Yeni okunan ham 12-bit ADC degeri (0-4095)
 * @param  channel:    Pedal kanali (0: APPS1, 1: APPS2)
 * @retval Filtrelenmis 12-bit ADC degeri (gecersiz kanalda ham deger doner)
 */
uint16_t Pedal_FilterMovingAverage(uint16_t raw_sample, uint8_t channel)
{
    if (channel >= PEDAL_CHANNEL_COUNT) {
        return raw_sample;
    }

    uint8_t idx = ma_index[channel];

    /* Eski ornegi toplamdan dus, yeni ornegi ekle (O(1) islem) */
    ma_sum[channel] -= ma_buffer[channel][idx];
    ma_buffer[channel][idx] = raw_sample;
    ma_sum[channel] += raw_sample;

    /* Dairesel tampon indeksini ilerlet (0..7 -> 0) */
    ma_index[channel] = (uint8_t)((idx + 1U) % PEDAL_MOVING_AVG_LEN);

    /* Ilk 8 ornek dolana kadar gercek ornek sayisina bol (acilis sapmasini onler) */
    if (ma_count[channel] < PEDAL_MOVING_AVG_LEN) {
        ma_count[channel]++;
    }

    return (uint16_t)(ma_sum[channel] / ma_count[channel]);
}

/**
 * @brief  Ham ADC degerini (PEDAL_ADC_MIN_RAW..PEDAL_ADC_MAX_RAW) %0-100 gaz
 *         yuzdesine normalize eder. Gecersiz aralikta guvenlik geregi %0 doner.
 * @param  raw_adc:     Filtrelenmis veya ham 12-bit ADC degeri (500-4000)
 * @param  is_inverted: false -> APPS1 normal egri (500=%0, 4000=%100),
 *                      true  -> APPS2 ters egri   (4000=%0, 500=%100)
 * @retval Hesaplanan gaz pedali yuzdesi (0-100)
 */
uint8_t Pedal_Normalize(uint16_t raw_adc, bool is_inverted)
{
    if ((raw_adc < PEDAL_ADC_MIN_RAW) || (raw_adc > PEDAL_ADC_MAX_RAW)) {
        return 0U;
    }

    uint32_t span = (uint32_t)(PEDAL_ADC_MAX_RAW - PEDAL_ADC_MIN_RAW);
    if (!is_inverted) {
        return (uint8_t)(((uint32_t)(raw_adc - PEDAL_ADC_MIN_RAW) * 100U) / span);
    } else {
        return (uint8_t)(((uint32_t)(PEDAL_ADC_MAX_RAW - raw_adc) * 100U) / span);
    }
}
