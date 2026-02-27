/*
 * SPDX-License-Identifier: MIT
 *
 * Copyright (C) 2013-2024 OpenMV, LLC.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 *
 * OpenMV4板配置和引脚定义
 * 本文件定义了OpenMV4开发板的硬件配置参数，包括内存映射、时钟配置、外设引脚定义等
 */
#ifndef __OMV_BOARDCONFIG_H__
#define __OMV_BOARDCONFIG_H__

// ==================== 架构信息 ====================
// 板架构信息（最大33个字符）
#define OMV_BOARD_ARCH                        "OMV4 H7 1024" // OpenMV4 H7型号，1MB Flash
#define OMV_BOARD_TYPE                        "H7"          // STM32H7系列
#define OMV_BOARD_UID_ADDR                    0x1FF1E800    // 唯一ID存储地址
#define OMV_BOARD_UID_SIZE                    3             // 唯一ID大小（以字为单位）
#define OMV_BOARD_UID_OFFSET                  4             // 多字UID的字节偏移量

// MicroPython FIR（有限脉冲响应滤波器）模块配置
#define MICROPY_PY_FIR              (0)  // 0=禁用FIR模块，1=启用

// ==================== JPEG编码配置 ====================
#define OMV_JPEG_CODEC_ENABLE                 (1)            // 1=启用JPEG编解码器
#define OMV_JPEG_QUALITY_LOW                  (50)           // JPEG低质量（压缩率高）
#define OMV_JPEG_QUALITY_HIGH                 (90)           // JPEG高质量（压缩率低）
#define OMV_JPEG_QUALITY_THRESHOLD            (240 * 280 * 2)//(320 * 240 * 2) // 根据图像大小自动选择质量等级的阈值（字节）

// ==================== GPU配置 ====================
#define OMV_GPU_ENABLE                        (1)            // 1=启用GPU（用于图像处理加速）

// ==================== CSI摄像头驱动器配置 ====================
// 支持的摄像头型号配置，1=启用，0=禁用
#define OMV_OV2640_ENABLE                     (1)            // 启用OV2640摄像头（200万像素）
#define OMV_OV5640_ENABLE                     (1)            // 启用OV5640摄像头（500万像素）
#define OMV_OV5640_AF_ENABLE                  (0)            // 启用OV5640自动对焦功能
#define OMV_OV5640_PLL_CTRL2                  (0x54)         // OV5640 PLL控制器2寄存器配置
#define OMV_OV5640_PLL_CTRL3                  (0x13)         // OV5640 PLL控制器3寄存器配置

#define OMV_OV7725_ENABLE                     (1)            // 启用OV7725摄像头（30万像素）
#define OMV_OV7725_PLL_CONFIG                 (0x41)         // OV7725 PLL配置（x4倍频）
#define OMV_OV7725_BANDING                    (0x7F)          // OV7725频带设置

// 以下摄像头默认禁用（根据需要可启用）
#define OMV_OV9650_ENABLE                     (0)            // OV9650摄像头
#define OMV_MT9M114_ENABLE                    (0)            // MT9M114摄像头
#define OMV_MT9V0XX_ENABLE                    (0)            // MT9V0XX系列摄像头
#define OMV_LEPTON_ENABLE                     (0)            // Lepton热成像摄像头
#define OMV_PAG7920_ENABLE                    (0)            // PAG7920摄像头
#define OMV_PAJ6100_ENABLE                    (0)            // PAJ6100摄像头
#define OMV_PAJ6100_GLITCH_RECONFIG           (0)            // PAJ6100故障重配置
#define OMV_FROGEYE2020_ENABLE                (0)            // FROGEYE2020摄像头

// ==================== 红外热成像（FIR）驱动器配置 ====================
#define OMV_FIR_MLX90621_ENABLE               (0)            // MLX90621（16x4像素）
#define OMV_FIR_MLX90640_ENABLE               (0)            // MLX90640（32x24像素）
#define OMV_FIR_MLX90641_ENABLE               (0)            // MLX90641（32x24像素）
#define OMV_FIR_AMG8833_ENABLE                (0)            // AMG8833（8x8像素）

