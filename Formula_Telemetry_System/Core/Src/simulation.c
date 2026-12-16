/**
 * @file    simulation.c
 * @brief   Donanimsiz testler icin sanal arac (hiz, vites, RPM, TPS) simulasyon implementasyonu.
 */

#include "simulation.h"
#include <stddef.h>

/**
 * @brief  Sanal arac durum degiskenlerini baslangic degerlerine sifirlar.
 * @param  state: Simule edilen arac durum yapisi isaretcisi
 */
void Simulation_Init(SimVehicleState_t *state)
{
    if (state == NULL) {
        return;
    }

    state->speed = 0U;
    state->rpm   = 0U;
    state->tps   = 0U;
    state->gear  = 0U;
}

/**
 * @brief  Her telemetri periyodunda (50 ms) hiz, vites, motor devri (RPM) ve TPS uretir.
 *         Hiz 0..SIM_SPEED_MAX-1 araliginda artarak dongusel ilerler (4 ileri vites egrisi).
 * @param  state: Guncellenecek arac durum yapisi isaretcisi
 */
void Simulation_Step(SimVehicleState_t *state)
{
    if (state == NULL) {
        return;
    }

    state->speed++;
    if (state->speed >= SIM_SPEED_MAX) {
        state->speed = 0U;
    }

    if (state->speed == 0U) {
        state->gear = 0U;
        state->rpm  = 0U;
    } else if (state->speed < 30U) {
        state->gear = 1U;
        state->rpm  = (uint16_t)(((uint32_t)state->speed * RPM_MAX) / 29U);
    } else if (state->speed < 60U) {
        state->gear = 2U;
        state->rpm  = RPM_AFTER_SHIFT +
                      (uint16_t)(((uint32_t)(state->speed - 30U) *
                                  (RPM_MAX - RPM_AFTER_SHIFT)) / 29U);
    } else if (state->speed < 90U) {
        state->gear = 3U;
        state->rpm  = RPM_AFTER_SHIFT +
                      (uint16_t)(((uint32_t)(state->speed - 60U) *
                                  (RPM_MAX - RPM_AFTER_SHIFT)) / 29U);
    } else {
        state->gear = 4U;
        state->rpm  = RPM_AFTER_SHIFT +
                      (uint16_t)(((uint32_t)(state->speed - 90U) *
                                  (RPM_MAX - RPM_AFTER_SHIFT)) / 29U);
    }

    state->tps = (uint8_t)(((uint32_t)state->speed * 100U) / SIM_SPEED_MAX);
}
