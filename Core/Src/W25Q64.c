#include "main.h"
#include "spi.h"
#include "stm32f103xb.h"
#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_gpio.h"
#include "stm32f1xx_hal_spi.h"
#include <stdint.h>

#define W25Q64_SECTOR_SIZE  4096
#define W25Q64_PAGE_SIZE    256

// 封装 SPI 收发一个字节
uint8_t SPI_TransferByte(uint8_t tx) {
    uint8_t rx;
    HAL_SPI_TransmitReceive(&hspi1, &tx, &rx, 1, 1000);
    return rx;
}

// 拉低 CS
#define CS_LOW()   HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET)
// 拉高 CS
#define CS_HIGH()  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET)

// 发送写使能 (0x06)，并立即拉高 CS
void Flash_WriteEnable(void) {
    CS_LOW();
    SPI_TransferByte(0x06);
    CS_HIGH();
}

// 读取状态寄存器，返回 BUSY 位 (bit0)
uint8_t Flash_ReadStatus(void) {
    uint8_t status;
    CS_LOW();
    SPI_TransferByte(0x05);
    status = SPI_TransferByte(0xFF); // 任意字节，读取返回
    CS_HIGH();
    return status;
}

// 等待 FLASH 不忙
void Flash_WaitBusy(void) {
    while (Flash_ReadStatus() & 0x01); // 等待 WIP 位清零
}

// 扇区擦除（4KB），addr 必须是扇区对齐的（即低12位为0）
void Flash_EraseSector(uint32_t addr) {
    Flash_WriteEnable();
    CS_LOW();
    SPI_TransferByte(0x20);                // 扇区擦除命令
    SPI_TransferByte((addr >> 16) & 0xFF); // 地址高8位
    SPI_TransferByte((addr >> 8) & 0xFF);  // 中8位
    SPI_TransferByte(addr & 0xFF);         // 低8位
    CS_HIGH();
    Flash_WaitBusy();                       // 等待擦除完成
}

// 页编程，最多写 256 字节，addr 在页内任意
void Flash_WritePage(uint32_t addr, uint8_t *data, uint16_t len) {
    if (len == 0) return;
    Flash_WriteEnable();
    CS_LOW();
    SPI_TransferByte(0x02);                // 页编程命令
    SPI_TransferByte((addr >> 16) & 0xFF);
    SPI_TransferByte((addr >> 8) & 0xFF);
    SPI_TransferByte(addr & 0xFF);
    for (int i = 0; i < len; i++) {
        SPI_TransferByte(data[i]);
    }
    CS_HIGH();
    Flash_WaitBusy();                       // 等待编程完成
}

// 读取数据，任意长度
void Flash_ReadData(uint32_t addr, uint8_t *buf, uint32_t len) {
    CS_LOW();
    SPI_TransferByte(0x03);                // 读数据命令                                  
    SPI_TransferByte((addr >> 16) & 0xFF);
    SPI_TransferByte((addr >> 8) & 0xFF);
    SPI_TransferByte(addr & 0xFF);
    for (int i = 0; i < len; i++) {
        buf[i] = SPI_TransferByte(0xFF);   // 读取时发送 0xFF 以产生时钟
    }
    CS_HIGH();
}