// ==================== 内存管理配置 ====================
#define OMV_UMM_BLOCK_SIZE                    16             // UMM内存堆块大小（字节）

// ==================== USB配置 ====================
#define OMV_USB_IRQN                          (OTG_FS_IRQn) // USB OTG FS中断号

// ==================== OpenMV协议配置 ====================
#define OMV_PROTOCOL_MAX_BUFFER_SIZE          (512)          // 协议最大缓冲区大小
#define OMV_PROTOCOL_HW_CAPS                  OMV_PROTOCOL_HW_CAPS_MAKE(HAS_JPEG, HAS_CRC, HAS_SD) // 硬件能力标志（支持JPEG、CRC校验、SD卡）

// ==================== PLL时钟配置 ====================
// PLL1配置：480MHz/48MHz，用于USB、SDMMC和FDCAN
#define OMV_OSC_PLL1M                         (3)            // PLL1预分频系数（M）
#define OMV_OSC_PLL1N                          (120)         // PLL1倍频系数（N），480MHz = 12MHz * 120/3/2
//#define OMV_OSC_PLL1N                          (240)         // PLL1倍频系数（N），原值240（960MHz）
#define OMV_OSC_PLL1P                         (2)            // PLL1 P输出分频
#define OMV_OSC_PLL1Q                         (20)           // PLL1 Q输出分频（48MHz = 480MHz/20/2，用于USB）
#define OMV_OSC_PLL1R                         (2)            // PLL1 R输出分频
#define OMV_OSC_PLL1VCI                       (RCC_PLL1VCIRANGE_2) // PLL1 VCO输入电压范围
#define OMV_OSC_PLL1VCO                       (RCC_PLL1VCOWIDE)    // PLL1 VCO输出范围（宽范围）
#define OMV_OSC_PLL1FRAC                      (0)            // PLL1小数分频（禁用）

// PLL2配置：200MHz，用于FMC（外部存储器控制器）和QSPI（四路SPI）
#define OMV_OSC_PLL2M                         (3)            // PLL2预分频系数（M）
#define OMV_OSC_PLL2N                         (50)           // PLL2倍频系数（N），200MHz = 12MHz * 50/3/2
//#define OMV_OSC_PLL2N                         (100)         // PLL2倍频系数（N），原值100（400MHz）
#define OMV_OSC_PLL2P                         (2)            // PLL2 P输出分频
#define OMV_OSC_PLL2Q                         (2)            // PLL2 Q输出分频
#define OMV_OSC_PLL2R                         (2)            // PLL2 R输出分频
#define OMV_OSC_PLL2VCI                       (RCC_PLL2VCIRANGE_2) // PLL2 VCO输入电压范围
#define OMV_OSC_PLL2VCO                       (RCC_PLL2VCOWIDE)    // PLL2 VCO输出范围（宽范围）
#define OMV_OSC_PLL2FRAC                      (0)            // PLL2小数分频（禁用）

// PLL3配置：160MHz，用于ADC和SPI1/2/3
#define OMV_OSC_PLL3M                         (3)            // PLL3预分频系数（M）
#define OMV_OSC_PLL3N                         (40)           // PLL3倍频系数（N），160MHz = 12MHz * 40/3/2
//#define OMV_OSC_PLL3N                         (80)           // PLL3倍频系数（N），原值80（320MHz）
#define OMV_OSC_PLL3P                         (2)            // PLL3 P输出分频
#define OMV_OSC_PLL3Q                         (2)            // PLL3 Q输出分频
#define OMV_OSC_PLL3R                         (2)            // PLL3 R输出分频
#define OMV_OSC_PLL3VCI                       (RCC_PLL3VCIRANGE_2) // PLL3 VCO输入电压范围
#define OMV_OSC_PLL3VCO                       (RCC_PLL3VCOWIDE)    // PLL3 VCO输出范围（宽范围）
#define OMV_OSC_PLL3FRAC                      (0)            // PLL3小数分频（禁用）

