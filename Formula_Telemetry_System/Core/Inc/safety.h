/**
 * @file    safety.h
 * @brief   Formula Student T11.8 plausibility ve SCS (<0.1V / >3.2V) emniyet modulu arayuzu.
 */

#ifndef INC_SAFETY_H_
#define INC_SAFETY_H_

#include <stdint.h>
#include <stdbool.h>
#include "app_config.h"

/**
 * @brief  Emniyet modulunun dahili hata zamanlayicisini sifirlar.
 */
void Safety_Init(void);

/**
 * @brief  APPS1 ve APPS2 ham ADC degerlerinin guvenli voltaj araliginda (0.1V-3.2V) olup olmadigini denetler.
 * @param  raw_apps1: APPS1 ham 12-bit ADC degeri (0-4095)
 * @param  raw_apps2: APPS2 ham 12-bit ADC degeri (0-4095)
 * @retval true: Guvenli aralikta, false: Kablo kopmasi veya kisa devre
 */
bool Safety_CheckSCSRange(uint16_t raw_apps1, uint16_t raw_apps2);

/**
 * @brief  T11.8 plausibility kontrolunu yapar (1 ms periyotla cagrilir; >%10 fark ve 100 ms asimda hata).
 * @param  apps1_pct: APPS1 gaz yuzdesi (0-100)
 * @param  apps2_pct: APPS2 gaz yuzdesi (0-100)
 * @retval true: Surus izni var, false: APPS hatasi (Safe State)
 */
bool Safety_EvaluateT11_8(uint8_t apps1_pct, uint8_t apps2_pct);

/**
 * @brief  SCS ve T11.8 kontrollerini birlikte degerlendirip 8-bit error_code bitmaski dondurur.
 * @param  raw_apps1: APPS1 ham 12-bit ADC degeri (0-4095)
 * @param  raw_apps2: APPS2 ham 12-bit ADC degeri (0-4095)
 * @param  apps1_pct: APPS1 gaz yuzdesi (0-100)
 * @param  apps2_pct: APPS2 gaz yuzdesi (0-100)
 * @retval ERR_NONE (0x00), ERR_APPS_PLAUSIBILITY (0x01), ERR_SCS_OUT_OF_RANGE (0x02) veya 0x03
 */
uint8_t Safety_GetErrorCode(uint16_t raw_apps1, uint16_t raw_apps2,
                            uint8_t apps1_pct, uint8_t apps2_pct);

#endif /* INC_SAFETY_H_ */
