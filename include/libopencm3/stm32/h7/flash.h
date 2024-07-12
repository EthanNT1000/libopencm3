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
#include <libopencm3/stm32/common/flash_common_f24.h>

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

/** FLASH option status register 2 list */
#define FLASH_OPTSR2_CPUFREQ_BOOST              (1 << FLASH_OPTSR2_CPUFREQ_BOOST_SHIFT)
#define FLASH_OPTSR2_CPUFREQ_BOOST_SHIFT        (0x2)
#define FLASH_OPTSR2_TCM_AXI_SHARED0    0       /** 00: 64-Kbyte ITCM / 320 Kbyte system AXI */
#define FLASH_OPTSR2_TCM_AXI_SHARED1    1       /** 01: 128-Kbyte ITCM / 256-Kbyte system AXI */
#define FLASH_OPTSR2_TCM_AXI_SHARED2    2       /** 10: 192-Kbyte ITCM / 192-Kbyte system AXI */
#define FLASH_OPTSR2_TCM_AXI_SHARED3    3       /** 11: 256-Kbyte ITCM / 128-Kbyte system AXI */
#define FLASH_OPTSR2_TCM_AXI_MASK       (0x3)

#endif