// ==================== 时钟源配置 ====================
#define OMV_OSC_PLL_CLKSOURCE                 RCC_PLLSOURCE_HSE      // PLL时钟源选择（HSE：外部高速晶振）
#define OMV_OSC_USB_CLKSOURCE                 RCC_USBCLKSOURCE_HSI48 // USB时钟源（HSI48：48MHz内部RC振荡器）
#define OMV_OSC_RNG_CLKSOURCE                 RCC_RNGCLKSOURCE_HSI48 // 随机数生成器时钟源
#define OMV_OSC_ADC_CLKSOURCE                 RCC_ADCCLKSOURCE_PLL3  // ADC时钟源（PLL3）
#define OMV_OSC_SPI123_CLKSOURCE              RCC_SPI123CLKSOURCE_PLL3 // SPI1/2/3时钟源（PLL3）

// ==================== 振荡器状态配置 ====================
#define OMV_OSC_HSE_STATE                     (RCC_HSE_ON)   // HSE（外部高速晶振）状态：开启
#define OMV_OSC_HSI48_STATE                   (RCC_HSI48_ON) // HSI48（48MHz内部RC振荡器）状态：开启

// ==================== Flash配置 ====================
#define OMV_FLASH_LATENCY                     (FLASH_LATENCY_2) // Flash延迟周期（2个周期，适配120MHz系统时钟）

// ==================== 电源供应配置 ====================
#define OMV_PWR_SUPPLY                        (PWR_LDO_SUPPLY) // 电源供应模式（LDO：低压差线性稳压器）

// ==================== 链接脚本常量（参见链接脚本模板stm32.ld.S） ====================
// 注意：fb_alloc是基于帧缓冲区的栈式动态内存分配
// 最大可用fb_alloc内存 = FB_ALLOC_SIZE + FB_SIZE - (图像宽度*图像高度*每像素字节数)
#define OMV_MAIN_MEMORY                       SRAM1          // 主内存：存放数据段（Data）和BSS段（全局/静态变量）
#define OMV_FFS_MEMORY                        DTCM           // Flash文件系统缓存内存
#define OMV_STACK_MEMORY                      ITCM           // 栈内存
//#define OMV_STACK_MEMORY                      DTCM           // 栈内存（备用配置）

#define OMV_STACK_SIZE                        (64K)          // 栈大小：64KB
#define OMV_FB_MEMORY                         SRAM0          // 帧缓冲区和fb_alloc内存
#define OMV_FB_SIZE                           (400K)         // 帧缓冲区大小：包含头部+VGA/灰度图像数据
//#define OMV_FB_SIZE                           (128K)         // 帧缓冲区大小（备用配置：128KB）
#define OMV_FB_ALLOC_SIZE                     (80K)          // fb_alloc最小分配大小
//#define OMV_FB_ALLOC_SIZE                     (16K)          // fb_alloc最小分配大小（备用配置：16KB）
#define OMV_SB_MEMORY                         SRAM0          // 流缓冲区内存
#define OMV_SB_SIZE                           (32K)          // 流缓冲区大小
#define OMV_DMA_MEMORY                        SRAM2          // 通用DMA缓冲区内存
#define OMV_GC_BLOCK0_MEMORY                  SRAM4          // GC（垃圾回收）主块
#define OMV_GC_BLOCK0_SIZE                    (64K)          // GC块0大小
#define OMV_GC_BLOCK1_MEMORY                  SRAM1          // GC额外块0
#define OMV_GC_BLOCK1_SIZE                    (267K)         // GC块1大小
#define OMV_MSC_BUF_SIZE                      (2K)           // USB MSC（大容量存储）BOT传输数据缓冲区大小
#define OMV_LINE_BUF_SIZE                     (3 * 1024)    // 图像行缓冲区大小：约640像素 * 2字节/像素 * 2缓冲区
#define OMV_VOSPI_DMA_BUFFER                  ".dma_buffer"  // VoSPI DMA缓冲区段名

