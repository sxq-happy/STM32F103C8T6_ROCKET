/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : button.c
  * @brief          : 按键检测源文件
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
#include "button.h"

/* Private includes ----------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
static uint8_t stop_pin_last_state = GPIO_PIN_SET;     // 限位开关上一次状态
static DelayManager_t button_debounce_delay;           // 按键消抖延时管理器
static uint8_t debounce_in_progress = 0;               // 消抖进行中标志
static uint8_t system_ready = 0;                       // 系统就绪标志，防止上电误触发

/* Private function prototypes -----------------------------------------------*/

/* Private user code ---------------------------------------------------------*/

/**
 * @brief  按键检测初始化
 * @param  None
 * @retval None
 */
void Button_Init(void)
{
    // 系统启动后等待一段时间，确保限位开关状态稳定
    HAL_Delay(100);  // 等待100ms让系统稳定
    
    // 读取当前限位开关状态作为初始状态
    stop_pin_last_state = HAL_GPIO_ReadPin(Stop_GPIO_Port, Stop_Pin);
    
    // 初始化延时管理器
    Delay_Reset(&button_debounce_delay);
    debounce_in_progress = 0;
    
    // 系统就绪
    system_ready = 1;
}

/**
 * @brief  按键检测处理函数
 * @param  None
 * @retval None
 */
void Button_Process(void)
{
    // 如果系统还没就绪，直接返回
    if (!system_ready)
    {
        return;
    }
    
    // 检测限位开关 (Stop_Pin)
    GPIO_PinState current_stop_state = HAL_GPIO_ReadPin(Stop_GPIO_Port, Stop_Pin);

    // 如果正在消抖过程中
    if (debounce_in_progress)
    {
        // 检查消抖延时是否完成
        if (Delay_IsFinished(&button_debounce_delay))
        {
            // 重新读取状态，确认按键仍然按下
            current_stop_state = HAL_GPIO_ReadPin(Stop_GPIO_Port, Stop_Pin);
            
            // 只有在限位开关确实被按下时才执行动作
            if (current_stop_state == GPIO_PIN_RESET)
            {
                Motor_Home();  // 执行动作
            }
            
            debounce_in_progress = 0;  // 消抖完成
        }
        return;  // 消抖期间不更新状态
    }
    
    // 检测下降沿（按下瞬间）- 只有当状态从高电平变为低电平时才触发
    if (current_stop_state == GPIO_PIN_RESET && stop_pin_last_state == GPIO_PIN_SET) 
    {
        // 启动消抖延时
        Delay_Start(&button_debounce_delay, BUTTON_DEBOUNCE_DELAY);
        debounce_in_progress = 1;
        return;  // 启动消抖后直接返回
    }
    
    // 更新上一次状态
    stop_pin_last_state = current_stop_state;
}

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
