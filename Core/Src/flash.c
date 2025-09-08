//
// Created by lamaper on 2025/9/2.
//

#include "flash.h"

void Flash_Write(uint32_t addr, uint8_t *data, uint16_t len)
{
    HAL_FLASH_Unlock();

    /* 先擦除页（注意：Flash 必须先擦才能重新写） */
    FLASH_EraseInitTypeDef erase = {0};
    uint32_t pageError = 0;
    erase.TypeErase = FLASH_TYPEERASE_PAGES;
    erase.PageAddress = FLASH_PAGE_ADDR;
    erase.NbPages = 1;
    HAL_FLASHEx_Erase(&erase, &pageError);

    /* 半字写入 */
    for (uint16_t i = 0; i < len; i += 2)
    {
        uint16_t halfword = data[i];
        if (i + 1 < len) halfword |= (data[i+1] << 8);
        HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, addr + i, halfword);
    }

    HAL_FLASH_Lock();
}

void Flash_Read(uint32_t addr, uint8_t *buf, uint16_t len)
{
    for (uint16_t i = 0; i < len; i++)
    {
        buf[i] = *(volatile uint8_t*)(addr + i);
    }
}