// ==================== 内存映射（物理地址） ====================
#define OMV_FLASH_ORIGIN                      0x08000000     // Flash起始地址
#define OMV_FLASH_LENGTH                      2048K          // Flash总大小：2MB
#define OMV_DTCM_ORIGIN                       0x20000000     // DTCM（数据紧耦合内存）起始地址（仅CPU和MDMA可访问）
#define OMV_DTCM_LENGTH                       128K           // DTCM大小：128KB
#define OMV_ITCM_ORIGIN                       0x00000000     // ITCM（指令紧耦合内存）起始地址
#define OMV_ITCM_LENGTH                       64K            // ITCM大小：64KB
#define OMV_SRAM0_ORIGIN                      0x24000000     // SRAM0起始地址（AXI总线）
#define OMV_SRAM0_LENGTH                      512K           // SRAM0大小：512KB
#define OMV_SRAM1_ORIGIN                      0x30000000     // SRAM1起始地址（AHB总线）
#define OMV_SRAM1_LENGTH                      280K           // SRAM1大小：280KB
#define OMV_SRAM2_ORIGIN                      0x30046000     // SRAM2起始地址（AHB总线）
#define OMV_SRAM2_LENGTH                      8K             // SRAM2大小：8KB
#define OMV_SRAM4_ORIGIN                      0x38000000     // SRAM4起始地址（AXI总线）
#define OMV_SRAM4_LENGTH                      64K            // SRAM4大小：64KB

// ==================== Flash分区配置 ====================
#define OMV_FLASH_BOOT_ORIGIN                 0x08000000     // Bootloader分区起始地址
#define OMV_FLASH_BOOT_LENGTH                 128K           // Bootloader分区大小
#define OMV_FLASH_FFS_ORIGIN                  0x08020000     // Flash文件系统（FFS）分区起始地址
#define OMV_FLASH_FFS_LENGTH                  128K           // FFS分区大小
#define OMV_FLASH_TXT_ORIGIN                  0x08040000     // 代码/文本（TXT）分区起始地址
#define OMV_FLASH_TXT_LENGTH                  1664K          // TXT分区大小

// ==================== ROMFS（只读文件系统）配置 ====================
#define OMV_ROMFS_PART0_ORIGIN                0x081E0000     // ROMFS分区0起始地址
#define OMV_ROMFS_PART0_LENGTH                128K           // ROMFS分区0大小

// ==================== MDMA（主DMA）配置 ====================
#define OMV_MDMA_CHANNEL_DCMI_0               (0)            // DCMI（摄像头接口）DMA通道0
#define OMV_MDMA_CHANNEL_DCMI_1               (1)            // DCMI DMA通道1
#define OMV_MDMA_CHANNEL_JPEG_IN              (7)            // JPEG输入DMA通道（优先级低于输出）
#define OMV_MDMA_CHANNEL_JPEG_OUT             (6)            // JPEG输出DMA通道（优先级高于输入）

// ==================== AXI总线QoS（服务质量）配置 ====================
// 优先级范围：0-15，默认0，15为最高优先级
#define OMV_AXI_QOS_MDMA_R_PRI                15             // MDMA读优先级：最高（优先移动数据）
#define OMV_AXI_QOS_MDMA_W_PRI                15             // MDMA写优先级：最高（优先移动数据）

// ==================== I2C总线配置 ====================
// CSI（摄像头）I2C总线配置
#define OMV_CSI_I2C_ID                        (1)            // CSI使用I2C1总线
#define OMV_CSI_I2C_SPEED                     (OMV_I2C_SPEED_STANDARD) // CSI I2C速度：标准速度（100kHz）

// CSI I2C总线备用配置（软I2C）
//#define OMV_CSI_I2C_ID                        (-1)           // 使用软件模拟I2C
//#define OMV_CSI_I2C_SPEED                     (100000)       // 软I2C速度：100kHz

// FIR（红外热成像）I2C总线配置
#define OMV_FIR_I2C_ID                        (0)            // FIR使用I2C2总线
//#define OMV_FIR_I2C_ID                        (2)            // FIR使用I2C3总线（备用配置）
#define OMV_FIR_I2C_SPEED                     (OMV_I2C_SPEED_FULL) // FIR I2C速度：全速（400kHz）

