#ifndef __W25Q64_H
#define __W25Q64_H
#include "main.h"
#include <stdint.h>

//片选PA4，低电平有效
#define W25_CS_ST() HAL_GPIO_WritePin(W25_CS_GPIO_Port, W25_CS_Pin, GPIO_PIN_RESET)//指令开始
#define W25_CS_END() HAL_GPIO_WritePin(W25_CS_GPIO_Port, W25_CS_Pin, GPIO_PIN_SET)//指令结束

void W25_Init(void);//初始化
uint8_t W25_ReadSR1(void);//读取状态
void W25_WriteEnable(void);//使写能
void W25_WaitBusy(void);//等待操作完成
uint32_t W25_ReadID(void);//读取地址
void W25_Read(uint32_t addr, uint8_t* buf, uint32_t len);//读取存储的数据
void W25_EraseSector(uint32_t addr);//擦除
void W25_PageProgram(uint32_t addr, const uint8_t* buf, uint16_t len);//写入

#endif