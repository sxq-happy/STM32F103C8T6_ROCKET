/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : ignition.c
  * @brief          : 点火控制源文件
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
#include "ignition.h"

/* Private includes ----------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
static DelayManager_t ignition_delay;              // 点火延时管理器
static uint8_t ignition_process_active = 0;        // 点火过程激活标志

/* Private function prototypes -----------------------------------------------*/

/* Private user code ---------------------------------------------------------*/

/**
 * @brief  点火过程非阻塞处理函数
 * @param  None
 * @retval None
 */
void Ignition_Process(void)
{
    // 检查是否有正在进行的点火延时
    if (ignition_process_active)
    {
        if (Delay_IsFinished(&ignition_delay))
        {
            ignition_process_active = 0;
            // 这里可以添加延时完成后的操作
        }
    }
}

/**
 * @brief  点火控制主函数
 * @param  ignition_cmd: 点火命令
 * @retval None
 */
void Ignition_Control(uint8_t ignition_cmd)
{
    switch (ignition_cmd)
    {
        case IGNITION_CMD_EXTINGUISH:       // 关火
            Ignition_Extinguish();
            break;
            
        case IGNITION_CMD_IGNITE:           // 点火
            Ignition_Ignite();
            break;
            
        case IGNITION_CMD_EMERGENCY:        // 避险模式
            Ignition_Emergency();
            break;
            
        case IGNITION_CMD_CONTINUOUS:       // 持续点火
            Ignition_Continuous();
            break;
            
        case IGNITION_CMD_INTERMITTENT:     // 间断点火
            Ignition_Intermittent();
            break;
            
        default:
            // 无效命令
            break;
    }
}

/**
 * @brief  关火操作
 * @param  None
 * @retval None
 */
void Ignition_Extinguish(void)
{
    // 关闭火花塞
    Valve_Control(SPARK_PLUG, 0x00);
}

/**
 * @brief  点火操作
 * @param  None
 * @retval None
 */
void Ignition_Ignite(void)
{
    // 打开火花塞
    Valve_Control(SPARK_PLUG, 0x01);
}

/**
 * @brief  避险模式（紧急安全关闭）
 * @param  None
 * @retval None
 */
void Ignition_Emergency(void)
{
    // 按优先级顺序分批紧急关闭所有系统，避免同时控制太多PWM
    
    // 第一批：最高优先级安全控制（0ms）
    Valve_Control(SPARK_PLUG, 0x00);                   // 1. 关闭火花塞
    Motor_Stop();                                       // 2. 电机乙醇供给系统关闭
    HAL_Delay(5);  // 短延时确保安全
    
    // 第二批：灭火系统启动（5ms）
    Valve_Control(FIRE_EXTINGUISH_VALVE, 0x01);        // 3. 灭火通断阀开启
    HAL_Delay(5);  // 短延时
    
    // 第三批：燃烧室燃料切断（10ms）
    Valve_Control(CHAMBER_ETHANOL_VALVE, 0x00);        // 4. 燃烧室乙醇通断阀关闭
    Valve_Control(CHAMBER_OXYGEN_VALVE, 0x00);         // 5. 燃烧室氧气通断阀关闭
    HAL_Delay(5);  // 短延时
    
    // 第四批：供液系统关闭（15ms）
    Valve_Control(LIQUID_SUPPLY_VALVE, 0x00);          // 6. 供液通断阀关闭
    HAL_Delay(5);  // 短延时
    
    // 第五批：小火炬系统关闭（20ms）
    Valve_Control(SMALL_TORCH_ETHANOL_VALVE, 0x00);    // 7. 小火炬乙醇通断阀关闭
    Valve_Control(SMALL_TORCH_OXYGEN_VALVE, 0x00);     // 8. 小火炬氧气通断阀关闭
}

/**
 * @brief  灭火控制（分批控制避免冲突）
 * @param  None
 * @retval None
 */
