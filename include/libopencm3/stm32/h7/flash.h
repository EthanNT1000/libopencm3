/** @defgroup flash_defines FLASH Defines
 * @brief <b>Defined Constants and Types for the STM32H7xx Flash
 * controller</b>
 * @ingroup STM32H7xx_defines
 *
 * @author @htmlonly &copy; @endhtmlonly 2019
 * Brian Viele <vielster@allocor.tech>
 */
/*
 * This file is part of the libopencm3 project.
 *
 * This library is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this library.  If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef LIBOPENCM3_FLASH_H
#define LIBOPENCM3_FLASH_H

#include <libopencm3/stm32/common/flash_common_all.h>
#include <libopencm3/stm32/common/flash_common_f.h>

/** Flash Access Control register */
#define FLASH_ACR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x00)

/** Flash Key register */
#define FLASH_KEYR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x04)

/** Flash Option bytes key register */
#define FLASH_OPTKEYR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x08)

/** Flash Control register*/
#define FLASH_CR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x0C)

/** Flash Control register */
#define FLASH_SR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x10)

/** Flash Option Control register */
#define FLASH_CCR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x14)

/** Flash Option Control register 1 (bank 2) */
#define FLASH_OPTCR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x18)

/** FLASH option status register */
#define FLASH_OPTSR_CUR			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x1C)

/** FLASH option status register */
#define FLASH_OPTSR_PRG			MMIO32(FLASH_MEM_INTERFACE_BASE + 0x20)

/** FLASH option clear control register */
#define FLASH_OPTCCR            MMIO32(FLASH_MEM_INTERFACE_BASE + 0x24)

/** FLASH protection address */
#define FLASH_PRAR_CUR          MMIO32(FLASH_MEM_INTERFACE_BASE + 0x28)

/** FLASH protection address */
#define FLASH_PRAR_PRG          MMIO32(FLASH_MEM_INTERFACE_BASE + 0x2C)

/** FLASH secure address */
#define FLASH_SCAR_CUR          MMIO32(FLASH_MEM_INTERFACE_BASE + 0x30)

/** FLASH secure address */
#define FLASH_SCAR_PRG          MMIO32(FLASH_MEM_INTERFACE_BASE + 0x34)

/** FLASH write sector protection */
#define FLASH_WPSN_CUR          MMIO32(FLASH_MEM_INTERFACE_BASE + 0x38)

/** FLASH write sector protection */
#define FLASH_WPSN_PRG          MMIO32(FLASH_MEM_INTERFACE_BASE + 0x3C)

/** FLASH register boot address for Arm® Cortex®-M7 core */
#define FLASH_BOOT_CUR          MMIO32(FLASH_MEM_INTERFACE_BASE + 0x40)

/** FLASH register boot address for Arm® Cortex®-M7 core */
#define FLASH_BOOT_PRG          MMIO32(FLASH_MEM_INTERFACE_BASE + 0x44)

/** FLASH CRC control register */
#define FLASH_CRCCR             MMIO32(FLASH_MEM_INTERFACE_BASE + 0x50)

/** FLASH CRC start address register */
#define FLASH_CRCSADDR          MMIO32(FLASH_MEM_INTERFACE_BASE + 0x54)

/** FLASH CRC end address register */
#define FLASH_CRCEADDR          MMIO32(FLASH_MEM_INTERFACE_BASE + 0x58)

/** FLASH CRC data register */
#define FLASH_CRCDATAR          MMIO32(FLASH_MEM_INTERFACE_BASE + 0x5C)

/** FLASH ECC fail address */
#define FLASH_ECC_FAR           MMIO32(FLASH_MEM_INTERFACE_BASE + 0x60)

/** FLASH option status register 2 */
#define FLASH_OPTSR2_CUR        MMIO32(FLASH_MEM_INTERFACE_BASE + 0x70)

/** FLASH option status register 2 */
#define FLASH_OPTSR2_PRG        MMIO32(FLASH_MEM_INTERFACE_BASE + 0x74)

/**@{*/

