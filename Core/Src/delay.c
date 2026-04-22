/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : delay.c
  * @brief          : 非阻塞延时管理源文件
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
#include "delay.h"

/* Private includes ----------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private user code ---------------------------------------------------------*/

/**
 * @brief  启动非阻塞延时
 * @param  delay_mgr: 延时管理器指针
 * @param  delay_ms: 延时时间(毫秒)
 * @retval None
 */
void Delay_Start(DelayManager_t *delay_mgr, uint32_t delay_ms)
{
    if (delay_mgr == NULL) return;
    
    delay_mgr->start_tick = HAL_GetTick();
    delay_mgr->delay_ms = delay_ms;
    delay_mgr->status = DELAY_RUNNING;
}

/**
 * @brief  检查延时状态
 * @param  delay_mgr: 延时管理器指针
 * @retval DelayStatus_t: 延时状态
 */
DelayStatus_t Delay_Check(DelayManager_t *delay_mgr)
{
    if (delay_mgr == NULL) return DELAY_IDLE;
    
    if (delay_mgr->status == DELAY_RUNNING)
    {
        uint32_t elapsed_time = HAL_GetTick() - delay_mgr->start_tick;
        
        if (elapsed_time >= delay_mgr->delay_ms)
        {
            delay_mgr->status = DELAY_FINISHED;
        }
    }
    
    return delay_mgr->status;
}

/**
 * @brief  检查延时是否完成
 * @param  delay_mgr: 延时管理器指针
 * @retval uint8_t: 1-延时完成, 0-延时未完成
 */
uint8_t Delay_IsFinished(DelayManager_t *delay_mgr)
{
    return (Delay_Check(delay_mgr) == DELAY_FINISHED) ? 1 : 0;
}

/**
 * @brief  重置延时管理器
 * @param  delay_mgr: 延时管理器指针
 * @retval None
 */
void Delay_Reset(DelayManager_t *delay_mgr)
{
    if (delay_mgr == NULL) return;
    
    delay_mgr->start_tick = 0;
    delay_mgr->delay_ms = 0;
    delay_mgr->status = DELAY_IDLE;
}

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
