/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : ignition.h
  * @brief          : 点火控制头文件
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

/* 防止重复包含 -------------------------------------*/
#ifndef __IGNITION_H__
#define __IGNITION_H__

#ifdef __cplusplus
extern "C" {
#endif

/* 包含 ------------------------------------------------------------------*/
#include "main.h"
#include "tim.h"
#include "fm.h"
#include "motor.h"
#include "delay.h"

/* 导出常量 --------------------------------------------------------*/
/* 点火命令定义 */
#define IGNITION_CMD_EXTINGUISH         0x20    // 关火
#define IGNITION_CMD_IGNITE             0x21    // 点火
#define IGNITION_CMD_EMERGENCY          0x22    // 避险模式
#define IGNITION_CMD_CONTINUOUS         0x24    // 同步点火
#define IGNITION_CMD_INTERMITTENT       0x25    // 分段点火

/* 间断点火参数 */
#define INTERMITTENT_CYCLE_COUNT        4       // 间断点火循环次数

/* 乙醇电机参数 */
#define ETHANOL_MOTOR_DIRECTION         0x01    // 乙醇电机方向
#define ETHANOL_MOTOR_SPEED             0.2f    // 乙醇电机速度
#define ETHANOL_MOTOR_ROUNDS            1.3f    // 乙醇电机圈数

/* 导出函数原型 ---------------------------------------------*/
void Ignition_Control(uint8_t ignition_cmd);
void Ignition_Process(void);
void Ignition_Extinguish(void);
void Ignition_Ignite(void);
void Ignition_Emergency(void);
void Ignition_FireSuppression(void);
void Ignition_Continuous(void);
void Ignition_Intermittent(void);

#ifdef __cplusplus
}
#endif

#endif /* __IGNITION_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