/** @defgroup flash_latency FLASH Wait States
@ingroup flash_defines
@{*/
#define FLASH_ACR_LATENCY(w)		((w) & FLASH_ACR_LATENCY_MASK)
#define FLASH_ACR_LATENCY_0WS          0x00
#define FLASH_ACR_LATENCY_1WS          0x01
#define FLASH_ACR_LATENCY_2WS          0x02
#define FLASH_ACR_LATENCY_3WS          0x03
#define FLASH_ACR_LATENCY_4WS          0x04
#define FLASH_ACR_LATENCY_5WS          0x05
#define FLASH_ACR_LATENCY_6WS          0x06
#define FLASH_ACR_LATENCY_7WS          0x07
#define FLASH_ACR_LATENCY_8WS          0x08
#define FLASH_ACR_LATENCY_9WS          0x09
#define FLASH_ACR_LATENCY_10WS          0x0A
#define FLASH_ACR_LATENCY_11WS          0x0B
#define FLASH_ACR_LATENCY_12WS          0x0C
#define FLASH_ACR_LATENCY_13WS          0x0D
#define FLASH_ACR_LATENCY_14WS          0x0E
#define FLASH_ACR_LATENCY_15WS          0x0F

/**@}*/
#define FLASH_ACR_LATENCY_SHIFT		0
#define FLASH_ACR_LATENCY_MASK		0x0f


/** @addtogroup flash_acr_values FLASH_ACR values
 * @ingroup flash_registers
 * @{
 */
#define FLASH_ACR_WRHF_VOS1_70MHZ     (0 << FLASH_ACR_WRHIGHFREQ_SHIFT)
#define FLASH_ACR_WRHF_VOS1_185MHZ    (1 << FLASH_ACR_WRHIGHFREQ_SHIFT)
#define FLASH_ACR_WRHF_VOS1_225MHZ    (2 << FLASH_ACR_WRHIGHFREQ_SHIFT)
#define FLASH_ACR_WRHF_VOS2_55MHZ     (0 << FLASH_ACR_WRHIGHFREQ_SHIFT)
#define FLASH_ACR_WRHF_VOS2_165MHZ    (1 << FLASH_ACR_WRHIGHFREQ_SHIFT)
#define FLASH_ACR_WRHF_VOS2_225MHZ    (2 << FLASH_ACR_WRHIGHFREQ_SHIFT)
#define FLASH_ACR_WRHF_VOS3_45MHZ     (0 << FLASH_ACR_WRHIGHFREQ_SHIFT)
#define FLASH_ACR_WRHF_VOS3_135MHZ    (1 << FLASH_ACR_WRHIGHFREQ_SHIFT)
#define FLASH_ACR_WRHF_VOS3_225MHZ    (2 << FLASH_ACR_WRHIGHFREQ_SHIFT)
/**@}*/
#define FLASH_ACR_WRHIGHFREQ_MASK     (0x3)
#define FLASH_ACR_WRHIGHFREQ_SHIFT    (0x4)

/**@}*/

/* --- FLASH Keys -----------------------------------------------------------*/

#define FLASH_KEYR_KEY1			((uint32_t)0x45670123)
#define FLASH_KEYR_KEY2			((uint32_t)0xcdef89ab)

#define FLASH_OPTKEYR_KEY1		((uint32_t)0x08192a3b)
#define FLASH_OPTKEYR_KEY2		((uint32_t)0x4c5d6e7f)

/* --- FLASH_CR values ----------------------------------------------------- */

/** configuration lock bit */
#define FLASH_CR_LOCK			(1 << 0)

/** internal buffer control bit */
#define FLASH_CR_PG             (1 << 1)

/** sector erase request */
#define FLASH_CR_SER            (1 << 2)

/** bank erase request */
#define FLASH_CR_BER            (1 << 3)

/** program size [1:0] */
#define FLASH_CR_PSIZE          (1 << 4)

/** Write forcing control bit */
#define FLASH_CR_FW             (1 << 6)

/** Erase start control bit */
#define FLASH_CR_START          (1 << 7)

/** Sector erase selection number [2:0] */
#define FLASH_CR_SNB            (1 << 8)

/** CRC control bit */
#define FLASH_CR_CRC_EN         (1 << 15)

/** End-of-program interrupt control bit */
#define FLASH_CR_EOPIE          (1 << 16)

/** Write protection error interrupt enable bit */
#define FLASH_CR_WRPERRIE       (1 << 17)

/** Programming sequence error interrupt enable bit */
#define FLASH_CR_PGSERRIE       (1 << 18)

/** Strobe error interrupt enable bit */
#define FLASH_CR_STRBERRIE      (1 << 19)

/** Inconsistency error interrupt enable bit */
#define FLASH_CR_INCERRIE       (1 << 21)

/** Write/erase error interrupt enable bit */
#define FLASH_CR_OPERRIE        (1 << 22)

/** Read protection error interrupt enable bit */
#define FLASH_CR_RDPERRIE       (1 << 23)

/** Secure error interrupt enable bit */
#define FLASH_CR_RDSERRIE       (1 << 24)

