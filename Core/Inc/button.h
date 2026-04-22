/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : button.h
  * @brief          : 按键检测头文件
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
#ifndef __BUTTON_H__
#define __BUTTON_H__

#ifdef __cplusplus
extern "C" {
#endif

/* 包含 ------------------------------------------------------------------*/
#include "main.h"
#include "gpio.h"
#include "motor.h"
#include "delay.h"

/* 导出常量 --------------------------------------------------------*/
#define BUTTON_DEBOUNCE_DELAY   10      // 按键消抖延时时间(ms)

/* 导出函数原型 ---------------------------------------------*/
void Button_Init(void);
void Button_Process(void);

#ifdef __cplusplus
}
#endif

#endif /* __BUTTON_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