// 软件模拟I2C总线配置
#define OMV_SOFT_I2C_SIOC_PIN                 (&omv_pin_B6_GPIO) // SIOC（时钟）引脚：PB6
//#define OMV_SOFT_I2C_SIOC_PIN                 (&omv_pin_B10_GPIO)// SIOC引脚备用：PB10
#define OMV_SOFT_I2C_SIOD_PIN                 (&omv_pin_B9_GPIO) // SIOD（数据）引脚：PB9
//#define OMV_SOFT_I2C_SIOD_PIN                 (&omv_pin_B11_GPIO)// SIOD引脚备用：PB11
#define OMV_SOFT_I2C_SPIN_DELAY               64             // 软I2C循环延迟（控制通信速度）

// ==================== SPI总线配置 ====================
// CSI（摄像头）SPI总线配置
#define OMV_CSI_SPI_ID                        (0)            // CSI使用SPI1总线
//#define OMV_CSI_SPI_ID                        (3)            // CSI使用SPI4总线（备用配置）

// WINC1500 WiFi模块SPI总线配置
#define OMV_WINC_SPI_ID                       (0)            // WINC1500使用SPI1总线
#define OMV_WINC_SPI_BAUDRATE                 (40000000)     // WINC1500 SPI波特率：40MHz
#define OMV_WINC_EN_PIN                       (&omv_pin_A7_GPIO) // WINC1500使能引脚：PA7
#define OMV_WINC_RST_PIN                      (&omv_pin_C4_GPIO) // WINC1500复位引脚：PC4
#define OMV_WINC_IRQ_PIN                      (&omv_pin_C13_GPIO) // WINC1500中断引脚：PC13

// ==================== 摄像头接口（DCMI）配置 ====================
#define OMV_CSI_CLK_SOURCE                    (OMV_CSI_CLK_SOURCE_TIM) // 摄像头时钟源：定时器
#define OMV_CSI_CLK_FREQUENCY                 (12000000)     // 摄像头像素时钟频率：12MHz
#define OMV_CSI_TIM                           (TIM1)         // 使用TIM1生成像素时钟
#define OMV_CSI_TIM_PIN                       (&omv_pin_A8_TIM1) // TIM1输出引脚：PA8
#define OMV_CSI_TIM_CHANNEL                   (TIM_CHANNEL_1) // TIM1通道1
#define OMV_CSI_TIM_CLK_ENABLE()              __TIM1_CLK_ENABLE()    // TIM1时钟使能宏
#define OMV_CSI_TIM_CLK_DISABLE()             __TIM1_CLK_DISABLE()   // TIM1时钟禁用宏
#define OMV_CSI_TIM_CLK_SLEEP_ENABLE()        __TIM1_CLK_SLEEP_ENABLE()  // TIM1睡眠模式时钟使能宏
#define OMV_CSI_TIM_CLK_SLEEP_DISABLE()       __TIM1_CLK_SLEEP_DISABLE() // TIM1睡眠模式时钟禁用宏
#define OMV_CSI_DMA_CHANNEL                   (DMA2_Stream1) // DCMI DMA通道：DMA2流1
#define OMV_CSI_DMA_REQUEST                   (DMA_REQUEST_DCMI) // DCMI DMA请求源
#define OMV_CSI_DMA_MEMCPY_ENABLE             (1)            // 启用DMA内存拷贝优化
#define OMV_CSI_HW_CROP_ENABLE                (1)            // 启用硬件图像裁剪功能

// DCMI数据引脚配置（8位并行数据总线）
#define OMV_CSI_D0_PIN                        (&omv_pin_C6_DCMI) // 数据位0：PC6
#define OMV_CSI_D1_PIN                        (&omv_pin_C7_DCMI) // 数据位1：PC7
#define OMV_CSI_D2_PIN                        (&omv_pin_E0_DCMI) // 数据位2：PE0
#define OMV_CSI_D3_PIN                        (&omv_pin_E1_DCMI) // 数据位3：PE1
#define OMV_CSI_D4_PIN                        (&omv_pin_E4_DCMI) // 数据位4：PE4
#define OMV_CSI_D5_PIN                        (&omv_pin_D3_DCMI) // 数据位5：PD3
//#define OMV_CSI_D5_PIN                        (&omv_pin_B6_DCMI) // 数据位5备用：PB6
#define OMV_CSI_D6_PIN                        (&omv_pin_E5_DCMI) // 数据位6：PE5
#define OMV_CSI_D7_PIN                        (&omv_pin_E6_DCMI) // 数据位7：PE6

