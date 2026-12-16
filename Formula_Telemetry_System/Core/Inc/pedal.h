/**
 * @file    pedal.h
 * @brief   APPS pedal sensorleri icin hareketli ortalama filtresi ve %0-100 normalizasyon arayuzu.
 */

#ifndef INC_PEDAL_H_
#define INC_PEDAL_H_

#include <stdint.h>
#include <stdbool.h>
#include "app_config.h"

/**
 * @brief  APPS1 ve APPS2 hareketli ortalama tamponlarini ve sayaclarini sifirlar.
 */
void Pedal_Init(void);

/**
 * @brief  Belirtilen kanal icin PEDAL_MOVING_AVG_LEN (8) orneklik hareketli ortalama filtresi uygular.
 * @param  raw_sample: Ham 12-bit ADC ornegi (0-4095)
 * @param  channel:    Pedal kanali (0: APPS1, 1: APPS2)
 * @retval Filtrelenmis 12-bit ADC degeri
 */
uint16_t Pedal_FilterMovingAverage(uint16_t raw_sample, uint8_t channel);

/**
 * @brief  Ham ADC degerini (500-4000) normal veya ters egri ile %0-100 gaz yuzdesine cevirir.
 * @param  raw_adc:     Filtrelenmis veya ham 12-bit ADC degeri
 * @param  is_inverted: false -> normal egri (APPS1), true -> ters egri (APPS2)
 * @retval Gaz pedali yuzdesi (0-100)
 */
uint8_t Pedal_Normalize(uint16_t raw_adc, bool is_inverted);

#endif /* INC_PEDAL_H_ */