void Ignition_FireSuppression(void)
{
    // 第一批：立即关闭关键安全阀门
    Valve_Control(SPARK_PLUG, 0x00);                   // 关闭火花塞
    Valve_Control(OXYGEN_PRE_VALVE, 0x00);             // 关闭氧气预通阀
    Motor_Stop();                                       // 关闭电机乙醇供给系统
    HAL_Delay(10);  // 短延时
    
    // 第二批：关闭燃烧室相关阀门
    Valve_Control(CHAMBER_ETHANOL_VALVE, 0x00);        // 关闭燃烧室乙醇通断阀
    Valve_Control(CHAMBER_OXYGEN_VALVE, 0x00);         // 关闭燃烧室氧气通断阀
    HAL_Delay(10);  // 短延时
    
    // 第三批：关闭供液和小火炬相关阀门
    Valve_Control(LIQUID_SUPPLY_VALVE, 0x00);          // 关闭供液通断阀
    Valve_Control(SMALL_TORCH_ETHANOL_VALVE, 0x00);    // 关闭小火炬乙醇通断阀
    HAL_Delay(10);  // 短延时
    
    // 第四批：关闭小火炬氧气阀并开启灭火
    Valve_Control(SMALL_TORCH_OXYGEN_VALVE, 0x00);     // 关闭小火炬氧气通断阀
    HAL_Delay(20);  // 稍长延时确保所有阀门关闭
    
    // 最后：开启灭火通断阀
    Valve_Control(FIRE_EXTINGUISH_VALVE, 0x01);        // 开启灭火通断阀
}

/**
 * @brief  同步点火序列（燃烧自持工况）
 * @param  None
 * @retval None
 */
void Ignition_Continuous(void)
{
    // -2s：打开小火炬乙醇通断阀；打开乙醇供给系统；打开小火炬氧气通断阀
    Valve_Control(SMALL_TORCH_ETHANOL_VALVE, 0x01);    // 小火炬乙醇通断阀
    Motor_StartNonBlocking(0x01, 0.3f, 0.9f, 3000);   // 乙醇供给系统：0.3r/s，转3秒，共0.9圈
    Valve_Control(SMALL_TORCH_OXYGEN_VALVE, 0x01);     // 小火炬氧气通断阀
    HAL_Delay(1000);  // 延时1秒到-1s
    
    // -1s：打开供液通断阀；打开燃烧室乙醇通断阀；打开燃烧室氧气通断阀
    Valve_Control(LIQUID_SUPPLY_VALVE, 0x01);          // 供液通断阀
    Valve_Control(CHAMBER_ETHANOL_VALVE, 0x01);        // 燃烧室乙醇通断阀
    Valve_Control(CHAMBER_OXYGEN_VALVE, 0x01);         // 燃烧室氧气通断阀
    HAL_Delay(1000);  // 延时1秒到0s
    
    // 0s：火花塞点火
    Valve_Control(SPARK_PLUG, 0x01);                   // 开启火花塞
    HAL_Delay(1000);  // 延时1秒到1s
    
    // 1s：关闭火花塞；关闭电机乙醇供给系统；关闭小火炬乙醇通断阀；关闭小火炬氧气通断阀
    Valve_Control(SPARK_PLUG, 0x00);                   // 关闭火花塞
    Motor_Stop();                                       // 关闭电机乙醇供给系统
    Valve_Control(SMALL_TORCH_ETHANOL_VALVE, 0x00);    // 关闭小火炬乙醇通断阀
    Valve_Control(SMALL_TORCH_OXYGEN_VALVE, 0x00);     // 关闭小火炬氧气通断阀
    HAL_Delay(4000);  // 延时4秒到5s
    
    // 5s：关闭燃烧室乙醇通断阀；关闭供液通断阀；关闭燃烧室氧气通断阀；打开灭火通断阀
    Valve_Control(CHAMBER_ETHANOL_VALVE, 0x00);        // 关闭燃烧室乙醇通断阀
    Valve_Control(LIQUID_SUPPLY_VALVE, 0x00);          // 关闭供液通断阀
    Valve_Control(CHAMBER_OXYGEN_VALVE, 0x00);         // 关闭燃烧室氧气通断阀
    Valve_Control(FIRE_EXTINGUISH_VALVE, 0x01);        // 打开灭火通断阀
    HAL_Delay(11000); // 延时11秒到16s
    
    // 16s：关闭灭火通断阀；打开燃烧室氧气通断阀；打开小火炬氧气通断阀；氧气泄压；关闭质量流量控制器电源；检查燃烧情况（实验结束）
    Valve_Control(FIRE_EXTINGUISH_VALVE, 0x00);        // 关闭灭火通断阀

}

