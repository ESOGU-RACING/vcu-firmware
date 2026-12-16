/**
 * @file    safety.c
 * @brief   Formula Student T11.8 plausibility, SCS (<0.1V / >3.2V) kontrolu ve error_code uretimi.
 */

#include "safety.h"

static uint32_t apps_fault_duration_ms = 0U;

/**
 * @brief  Emniyet modulunun dahili hata zamanlayicisini sifirlar.
 */
void Safety_Init(void)
{
    apps_fault_duration_ms = 0U;
}

/**
 * @brief  SCS (Safety Critical Signal) kablo kopmasi (<0.1V) ve kisa devre (>3.2V) kontrolu.
 *         12-bit ADC (0..4095, 3.3V ref) icin:
 *         <0.1V -> raw < 124 (SCS_ADC_MIN_LIMIT)
 *         >3.2V -> raw > 3971 (SCS_ADC_MAX_LIMIT)
 * @param  raw_apps1: APPS1 ham ADC degeri (0-4095)
 * @param  raw_apps2: APPS2 ham ADC degeri (0-4095)
 * @retval true: Her iki sensor guvenli voltaj araliginda, false: Kablo kopmasi / kisa devre
 */
bool Safety_CheckSCSRange(uint16_t raw_apps1, uint16_t raw_apps2)
{
    if ((raw_apps1 < SCS_ADC_MIN_LIMIT) || (raw_apps1 > SCS_ADC_MAX_LIMIT)) {
        return false;
    }

    if ((raw_apps2 < SCS_ADC_MIN_LIMIT) || (raw_apps2 > SCS_ADC_MAX_LIMIT)) {
        return false;
    }

    return true;
}

/**
 * @brief  T11.8 Plausibility kontrolu (1 ms periyotla cagrilir).
 *         Iki sensor arasindaki fark %10'u gecip 100 ms boyunca surerse hata uretir.
 * @param  apps1_pct: APPS1 gaz yuzdesi (0-100)
 * @param  apps2_pct: APPS2 gaz yuzdesi (0-100)
 * @retval true: Guvenli (Surus izni var), false: APPS Hatasi (Guc kesilmeli)
 */
bool Safety_EvaluateT11_8(uint8_t apps1_pct, uint8_t apps2_pct)
{
    int16_t diff = (int16_t)apps1_pct - (int16_t)apps2_pct;
    if (diff < 0) {
        diff = -diff;
    }

    if (diff > (int16_t)APPS_MAX_DIFF_PCT) {
        if (apps_fault_duration_ms < APPS_FAULT_TIMEOUT_MS) {
            apps_fault_duration_ms++;
        }
        if (apps_fault_duration_ms >= APPS_FAULT_TIMEOUT_MS) {
            return false; // 100 ms doldu, Safe State tetikle
        }
    } else {
        apps_fault_duration_ms = 0U;
    }

    return true;
}

/**
 * @brief  SCS aralik kontrolu ve T11.8 kontrolunu birlikte degerlendirip
 *         telemetri paketi icin 8-bit error_code bitmaski uretir.
 * @param  raw_apps1: APPS1 ham ADC degeri (0-4095)
 * @param  raw_apps2: APPS2 ham ADC degeri (0-4095)
 * @param  apps1_pct: APPS1 gaz yuzdesi (0-100)
 * @param  apps2_pct: APPS2 gaz yuzdesi (0-100)
 * @retval ERR_NONE (0x00), ERR_APPS_PLAUSIBILITY (0x01),
 *         ERR_SCS_OUT_OF_RANGE (0x02) veya ikisi birden (0x03)
 */
uint8_t Safety_GetErrorCode(uint16_t raw_apps1, uint16_t raw_apps2,
                            uint8_t apps1_pct, uint8_t apps2_pct)
{
    uint8_t error_code = ERR_NONE;

    if (!Safety_CheckSCSRange(raw_apps1, raw_apps2)) {
        error_code |= ERR_SCS_OUT_OF_RANGE;   // Bit 1 (0x02)
    }

    if (!Safety_EvaluateT11_8(apps1_pct, apps2_pct)) {
        error_code |= ERR_APPS_PLAUSIBILITY;  // Bit 0 (0x01)
    }

    return error_code;
}
