/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : fm.h
  * @brief          : 电磁阀控制头文件
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __FM_H__
#define __FM_H__

#ifdef __cplusplus
extern "C" {
#endif

/* 包含 ------------------------------------------------------------------*/
#include "main.h"
#include "tim.h"

/* 阀门开关 --------------------------------------------------------*/
#define VALVE_CLOSE_COMPARE_VALUE 50   // 关阀门
#define VALVE_OPEN_COMPARE_VALUE  250  // 开阀门

/* 电磁阀ID定义 --------------------------------------------------------*/
#define SMALL_TORCH_ETHANOL_VALVE   0x01    // 小火炬乙醇通断阀
#define SMALL_TORCH_OXYGEN_VALVE    0x02    // 小火炬氧气通断阀
#define CHAMBER_ETHANOL_VALVE       0x03    // 燃烧室乙醇通断阀
#define CHAMBER_OXYGEN_VALVE        0x04    // 燃烧室氧气通断阀
#define LIQUID_SUPPLY_VALVE         0x05    // 供液通断阀
#define OXYGEN_PRE_VALVE            0x06    // 氧气预通阀
#define FIRE_EXTINGUISH_VALVE       0x07    // 灭火通断阀
#define SPARK_PLUG                  0x08    // 火花塞

/* 判断函数 ---------------------------------------------*/
void Valve_Control(uint8_t valve_id, uint8_t valve_state);

#ifdef __cplusplus
}
#endif

#endif /* __FM_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