/** ECC single correction error interrupt enable bit */
#define FLASH_CR_SNECCERRIE     (1 << 25)

/** ECC double detection error interrupt enable bit */
#define FLASH_CR_DBECCERRIE     (1 << 26)

/** CRC end of calculation interrupt enable bit */
#define FLASH_CR_CRCENDIE       (1 << 27)

/** CRC read error interrupt enable bit */
#define FLASH_CR_CRCRDERRIE     (1 << 28)

#define FLASH_CR_SNB_SHIFT	    8
#define FLASH_CR_SNB_MASK		0x7

#define FLASH_CR_PROGRAM_MASK		0x3
#define FLASH_CR_PROGRAM_SHIFT		4
/** @defgroup flash_cr_program_width Flash programming width
@ingroup flash_group

@{*/
#define FLASH_CR_PROGRAM_X8		    0
#define FLASH_CR_PROGRAM_X16		1
#define FLASH_CR_PROGRAM_X32		2
#define FLASH_CR_PROGRAM_X64		3
/**@}*/

/* --- FLASH_SR values ----------------------------------------------------- */

/** CRC read error flag */
#define FLASH_SR_CRCRDERR       (1 << 28)

/** CRC end of calculation flag */
#define FLASH_SR_CRCEND         (1 << 27)

/** ECC double detection error flag */
#define FLASH_SR_DBECCERR       (1 << 26)

/** Single correction error flag */
#define FLASH_SR_SNECCERR       (1 << 25)

/** Secure error flag */
#define FLASH_SR_RDSERR         (1 << 24)

/** Read Protection error flag */
#define FLASH_SR_RDPERR         (1 << 23)

/** Write/erase error flag */
#define FLASH_SR_OPERR          (1 << 22)

/** Inconsistency error flag */
#define FLASH_SR_INCERR         (1 << 21)

/** Strobe error flag */
#define FLASH_SR_STRBERR        (1 << 19)

/** Programming sequence error flag */
#define FLASH_SR_PGSERR         (1 << 18)

/** Write protection error flag */
#define FLASH_SR_WRPERR         (1 << 17)

/** End-of-program flag */
#define FLASH_SR_EOP            (1 << 16)

/** CRC busy flag */
#define FLASH_SR_CRC_BUSY       (1 << 3)

/** Wait queue flag */
#define FLASH_SR_QW             (1 << 2)

/** Write buffer not empty flag */
#define FLASH_SR_WBNE   		(1 << 1)

/** Busy flag */
#define FLASH_SR_BSY			(1 << 0)

/* --- FLASH_CCR values ----------------------------------------------------- */

/** End-of-program flag clear bit */
#define FLASH_CCR_CLR_EOP              (1 << 16)
/** Write protection error flag clear bit */
#define FLASH_CCR_CLR_WRPERR           (1 << 17)
/** Programming sequence error flag clear bit */
#define FLASH_CCR_CLR_PGSERR           (1 << 18)
/** Strobe error flag clear bit */
#define FLASH_CCR_CLR_STRBERR          (1 << 19)
/** Inconsistency error flag clear bit */
#define FLASH_CCR_CLR_INCERR           (1 << 21)
/** Write/erase error flag clear bit */
#define FLASH_CCR_CLR_OPERR            (1 << 22)
/** Read Protection error flag clear bit */
#define FLASH_CCR_CLR_RDPERR           (1 << 23)
/** Read secure error flag clear bit */
#define FLASH_CCR_CLR_RDSERR           (1 << 24)
/** Single correction error flag clear bit */
#define FLASH_CCR_CLR_SNECCERR         (1 << 25)
/** Double detection error flag clear bit */
#define FLASH_CCR_CLR_DBECCERR         (1 << 26)
/** CRC end of calculation flag clear bit */
#define FLASH_CCR_CLR_CRCEND           (1 << 27)
/** CRC read error flag clear bit */
#define FLASH_CCR_CLR_CRCRDERR         (1 << 28)



/* --- FLASH_OPTCR values -------------------------------------------------- */

/** Option byte change error interrupt enable bit */
#define FLASH_OPTCR_OPTCHANGEERRIE      (1 << 30)

/** Option byte start change option configuration bit */
#define FLASH_OPTCR_OPTSTRT		        (1 << 1)

/** FLASH_OPTCR lock option configuration bit */
#define FLASH_OPTCR_OPTLOCK		        (1 << 0)


/** --- FLASH_OPTSR_CUR values -------------------------------------------------- */

/** Option byte change error flag */
#define FLASH_OPTSR_CUR_OPTCHANGEERR    (1 << 30)

