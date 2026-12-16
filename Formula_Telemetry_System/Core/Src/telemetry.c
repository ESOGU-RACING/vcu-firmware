/**
 * @file    telemetry.c
 * @brief   21 baytlik Nextion ICD telemetri paketleme ve Byte 2-16 XOR checksum implementasyonu.
 */

#include "telemetry.h"
#include <stddef.h>
#include <string.h>

_Static_assert(sizeof(TelemetryFrame_t) == TELEMETRY_FRAME_SIZE,
               "TelemetryFrame_t must be exactly 21 bytes");

TelemetryFrame_t tx_telemetry;
uint8_t tx_raw_buf[TELEMETRY_FRAME_SIZE];
static uint8_t heartbeat_cnt = 0U;

/**
 * @brief  Telemetri paket yapisi, DMA gonderim tamponu ve heartbeat sayacini sifirlar.
 */
void Telemetry_Init(void)
{
    memset(&tx_telemetry, 0, sizeof(TelemetryFrame_t));
    memset(tx_raw_buf, 0, sizeof(tx_raw_buf));
    heartbeat_cnt = 0U;
}

/**
 * @brief  21 baytlik ICD paketinde Byte 2..16 arasinin XOR checksum degerini hesaplar.
 * @param  frame: Checksum hesaplanacak paket isaretcisi
 * @retval Hesaplanan 8-bit XOR checksum degeri (frame NULL ise 0)
 */
uint8_t Telemetry_CalculateChecksum(const TelemetryFrame_t *frame)
{
    if (frame == NULL) {
        return 0U;
    }

    const uint8_t *ptr = (const uint8_t *)frame;
    uint8_t xor_val = 0U;
    for (uint8_t i = 2U; i <= 16U; i++) {
        xor_val ^= ptr[i];
    }
    return xor_val;
}

/**
 * @brief  21 baytlik Nextion ICD telemetri paketini doldurur, XOR checksum ekler
 *         ve DMA gonderimi icin tx_raw_buf tamponuna kopyalar.
 * @note   tx_telemetry.error_code alani 1 ms emniyet kesmesi tarafindan guncellendigi
 *         icin bu fonksiyon icinde sifirlanmaz.
 * @param  rpm:   Motor devri (Big-Endian olarak paketlenir)
 * @param  speed: Arac hizi (km/h)
 * @param  gear:  Vites bilgisi (0: Bos, 1-6)
 * @param  tps:   Gaz pedali yuzdesi (0-100)
 */
void Telemetry_PrepareFrame(uint16_t rpm, uint8_t speed, uint8_t gear, uint8_t tps)
{
    tx_telemetry.header1 = TELEMETRY_HEADER_1;
    tx_telemetry.header2 = TELEMETRY_HEADER_2;

    // Big-Endian RPM donusumu (Byte 2: MSB, Byte 3: LSB)
    tx_telemetry.rpm            = (uint16_t)(((rpm >> 8) & 0xFFU) | ((rpm & 0xFFU) << 8));
    tx_telemetry.speed          = speed;
    tx_telemetry.coolant_temp   = 85U;
    tx_telemetry.oil_temp       = 90U;
    tx_telemetry.bat_voltage    = 1240U; // 12.40V
    tx_telemetry.gear           = gear;
    tx_telemetry.soc            = 85U;
    tx_telemetry.inverter_temp  = 48U;
    tx_telemetry.tps            = tps;
    tx_telemetry.brake_pressure = 0U;
    tx_telemetry.heartbeat      = heartbeat_cnt++;

    tx_telemetry.stop_byte1 = TELEMETRY_STOP_BYTE;
    tx_telemetry.stop_byte2 = TELEMETRY_STOP_BYTE;
    tx_telemetry.stop_byte3 = TELEMETRY_STOP_BYTE;

    tx_telemetry.checksum = Telemetry_CalculateChecksum(&tx_telemetry);

    memcpy(tx_raw_buf, &tx_telemetry, sizeof(TelemetryFrame_t));
}
