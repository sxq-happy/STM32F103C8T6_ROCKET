/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : motor.c
  * @brief          : 电机控制源文件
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

/* Includes ------------------------------------------------------------------*/
#include "motor.h"
#include "math.h"

/* Private includes ----------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
uint32_t Pulse_Cnt = 0;
uint32_t Pulse_exp_Cnt = 0;
uint32_t runFrequency = 3200;
uint8_t moveDone = 0;
int32_t mCurPos = 0;

// 电机控制变量
uint8_t motor_dir = 1;
uint8_t enable_motor = 0;
uint8_t stop_motor = 0;
float qnum = 0;
float degrees = 360.0f;
float v = 0;
int32_t dstFrequency = 3200;

// 非阻塞控制变量
volatile uint8_t motor_running = 0;
uint32_t motor_start_tick = 0;
uint32_t motor_duration_ms = 6500;//时序中总运动时间

// 其他变量
int32_t deltaInc = 20;
uint32_t frequencyValue = 10;

// 限位开关状态管理
volatile uint8_t stop_button_pressed = 0;

/* Private function prototypes -----------------------------------------------*/

/* Private user code ---------------------------------------------------------*/

/**
  * @brief  微秒延时函数
  * @param  nms: 延时时间(微秒)
  * @retval None
  */
void delay_us(uint16_t nms)
{
    uint32_t usCnt = 72;
    while(nms--) 
    {
        usCnt = 72;
        while(usCnt--);
    }
}

/**
  * @brief  绝对值函数
  * @param  value: 输入值
  * @retval 绝对值
  */
uint32_t intAbs(int32_t value)
{
    if(value < 0) return -value;
    return value;
}

/**
  * @brief  电机紧急停止
  * @param  None
  * @retval None
  */
void Motor_Stop(void)
{
    HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_1);
    enable_motor = 0;
    stop_motor = 1;
    qnum = 0;
    v = 0;
    Pulse_Cnt = 0;
    Pulse_exp_Cnt = 0;
}


void Motor_Home(void)
{
    // 停止当前任何电机活动
    Motor_Stop();
    motor_running = 0;

    // 启动归位操作: 0.5圈/秒, 2圈, 逆时针(0x01)
    // 持续时间 = 2圈 / 0.5圈/秒 = 4秒 = 4000毫秒
    Motor_StartNonBlocking(0x01, 0.5f, 2.0f, 4000);
}


/**
  * @brief  电机正常运动
  * @param  None
  * @retval None
  */
void Motor_Move(void)
{
    HAL_GPIO_WritePin(DIR_GPIO_Port, DIR_Pin, motor_dir);
    PWM_Output((uint32_t)(3200 * qnum));
    enable_motor = 0;
    dstFrequency = (int32_t)(3200 * v);
    runFrequency = dstFrequency;
    if(moveDone) 
    {
        moveDone = 0;
    }
    delay_us(1000);
}

/**
  * @brief  非阻塞启动电机
  * @param  dir: 方向
  * @param  speed: 速度
  * @param  rounds: 圈数
  * @param  duration_ms: 持续时间(毫秒)
  * @retval None
  */
void Motor_StartNonBlocking(uint8_t dir, float speed, float rounds, uint32_t duration_ms)
{
    motor_dir = dir;
    v = speed;
    qnum = rounds;
    dstFrequency = (int32_t)(3200 * v);
    enable_motor = 1;
    stop_motor = 0;
    Motor_Move();
    motor_running = 1;
    motor_start_tick = HAL_GetTick();
    motor_duration_ms = duration_ms;
}

/**
  * @brief  PWM输出控制
  * @param  pwm_num: PWM脉冲数
  * @retval None
  */
void PWM_Output(uint32_t pwm_num)
{
    HAL_TIM_Base_Start_IT(&htim2);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
    Pulse_exp_Cnt = pwm_num;
}

/**
  * @brief  动态修改定时器2参数
  * @param  frequency: 频率
  * @retval None
  */
void TIM2_Modify_Param(uint32_t frequency)
{
    uint16_t temp_arr = 1000000/frequency-1; 
    __HAL_TIM_SetAutoreload(&htim2, temp_arr);
    __HAL_TIM_SetCompare(&htim2, TIM_CHANNEL_1, temp_arr>>1);
}

/**
  * @brief  定时器周期中断回调函数
  * @param  htim: 定时器句柄
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if(htim == (&htim2))
    {
        TIM2_Modify_Param(runFrequency);
        Pulse_Cnt++;
        mCurPos = Pulse_Cnt;
        
        if(Pulse_Cnt == Pulse_exp_Cnt)
        {
            HAL_TIM_Base_Stop_IT(&htim2);
            HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_1);
            Pulse_Cnt = 0;
            mCurPos = Pulse_Cnt;
            moveDone = 1;
        }
    }
}

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/ 

