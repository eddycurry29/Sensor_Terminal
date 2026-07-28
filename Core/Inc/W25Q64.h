#ifndef _W25Q64_H__
#define _W25Q64_H__

uint8_t SPI_TransferByte(uint8_t tx);
void Flash_WriteEnable(void);
int8_t Flash_ReadStatus(void);
void Flash_WaitBusy(void);
void Flash_EraseSector(uint32_t addr);
void Flash_WritePage(uint32_t addr, uint8_t *data, uint16_t len);
void Flash_ReadData(uint32_t addr, uint8_t *buf, uint32_t len);
void Flash_ReadData(uint32_t addr, uint8_t *buf, uint32_t len);

#endif
