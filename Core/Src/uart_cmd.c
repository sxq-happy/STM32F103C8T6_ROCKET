/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : uart_cmd.c
  * @brief          : 串口命令处理源文件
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
#include "uart_cmd.h"

/* Private includes ----------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
uint8_t rx_buffer[CMD_LEN];           // 接收的数据         
volatile uint8_t uart_cmd_flag = 0;   // 串口命令标志位

/* Private function prototypes -----------------------------------------------*/

/* Private user code ---------------------------------------------------------*/

/**
 * @brief 开启串口中断
 * @param  None
 * @retval None
 */
void UART_CMD_Init(void)
{
    // 开启串口中断接收
    HAL_UART_Receive_IT(&huart2, rx_buffer, CMD_LEN);
}

/**
 * @brief  串口命令处理主函数
 * @param  None
 * @retval None
 */
void UART_CMD_Process(void)
{
    if (uart_cmd_flag) 
    {
        uart_cmd_flag = 0;
        
        // 根据命令标识符分发处理
        switch (rx_buffer[0])
        {
            case CMD_EMERGENCY_STOP:    // 强制停止
                UART_CMD_ProcessEmergencyStop();
                break;
                
            case CMD_MOTOR_CONTROL:     // 电机控制
                UART_CMD_ProcessMotor();
                break;
                
            case CMD_VALVE_CONTROL:     // 电磁阀控制
                UART_CMD_ProcessValve();
                break;
                
            case CMD_IGNITION:          // 点火控制
                UART_CMD_ProcessIgnition();
                break;
                
            case CMD_MOTOR_STOP:        // 电机停止
                UART_CMD_ProcessMotorStop();
                break;
                
            default:
                // 未知命令，忽略
                break;
        }
    }
}

/**
 * @brief  处理强制停止命令（灭火控制）
 * @param  None
 * @retval None
 */
void UART_CMD_ProcessEmergencyStop(void)
{
    // 执行完整的灭火控制序列
    Ignition_FireSuppression();
}

/**
 * @brief  处理电机控制命令
 * @param  None
 * @retval None
 */
void UART_CMD_ProcessMotor(void)
{
    uint8_t motor_dir;
    float v, qnum;
    uint32_t estimated_duration;
    
    // 解析电机控制参数
    motor_dir = rx_buffer[1];               // 方向
    memcpy(&v, &rx_buffer[2], 4);          // 速度 (float)
    memcpy(&qnum, &rx_buffer[6], 4);       // 圈数 (float)
    
    // 计算适当的持续时间（根据圈数和速度估算）
    estimated_duration = (uint32_t)(qnum / v * 1000); // 估算时间（毫秒）
    
    // 使用非阻塞方式启动电机
    Motor_StartNonBlocking(motor_dir, v, qnum, estimated_duration);
}

/**
 * @brief  处理电磁阀控制命令
 * @param  None
 * @retval None
 */
void UART_CMD_ProcessValve(void)
{
    uint8_t valve_id = rx_buffer[1];        // 电磁阀ID
    uint8_t valve_state = rx_buffer[2];     // 开关状态 (0x00关闭, 0x01打开)
    Valve_Control(valve_id, valve_state);
}

/**
 * @brief  处理点火控制命令
 * @param  None
 * @retval None
 */
void UART_CMD_ProcessIgnition(void)
{
    uint8_t ignition_cmd = rx_buffer[1];    // 点火命令
    
    Ignition_Control(ignition_cmd);
}

/**
 * @brief  处理电机停止命令
 * @param  None
 * @retval None
 */
void UART_CMD_ProcessMotorStop(void)
{
    // 只停止电机
    Motor_Stop();
}

/**
 * @brief  串口接收完成回调函数
 * @param  huart: 串口句柄
 * @retval None
 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2) 
    {
        uart_cmd_flag = 1;
        HAL_UART_Receive_IT(&huart2, rx_buffer, CMD_LEN);
    }
}
