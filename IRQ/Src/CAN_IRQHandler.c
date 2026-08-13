#include "CAN_IRQHandler.h"
#include "led.h"

uint8_t RxData[8];
CAN_RxHeaderTypeDef RxHeader;
volatile uint8_t Beep_Trigger_1 = 0;
volatile uint8_t LED_State = 0; // 0:关闭, 1:开启

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    // 确保是 CAN1 触发的中断
    if (hcan->Instance == CAN1)
    {
        // 从 FIFO 0 把数据捞出来，存到 RxData 数组里
        if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &RxHeader, RxData) == HAL_OK)
        {
            if (RxHeader.StdId == 0x01020101)
            {
                uint8_t data_0 = RxData[0];
                for (int i = 0; i < 8; i++)
                {
                    if (data_0 & (1 << i)) // 检查第 i 位是否为 1
                    {
                        Beep_Trigger_1++;
                    }
                }

                CAN_TxHeaderTypeDef TxHeader;
                uint32_t TxMailbox;             // 用于记录这次发送用掉了哪个邮箱
                uint8_t TxData[2] = {'O', 'K'}; // 要发送的数据

                TxHeader.StdId = 0;                    // 填入 11位 标
                TxHeader.ExtId = 0x02010101;           // 扩展ID
                TxHeader.IDE = CAN_ID_EXT;             // CAN_ID_EXT)     // 标准帧
                TxHeader.RTR = CAN_RTR_DATA;           // 数据帧
                TxHeader.DLC = 2;                      // 数据长度 (0~8)
                TxHeader.TransmitGlobalTime = DISABLE; // 禁用时间戳

                HAL_CAN_AddTxMessage(&hcan1, &TxHeader, TxData, &TxMailbox);
            }
            else if (RxHeader.StdId == 0x01020201)
            {
                // 1. 根据接收数据设置 LED 状态（0关闭，非0开启）
                LED_State = (RxData[0] != 0) ? 1 : 0;


                CAN_TxHeaderTypeDef TxHeader;
                uint32_t TxMailbox;                 // 用于记录这次发送用掉了哪个邮箱
                uint8_t TxData[3] = {'O', 'K', LED_State}; // 要发送的数据

                TxHeader.StdId = 0;                    // 填入 11位 标
                TxHeader.ExtId = 0x02010201;           // 扩展ID
                TxHeader.IDE = CAN_ID_EXT;             // CAN_ID_EXT)     // 标准帧
                TxHeader.RTR = CAN_RTR_DATA;           // 数据帧
                TxHeader.DLC = 3;                      // 数据长度 (0~8)
                TxHeader.TransmitGlobalTime = DISABLE; // 禁用时间戳

                HAL_CAN_AddTxMessage(&hcan1, &TxHeader, TxData, &TxMailbox);
            }
        }
    }
    else if (hcan->Instance == CAN2)
    {

        if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &RxHeader, RxData) == HAL_OK)
        {
            // 处理 CAN2 的消息...
        }
    }
}