/**
 * @brief  分段点火序列（燃烧自持工况）
 * @param  None
 * @retval None
 */
void Ignition_Intermittent(void)
{
    // -2s：打开小火炬乙醇通断阀；打开乙醇供给系统；打开小火炬氧气通断阀
    Valve_Control(SMALL_TORCH_ETHANOL_VALVE, 0x01);    // 小火炬乙醇通断阀
    Motor_StartNonBlocking(0x01, 0.3f, 1.2f, 4000);   // 乙醇供给系统：0.3r/s，转4秒，共1.2圈
    Valve_Control(SMALL_TORCH_OXYGEN_VALVE, 0x01);     // 小火炬氧气通断阀
    HAL_Delay(2000);  // 延时2秒到0s
    
    // 0s：火花塞点火
    Valve_Control(SPARK_PLUG, 0x01);                   // 开启火花塞
    HAL_Delay(1000);  // 延时1秒到1s
    
    // 1s：打开供液通断阀；打开燃烧室乙醇通断阀；打开燃烧室氧气通断阀
    Valve_Control(LIQUID_SUPPLY_VALVE, 0x01);          // 供液通断阀
    Valve_Control(CHAMBER_ETHANOL_VALVE, 0x01);        // 燃烧室乙醇通断阀
    Valve_Control(CHAMBER_OXYGEN_VALVE, 0x01);         // 燃烧室氧气通断阀
    HAL_Delay(1000);  // 延时1秒到2s
    
    // 2s：关闭火花塞；关闭电机乙醇供给系统；关闭小火炬乙醇通断阀；关闭小火炬氧气通断阀
    Valve_Control(SPARK_PLUG, 0x00);                   // 关闭火花塞
    Motor_Stop();                                       // 关闭电机乙醇供给系统
    Valve_Control(SMALL_TORCH_ETHANOL_VALVE, 0x00);    // 关闭小火炬乙醇通断阀
    Valve_Control(SMALL_TORCH_OXYGEN_VALVE, 0x00);     // 关闭小火炬氧气通断阀
    HAL_Delay(4000);  // 延时4秒到6s
    
    // 6s：关闭燃烧室乙醇通断阀；关闭供液通断阀；关闭燃烧室氧气通断阀；打开灭火通断阀
    Valve_Control(CHAMBER_ETHANOL_VALVE, 0x00);        // 关闭燃烧室乙醇通断阀
    Valve_Control(LIQUID_SUPPLY_VALVE, 0x00);          // 关闭供液通断阀
    Valve_Control(CHAMBER_OXYGEN_VALVE, 0x00);         // 关闭燃烧室氧气通断阀
    Valve_Control(FIRE_EXTINGUISH_VALVE, 0x01);        // 打开灭火通断阀
    HAL_Delay(10000); // 延时10秒到16s
    
    // 16s：关闭灭火通断阀；打开燃烧室氧气通断阀；打开小火炬氧气通断阀；氧气泄压；关闭质量流量控制器电源；检查燃烧情况（实验结束）
    Valve_Control(FIRE_EXTINGUISH_VALVE, 0x00);        // 关闭灭火通断阀
}

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
