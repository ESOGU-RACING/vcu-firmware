/**
 * @file    simulation.h
 * @brief   Donanimsiz testler icin sanal arac (hiz, devir, vites, TPS) simulasyon modulu arayuzu.
 */

#ifndef INC_SIMULATION_H_
#define INC_SIMULATION_H_

#include <stdint.h>
#include "app_config.h"

typedef struct {
    uint16_t speed;
    uint16_t rpm;
    uint8_t  tps;
    uint8_t  gear;
} SimVehicleState_t;

/**
 * @brief  Sanal arac durum degiskenlerini baslangic degerlerine sifirlar.
 * @param  state: Simule edilen arac durum yapisi isaretcisi
 */
void Simulation_Init(SimVehicleState_t *state);

/**
 * @brief  Her telemetri periyodunda (50 ms) hiz, vites, RPM ve TPS degerlerini gunceller.
 * @param  state: Guncellenecek arac durum yapisi isaretcisi
 */
void Simulation_Step(SimVehicleState_t *state);

#endif /* INC_SIMULATION_H_ */
