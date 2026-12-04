/**
  ******************************************************************************
  * @file    peripherals.h
  * @brief   Wspolny modul obslugi peryferiow (wyswietlacz, micro SD, zyroskop)
  ******************************************************************************
  */
#ifndef __PERIPHERALS_H
#define __PERIPHERALS_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

/* ===================== Zyroskop (L3GD20, SPI2) ========================== */

/**
 * @brief Odczytuje biezaca predkosc katowa (X/Y/Z) z zyroskopu L3GD20
 *        i wypisuje wynik na USART2 (printf). Inicjalizuje czujnik przy
 *        pierwszym wywolaniu.
 */
void Gyro_ReadAndDisplay(void);

#ifdef __cplusplus
}
#endif

#endif /* __PERIPHERALS_H */