/** I/O high-speed at low-voltage status bit */
#define FLASH_OPTSR_CUR_IO_HSLV         (1 << 29)

/** Security enable option status bit */
#define FLASH_OPTSR_CUR_SECURITY        (1 << 21)

/** ST RAM size option status [1:0] */
#define FLASH_OPTSR_CUR_ST_RAM_SIZE     (1 << 19)

/** IWDG Standby mode freeze option status bit */
#define FLASH_OPTSR_CUR_IWDG_FZ_SDBY    (1 << 18)

/** IWDG Stop mode freeze option status bit */
#define FLASH_OPTSR_CUR_IWDG_FZ_STOP    (1 << 17)

/** Readout protection level option status byte */
#define FLASH_OPTCR_CUR_RDP             (1 << 8)

/** D1 domain DStandby entry reset option status bit */
#define FLASH_OPTCR_CUR_NRST_STDY_D1    (1 << 7)

/** D1 domain DStop entry reset option status bit */
#define FLASH_OPTCR_CUR_NRST_STDY_D1    (1 << 6)

/** IWDG1 control mode option status bit */
#define FLASH_OPTCR_CUR_IWDG1_SW        (1 << 4)

/** Brownout level option status bit */
#define FLASH_OPTCR_CUR_BOR_LEV         (1 << 2)

/** Option byte change ongoing flag */
#define FLASH_OPTCR_CUR_OPT_BUSY        (1 << 0)


#define FLASH_OPTSR_CUR_ST_RAM_SIZE_2K      0
#define FLASH_OPTSR_CUR_ST_RAM_SIZE_4K      1
#define FLASH_OPTSR_CUR_ST_RAM_SIZE_8K      2
#define FLASH_OPTSR_CUR_ST_RAM_SIZE_16K     3
#define FLASH_OPTSR_CUR_ST_RAM_SIZE_MASK    0x3
#define FLASH_OPTSR_CUR_ST_RAM_SIZE_SHIFT   19

#define FLASH_OPTSR_CUR_RDP_LEVEL0          0xAA
#define FLASH_OPTSR_CUR_RDP_LEVEL1          0xBB
#define FLASH_OPTSR_CUR_RDP_LEVEL2          0xCC
#define FLASH_OPTSR_CUR_RDP_MASK            0xFF
#define FLASH_OPTSR_CUR_RDP_SHIFT           8

#define FLASH_OPTSR_CUR_BOR_LEV0            0
#define FLASH_OPTSR_CUR_BOR_LEV1            1
#define FLASH_OPTSR_CUR_BOR_LEV2            2
#define FLASH_OPTSR_CUR_BOR_LEV3            3
#define FLASH_OPTSR_CUR_BOR_LEV_MASK        0x3
#define FLASH_OPTSR_CUR_BOR_LEV_SHIFT       2

/* --- FLASH_OPTCR1 values ------------------------------------------------- */
/* Only on some devices */
/* FLASH_OPTCR1[27:16]: nWRP bank 2 */

/** FLASH option status register 2 list */
#define FLASH_OPTSR2_CPUFREQ_BOOST              (1 << FLASH_OPTSR2_CPUFREQ_BOOST_SHIFT)
#define FLASH_OPTSR2_CPUFREQ_BOOST_SHIFT        (0x2)
#define FLASH_OPTSR2_TCM_AXI_SHARED0    0       /** 00: 64-Kbyte ITCM / 320 Kbyte system AXI */
#define FLASH_OPTSR2_TCM_AXI_SHARED1    1       /** 01: 128-Kbyte ITCM / 256-Kbyte system AXI */
#define FLASH_OPTSR2_TCM_AXI_SHARED2    2       /** 10: 192-Kbyte ITCM / 192-Kbyte system AXI */
#define FLASH_OPTSR2_TCM_AXI_SHARED3    3       /** 11: 256-Kbyte ITCM / 128-Kbyte system AXI */
#define FLASH_OPTSR2_TCM_AXI_MASK       (0x3)


/* --- Function prototypes ------------------------------------------------- */

BEGIN_DECLS

void flash_lock_option_bytes(void);
void flash_erase_all_sectors(uint32_t program_size);
void flash_erase_sector(uint8_t sector, uint32_t program_size);
void flash_program_double_word(uint32_t address, const uint64_t* data, uint32_t len);
void flash_program_word(uint32_t address, const uint32_t* data,  uint32_t len);
void flash_program_half_word(uint32_t address, const uint16_t* data,  uint32_t len);
void flash_program_byte(uint32_t address, const uint8_t* data,  uint32_t len);

END_DECLS
#endif