// DCMI控制信号引脚
#define OMV_CSI_HSYNC_PIN                     (&omv_pin_A4_DCMI) // 水平同步信号：PA4
#define OMV_CSI_VSYNC_PIN                     (&omv_pin_B7_DCMI) // 垂直同步信号：PB7
#define OMV_CSI_PXCLK_PIN                     (&omv_pin_A6_DCMI) // 像素时钟输入：PA6
#define OMV_CSI_RESET_PIN                     (&omv_pin_E10_GPIO)// 摄像头复位引脚：PE10
//#define OMV_CSI_RESET_PIN                     (&omv_pin_A10_GPIO)// 摄像头复位引脚备用：PA10
#define OMV_CSI_POWER_PIN                     (&omv_pin_D10_GPIO)// 摄像头电源控制引脚：PD10
//#define OMV_CSI_POWER_PIN                     (&omv_pin_D7_GPIO) // 摄像头电源控制引脚备用：PD7
#define OMV_CSI_FSYNC_PIN                     (&omv_pin_B4_GPIO) // 帧同步信号：PB4

// ==================== 物理I2C总线详细配置 ====================
// I2C总线1配置
#define OMV_I2C1_ID                           (1)            // I2C1总线ID
#define OMV_I2C1_SCL_PIN                      (&omv_pin_B6_I2C1) // I2C1时钟线：PB6
#define OMV_I2C1_SDA_PIN                      (&omv_pin_B9_I2C1) // I2C1数据线：PB9

// I2C总线2配置
#define OMV_I2C2_ID                           (0)            // I2C2总线ID
#define OMV_I2C2_SCL_PIN                      (&omv_pin_B10_I2C2) // I2C2时钟线：PB10
#define OMV_I2C2_SDA_PIN                      (&omv_pin_B11_I2C2) // I2C2数据线：PB11

// ==================== 物理SPI总线详细配置 ====================
// SPI总线1配置
#define OMV_SPI1_ID                           (1)            // SPI1总线ID
#define OMV_SPI1_SCLK_PIN                     (&omv_pin_B3_SPI1) // SPI1时钟：PB3
#define OMV_SPI1_MISO_PIN                     (&omv_pin_B4_SPI1) // SPI1主入从出：PB4
#define OMV_SPI1_MOSI_PIN                     (&omv_pin_D7_SPI1) // SPI1主出从入：PD7
#define OMV_SPI1_SSEL_PIN                     (&omv_pin_A15_SPI1) // SPI1片选：PA15
#define OMV_SPI1_DMA_TX_CHANNEL               (DMA1_Stream4) // SPI1 DMA发送通道：DMA1流4
#define OMV_SPI1_DMA_TX_REQUEST               (DMA_REQUEST_SPI1_TX) // SPI1 DMA发送请求
#define OMV_SPI1_DMA_RX_CHANNEL               (DMA1_Stream3) // SPI1 DMA接收通道：DMA1流3
#define OMV_SPI1_DMA_RX_REQUEST               (DMA_REQUEST_SPI1_RX) // SPI1 DMA接收请求

// SPI总线2配置
#define OMV_SPI2_ID                           (0)            // SPI2总线ID
//#define OMV_SPI2_ID                           (2)            // SPI2总线ID（备用配置）
#define OMV_SPI2_SCLK_PIN                     (&omv_pin_B13_SPI2) // SPI2时钟：PB13
#define OMV_SPI2_MISO_PIN                     (&omv_pin_B14_SPI2) // SPI2主入从出：PB14
#define OMV_SPI2_MOSI_PIN                     (&omv_pin_B15_SPI2) // SPI2主出从入：PB15
#define OMV_SPI2_SSEL_PIN                     (&omv_pin_B12_SPI2) // SPI2片选：PB12
#define OMV_SPI2_DMA_TX_CHANNEL               (DMA1_Stream4) // SPI2 DMA发送通道：DMA1流4
#define OMV_SPI2_DMA_TX_REQUEST               (DMA_REQUEST_SPI2_TX) // SPI2 DMA发送请求
#define OMV_SPI2_DMA_RX_CHANNEL               (DMA1_Stream3) // SPI2 DMA接收通道：DMA1流3
#define OMV_SPI2_DMA_RX_REQUEST               (DMA_REQUEST_SPI2_RX) // SPI2 DMA接收请求

