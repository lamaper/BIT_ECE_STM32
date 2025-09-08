//
// Created by lamaper on 2025/9/2.
//

#ifndef __FLASH_H
#define __FLASH_H

#include "stm32f1xx_hal.h"
#include <string.h>

/* 选一个安全的页地址（比如最后一页） */
#define FLASH_PAGE_ADDR 0x0807F800U  // STM32F103VET6 最后 2K 的起始地址

void Flash_Write(uint32_t addr, uint8_t *data, uint16_t len);
void Flash_Read(uint32_t addr, uint8_t *buf, uint16_t len);

#endif /* __FLASH_H */
