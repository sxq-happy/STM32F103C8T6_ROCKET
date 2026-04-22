/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : motor.h
  * @brief          : 电机控制头文件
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
#ifndef __MOTOR_H__
#define __MOTOR_H__

#ifdef __cplusplus
extern "C" {
#endif

/* 包含 ------------------------------------------------------------------*/
#include "main.h"
#include "tim.h"
#include "gpio.h"

/* 导出类型 ------------------------------------------------------------*/

/* 导出常量 --------------------------------------------------------*/
//不需要，统一到fm.h中了
//#define VALVE_CLOSE_COMPARE_VALUE 50   // 关阀门
//#define VALVE_OPEN_COMPARE_VALUE  250  // 开阀门
//#define SPARK_OFF_COMPARE_VALUE   50   // 关火
//#define SPARK_ON_COMPARE_VALUE    250  // 开火

/* 导出宏 ------------------------------------------------------------*/

/* 导出函数原型 ---------------------------------------------*/

// 电机控制函数
void Motor_Stop(void);
void Motor_Move(void);
void Motor_StartNonBlocking(uint8_t dir, float speed, float rounds, uint32_t duration_ms);
void Motor_Home(void);


// PWM控制函数
void PWM_Output(uint32_t pwm_num);
void TIM2_Modify_Param(uint32_t frequency);

// 工具函数
uint32_t intAbs(int32_t value);
void delay_us(uint16_t nms);

// 外部变量声明
extern uint32_t Pulse_Cnt;
extern uint32_t Pulse_exp_Cnt;
extern uint32_t runFrequency;
extern uint8_t moveDone;
extern int32_t mCurPos;

// 电机控制变量
extern uint8_t motor_dir;
extern uint8_t enable_motor;
extern uint8_t stop_motor;
extern float qnum;
extern float degrees;
extern float v;
extern int32_t dstFrequency;

// 非阻塞控制变量
extern volatile uint8_t motor_running;
extern uint32_t motor_start_tick;
extern uint32_t motor_duration_ms;

// 限位开关状态管理
extern volatile uint8_t stop_button_pressed;

#ifdef __cplusplus
}
#endif

#endif /* __MOTOR_H__ */ 
