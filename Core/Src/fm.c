/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : fm.c
  * @brief          : µç´Å·§¿ØÖÆÔ´ÎÄ¼þ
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
#include "fm.h"

/* Private includes ----------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private user code ---------------------------------------------------------*/

/**
 * @brief  µç´Å·§¿ØÖÆº¯Êý
 * @param  valve_id: µç´Å·§ID 
 * @param  valve_state: µç´Å·§×´Ì¬ (0x00¹Ø±Õ, 0x01´ò¿ª)
 * @retval None
 */
void Valve_Control(uint8_t valve_id, uint8_t valve_state)
{
    uint32_t compare_value = (valve_state == 0x01) ? VALVE_OPEN_COMPARE_VALUE : VALVE_CLOSE_COMPARE_VALUE;
    
    switch (valve_id)
    {
        case SMALL_TORCH_ETHANOL_VALVE:    // Ð¡»ð¾æÒÒ´¼Í¨¶Ï·§ - PB9, TIM4_CH4
            __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_4, compare_value);
            break;
            
        case SMALL_TORCH_OXYGEN_VALVE:     // Ð¡»ð¾æÑõÆøÍ¨¶Ï·§ - PB8, TIM4_CH3
            __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, compare_value);
            break;
            
        case CHAMBER_ETHANOL_VALVE:        // È¼ÉÕÊÒÒÒ´¼Í¨¶Ï·§ - PB7, TIM4_CH2
            __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, compare_value);
            break;
            
        case CHAMBER_OXYGEN_VALVE:         // È¼ÉÕÊÒÑõÆøÍ¨¶Ï·§ - PB6, TIM4_CH1
            __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, compare_value);
            break;
            
        case LIQUID_SUPPLY_VALVE:          // ¹©ÒºÍ¨¶Ï·§ - PB0, TIM3_CH3
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, compare_value);
            break;
            
        case OXYGEN_PRE_VALVE:             // ÑõÆøÔ¤Í¨·§ - PB1, TIM3_CH4
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, compare_value);
            break;
            
        case FIRE_EXTINGUISH_VALVE:        // ????? - PA6, TIM3_CH1
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, compare_value);
            break;
            
        case SPARK_PLUG:                   // ??? - PA7, TIM3_CH2
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, compare_value);
            break;
            
        default:
            // ??????ID
            break;
    }
}

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