// SPI总线3配置
#define OMV_SPI3_ID                           (0)            // SPI3总线ID
//#define OMV_SPI3_ID                           (3)            // SPI3总线ID（备用配置）
#define OMV_SPI3_SCLK_PIN                     (&omv_pin_B3_SPI3) // SPI3时钟：PB3
#define OMV_SPI3_MISO_PIN                     (&omv_pin_B4_SPI3) // SPI3主入从出：PB4
#define OMV_SPI3_MOSI_PIN                     (&omv_pin_B5_SPI3) // SPI3主出从入：PB5
#define OMV_SPI3_SSEL_PIN                     (&omv_pin_A15_SPI3) // SPI3片选：PA15
#define OMV_SPI3_DMA_TX_CHANNEL               (DMA1_Stream7) // SPI3 DMA发送通道：DMA1流7
#define OMV_SPI3_DMA_TX_REQUEST               (DMA_REQUEST_SPI3_TX) // SPI3 DMA发送请求
#define OMV_SPI3_DMA_RX_CHANNEL               (DMA1_Stream2) // SPI3 DMA接收通道：DMA1流2
#define OMV_SPI3_DMA_RX_REQUEST               (DMA_REQUEST_SPI3_RX) // SPI3 DMA接收请求

// ==================== SPI LCD显示器接口配置 ====================
#define OMV_SPI_DISPLAY_CONTROLLER            (OMV_SPI1_ID) // LCD使用SPI1控制器
#define OMV_SPI_DISPLAY_MOSI_PIN              (&omv_pin_D7_SPI1) // LCD MOSI：PD7
//#define OMV_SPI_DISPLAY_MOSI_PIN              (&omv_pin_B15_SPI1) // LCD MOSI备用：PB15
#define OMV_SPI_DISPLAY_MISO_PIN              (&omv_pin_B4_SPI1) // LCD MISO：PB4
//#define OMV_SPI_DISPLAY_MISO_PIN              (&omv_pin_B14_SPI1) // LCD MISO备用：PB14
#define OMV_SPI_DISPLAY_SCLK_PIN              (&omv_pin_B3_SPI1) // LCD SCLK：PB3
//#define OMV_SPI_DISPLAY_SCLK_PIN              (&omv_pin_B13_SPI2) // LCD SCLK备用：PB13
#define OMV_SPI_DISPLAY_SSEL_PIN              (&omv_pin_A15_SPI1) // LCD片选：PA15
//#define OMV_SPI_DISPLAY_SSEL_PIN              (&omv_pin_B12_GPIO) // LCD片选备用：PB12

// LCD控制引脚
#define OMV_SPI_DISPLAY_RS_PIN                (&omv_pin_C4_GPIO) // LCD寄存器选择：PC4
//#define OMV_SPI_DISPLAY_RS_PIN                (&omv_pin_D13_GPIO)// LCD寄存器选择备用：PD13
#define OMV_SPI_DISPLAY_RST_PIN               (&omv_pin_C13_GPIO) // LCD复位：PC13
//#define OMV_SPI_DISPLAY_RST_PIN               (&omv_pin_D12_GPIO)// LCD复位备用：PD12
#define OMV_SPI_DISPLAY_BL_PIN                (&omv_pin_A7_GPIO) // LCD背光控制：PA7
//#define OMV_SPI_DISPLAY_BL_PIN                (&omv_pin_A5_GPIO) // LCD背光控制备用：PA5

// ==================== 通用GPIO引脚映射（扩展板引脚定义） ====================
// P0  -> PD7
// P1  -> PB4
// P2  -> PB3
// P3  -> PA15
// P4  -> PB10
// P5  -> PB11
// P6  -> PA7
// P7  -> PC13
// P8  -> PC4

#endif //__OMV_BOARDCONFIG_H__