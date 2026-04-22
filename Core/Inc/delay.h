/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : delay.h
  * @brief          : 非阻塞延时管理头文件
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
#ifndef __DELAY_H__
#define __DELAY_H__

#ifdef __cplusplus
extern "C" {
#endif

/* 包含 ------------------------------------------------------------------*/
#include "main.h"

/* 导出常量 --------------------------------------------------------*/

/* 延时状态定义 */
typedef enum
{
    DELAY_IDLE = 0,      // 空闲状态
    DELAY_RUNNING,       // 延时进行中
    DELAY_FINISHED       // 延时完成
} DelayStatus_t;

/* 延时管理结构体 */
typedef struct
{
    uint32_t start_tick;     // 开始时间戳
    uint32_t delay_ms;       // 延时时间(毫秒)
    DelayStatus_t status;    // 延时状态
} DelayManager_t;

/* 导出函数原型 ---------------------------------------------*/
void Delay_Start(DelayManager_t *delay_mgr, uint32_t delay_ms);
DelayStatus_t Delay_Check(DelayManager_t *delay_mgr);
uint8_t Delay_IsFinished(DelayManager_t *delay_mgr);
void Delay_Reset(DelayManager_t *delay_mgr);

#ifdef __cplusplus
}
#endif

#endif /* __DELAY_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
