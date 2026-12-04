/**
  ******************************************************************************
  * @file    peripherals.c
  * @brief   Wspolny modul obslugi peryferiow (wyswietlacz, micro SD, zyroskop)
  ******************************************************************************
  */

#include "peripherals.h"
#include "spi.h"
#include <stdio.h>
#include <stdbool.h>

/* ===================== Zyroskop (L3GD20, SPI2) ========================== */

/* Adresy rejestrow L3GD20 */
#define L3GD20_REG_WHO_AM_I     0x0F
#define L3GD20_REG_CTRL_REG1    0x20
#define L3GD20_REG_CTRL_REG4    0x23
#define L3GD20_REG_OUT_X_L      0x28

/* Oczekiwane wartosci WHO_AM_I: L3GD20 = 0xD4, L3GD20H = 0xD7 */
#define L3GD20_WHO_AM_I_VALUE   0xD4
#define L3GD20_H_WHO_AM_I_VALUE 0xD7

/* Bity adresu w ramce SPI */
#define L3GD20_READ_BIT         0x80
#define L3GD20_AUTOINCR_BIT     0x40

/* Czulosc dla zakresu +-250 dps: 8.75 mdps/LSB */
#define L3GD20_SENSITIVITY_250DPS 0.00875f

static bool gyro_initialized = false;

static void L3GD20_CS(GPIO_PinState state)
{
  HAL_GPIO_WritePin(GYRO_CS_GPIO_Port, GYRO_CS_Pin, state);
}

static uint8_t L3GD20_ReadReg(uint8_t reg)
{
  uint8_t tx[2] = { (uint8_t)(reg | L3GD20_READ_BIT), 0xFF };
  uint8_t rx[2] = { 0 };

  L3GD20_CS(GPIO_PIN_RESET);
  HAL_SPI_TransmitReceive(&hspi2, tx, rx, 2, HAL_MAX_DELAY);
  L3GD20_CS(GPIO_PIN_SET);

  return rx[1];
}

static void L3GD20_WriteReg(uint8_t reg, uint8_t value)
{
  uint8_t tx[2] = { (uint8_t)(reg & 0x7F), value };
  uint8_t rx[2] = { 0 };

  L3GD20_CS(GPIO_PIN_RESET);
  HAL_SPI_TransmitReceive(&hspi2, tx, rx, 2, HAL_MAX_DELAY);
  L3GD20_CS(GPIO_PIN_SET);
}

static void L3GD20_ReadXYZRaw(int16_t raw[3])
{
  uint8_t tx[7] = { 0 };
  uint8_t rx[7] = { 0 };

  tx[0] = L3GD20_REG_OUT_X_L | L3GD20_READ_BIT | L3GD20_AUTOINCR_BIT;

  L3GD20_CS(GPIO_PIN_RESET);
  HAL_SPI_TransmitReceive(&hspi2, tx, rx, 7, HAL_MAX_DELAY);
  L3GD20_CS(GPIO_PIN_SET);

  raw[0] = (int16_t)((rx[2] << 8) | rx[1]); /* X */
  raw[1] = (int16_t)((rx[4] << 8) | rx[3]); /* Y */
  raw[2] = (int16_t)((rx[6] << 8) | rx[5]); /* Z */
}

static void L3GD20_Init(void)
{
  uint8_t who = L3GD20_ReadReg(L3GD20_REG_WHO_AM_I);

  if (who != L3GD20_WHO_AM_I_VALUE && who != L3GD20_H_WHO_AM_I_VALUE)
  {
    printf("Gyro: nieoczekiwany WHO_AM_I=0x%02X (oczekiwano 0xD4/0xD7)\r\n", who);
  }

  /* CTRL_REG1: power-up, wlaczenie osi X/Y/Z, ODR 95Hz / BW 12.5Hz */
  L3GD20_WriteReg(L3GD20_REG_CTRL_REG1, 0x0F);
  /* CTRL_REG4: zakres +-250 dps, interfejs 4-wire SPI */
  L3GD20_WriteReg(L3GD20_REG_CTRL_REG4, 0x00);

  gyro_initialized = true;
}

void Gyro_ReadAndDisplay(void)
{
  int16_t raw[3];
  float x, y, z;

  if (!gyro_initialized)
  {
    L3GD20_Init();
  }

  L3GD20_ReadXYZRaw(raw);

  x = raw[0] * L3GD20_SENSITIVITY_250DPS;
  y = raw[1] * L3GD20_SENSITIVITY_250DPS;
  z = raw[2] * L3GD20_SENSITIVITY_250DPS;

  printf("Gyro X=%.2f Y=%.2f Z=%.2f dps\r\n", x, y, z);
}
