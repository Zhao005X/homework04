#include "w25q64.h"
#include "spi.h"

#define STORE_ADDR   0x000000UL

//交换1字节
uint8_t spi_xfer(uint8_t s)
{
    uint8_t r;
    HAL_SPI_TransmitReceive(&hspi1, &s, &r, 1, 100);
    return r;
}

//初始化
void W25_Init(void)
{
    W25_CS_END();//空闲时片选为高
    HAL_Delay(10);//等芯片上电稳定
}

//读取状态
uint8_t W25_ReadSR1(void)
{
    uint8_t sr;
    W25_CS_ST();
    spi_xfer(0x05);
    sr = spi_xfer(0xFF);//接收状态字节
    W25_CS_END();
    return sr;
}

//使写能
void W25_WriteEnable(void)
{
    W25_CS_ST();
    spi_xfer(0x06);
    W25_CS_END();
}

//等待完成
void W25_WaitBusy(void)
{
    uint32_t t = 0;
    while (W25_ReadSR1() & 0x01) {//等待busy=0
        HAL_Delay(1);
        if (++t >= 500) break;//0.5s超时保护，防止死等
    }
}

//读取地址
uint32_t W25_ReadID(void)
{
    uint32_t id;
    W25_CS_ST();
    spi_xfer(0x9F);
    id = (uint32_t)spi_xfer(0xFF) << 16;//厂商0xEF
    id |= (uint32_t)spi_xfer(0xFF) << 8;//类型0x40
    id |= (uint32_t)spi_xfer(0xFF);//容量0x17
    W25_CS_END();
    return id;//正常=0xEF4017
}

//读取数据
void W25_Read(uint32_t addr, uint8_t* buf, uint32_t len)
{
    W25_CS_ST();
    spi_xfer(0x03);
    spi_xfer((uint8_t)(addr >> 16));//发送地址，高字节先发
    spi_xfer((uint8_t)(addr >> 8));
    spi_xfer((uint8_t)addr);
    while (len--) {
        *buf++ = spi_xfer(0xFF);
    }
    //每换回1字节，地址自动+1
    W25_CS_END();
}

//擦除
void W25_EraseSector(uint32_t addr)
{
    W25_WriteEnable();
    W25_CS_ST();
    spi_xfer(0x20);
    spi_xfer((uint8_t)(addr >> 16));
    spi_xfer((uint8_t)(addr >> 8));
    spi_xfer((uint8_t)addr);
    W25_CS_END();
    W25_WaitBusy();//阻塞等擦完
}

//写入
void W25_PageProgram(uint32_t addr, const uint8_t* buf, uint16_t len)
{
    if (len == 0 || len > 256) return;//限制一页最多256字节
    if ((addr & 0xFF) + len > 256) len = 256 - (addr & 0xFF); //不允许跨页
    W25_WriteEnable();
    W25_CS_ST();
    spi_xfer(0x02);
    spi_xfer((uint8_t)(addr >> 16));
    spi_xfer((uint8_t)(addr >> 8));
    spi_xfer((uint8_t)addr);
    while (len--) {
        spi_xfer(*buf++);
    }
    W25_CS_END();
    W25_WaitBusy();//等编程完成
}
