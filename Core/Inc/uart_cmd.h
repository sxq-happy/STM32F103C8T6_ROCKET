/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : uart_cmd.h
  * @brief          : 串口命令处理头文件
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
#ifndef __UART_CMD_H__
#define __UART_CMD_H__

#ifdef __cplusplus
extern "C" {
#endif

/* 包含 ------------------------------------------------------------------*/
#include "main.h"
#include "usart.h"
#include "motor.h"
#include "fm.h"
#include "ignition.h"
#include <string.h>

/* 导出常量 --------------------------------------------------------*/
#define CMD_LEN 10                  // 命令字节长度

/* 命令标识符定义 */
#define CMD_MOTOR_CONTROL   0xAA    // 电机控制命令
#define CMD_VALVE_CONTROL   0xBB    // 电磁阀控制命令
#define CMD_IGNITION        0xCC    // 点火控制命令
#define CMD_MOTOR_STOP      0xDD    // 电机停止命令
#define CMD_EMERGENCY_STOP  0xEE    // 强制停止命令

/* 导出变量 --------------------------------------------------------*/
extern uint8_t rx_buffer[CMD_LEN];       // 接收数据缓冲区
extern volatile uint8_t uart_cmd_flag;   // 串口命令标志位

/* 导出函数原型 ---------------------------------------------*/
void UART_CMD_Init(void);
void UART_CMD_Process(void);
void UART_CMD_ProcessMotor(void);
void UART_CMD_ProcessValve(void);
void UART_CMD_ProcessIgnition(void);
void UART_CMD_ProcessMotorStop(void);
void UART_CMD_ProcessEmergencyStop(void);

#ifdef __cplusplus
}
#endif

#endif /* __UART_CMD_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
