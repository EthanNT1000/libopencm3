/** @defgroup spi_defines SPI Defines
@brief <b>Defined Constants and Types for the STM32H7xx SPI</b>
@ingroup STM32H7xx_defines
@version 1.0.0
LGPL License Terms @ref lgpl_license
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

#ifndef LIBOPENCM3_SPI_H
#define LIBOPENCM3_SPI_H

#include <libopencm3/stm32/memorymap.h>
#include <libopencm3/cm3/common.h>

/**@{*/

/* Registers can be accessed as 16bit or 32bit values. */

/* --- Convenience macros -------------------------------------------------- */

/****************************************************************************/
/** @defgroup spi_reg_base SPI Register base address
@ingroup spi_defines

@{*/
#define SPI1                SPI1_BASE
#define SPI2                SPI2_BASE
#define SPI3                SPI3_BASE
#define SPI4                SPI4_BASE
#define SPI5                SPI5_BASE
#define SPI6                SPI6_BASE

/* --- SPI registers ------------------------------------------------------- */

/**
 * @brief SPI/I2S control register 1 (SPIx_CR1)
 */
#define SPI_CR1(spi_base)           MMIO32((spi_base) + 0x00)

#define SPI_CR1_SPE                 (1 << 0)    /* Serial peripheral enable */
#define SPI_CR1_MASRX               (1 << 8)    /* Master automatic SUSP in Receive mode */
#define SPI_CR1_CSTART              (1 << 9)    /* Master transfer start */
#define SPI_CR1_CSUSP               (1 << 10)   /* Master suspend request */
#define SPI_CR1_HDDIR               (1 << 11)   /* Rx/Tx direction at Half-duplex mode */
#define SPI_CR1_SSI                 (1 << 12)   /* Internal SS signal input level */
#define SPI_CR1_CRC33_17            (1 << 13)   /* 32-bit CRC polynomial configuration */
#define SPI_CR1_RCRCINI             (1 << 14)   /* CRC calculation initialization pattern control for receiver */
#define SPI_CR1_TCRCINI             (1 << 15)   /* CRC calculation initialization pattern control for transmitter */
#define SPI_CR1_IOLOCK              (1 << 16)   /* locking the AF configuration of associated IOs */

// -----------------------------------------------------------------------------------------
/**
 * @brief SPI control register 2 (SPIx_CR2)
 */
#define SPI_CR2(spi_base)           MMIO32((spi_base) + 0x04)

/**
 * @brief Number of data at current transfer
 *
 * When these bits are changed by software, the SPI must be disabled.
 * The field can be updated by hardware optionally, too, to be reloaded by the TSER value if applicable.
 * Endless transaction is initialized when CSTART is set while zero value is stored at TSIZE.
 * TSIZE cannot be set to 0xFFFF value when CRC is enabled.
 */
#define SPI_CR2_TSIZE_MASK          0xFFFF
#define SPI_CR2_TSIZE_SHIFT         0

/**
 * @brief Number of data transfer extension to be reload into TSIZE just when a previous
 * number of data stored at TSIZE is transacted
 *
 * This register can be set by software when its content is cleared only.
 * It is cleared by hardware once TSIZE reload is done.
 * The TSER value must be programmed in advance before CTSIZE counter reaches zero
 * otherwise the reload is not taken into account and traffic terminates with normal EOT event.
 */
#define SPI_CR2_TSER_MASK           0xFFFF
#define SPI_CR2_TSER_SHIFT          16

// -----------------------------------------------------------------------------------------
/**
 * @brief SPI configuration register 1 (SPIx_CFG1)
 */
#define SPI_CFG1(spi_base)          MMIO32((spi_base) + 0x08)

/**
 * @brief Number of bits in at single SPI data frame
 */
#define SPI_CFG1_DSIZE_MASK         0x1F
#define SPI_CFG1_DSIZE_SHIFT        0
#define SPI_CFG1_DSIZE_4BITS        0x3
#define SPI_CFG1_DSIZE_5BITS        0x4
#define SPI_CFG1_DSIZE_6BITS        0x5
#define SPI_CFG1_DSIZE_7BITS        0x6
#define SPI_CFG1_DSIZE_8BITS        0x7
#define SPI_CFG1_DSIZE_9BITS        0x8
#define SPI_CFG1_DSIZE_10BITS       0x9
#define SPI_CFG1_DSIZE_11BITS       0xA
#define SPI_CFG1_DSIZE_12BITS       0xB
#define SPI_CFG1_DSIZE_13BITS       0xC
#define SPI_CFG1_DSIZE_14BITS       0xD
#define SPI_CFG1_DSIZE_15BITS       0xE
#define SPI_CFG1_DSIZE_16BITS       0xF
#define SPI_CFG1_DSIZE_17BITS       0x10
#define SPI_CFG1_DSIZE_18BITS       0x11
#define SPI_CFG1_DSIZE_19BITS       0x12
#define SPI_CFG1_DSIZE_20BITS       0x13
#define SPI_CFG1_DSIZE_21BITS       0x14
#define SPI_CFG1_DSIZE_22BITS       0x15
#define SPI_CFG1_DSIZE_23BITS       0x16
#define SPI_CFG1_DSIZE_24BITS       0x17
#define SPI_CFG1_DSIZE_25BITS       0x18
#define SPI_CFG1_DSIZE_26BITS       0x19
#define SPI_CFG1_DSIZE_27BITS       0x1A
#define SPI_CFG1_DSIZE_28BITS       0x1B
#define SPI_CFG1_DSIZE_29BITS       0x1C
#define SPI_CFG1_DSIZE_30BITS       0x1D
#define SPI_CFG1_DSIZE_31BITS       0x1E
#define SPI_CFG1_DSIZE_32BITS       0x1F

/**
 * @brief FIFO threshold level
 */
#define SPI_CFG1_FTHLV_MASK         0xF
#define SPI_CFG1_FTHLV_SHIFT        5
#define SPI_CFG1_FTHLV_1DATA        0x0
#define SPI_CFG1_FTHLV_2DATA        0x1
#define SPI_CFG1_FTHLV_3DATA        0x2
#define SPI_CFG1_FTHLV_4DATA        0x3
#define SPI_CFG1_FTHLV_5DATA        0x4
#define SPI_CFG1_FTHLV_6DATA        0x5
#define SPI_CFG1_FTHLV_7DATA        0x6
#define SPI_CFG1_FTHLV_8DATA        0x7
#define SPI_CFG1_FTHLV_9DATA        0x8
#define SPI_CFG1_FTHLV_10DATA       0x9
#define SPI_CFG1_FTHLV_11DATA       0xA
#define SPI_CFG1_FTHLV_12DATA       0xB
#define SPI_CFG1_FTHLV_13DATA       0xC
#define SPI_CFG1_FTHLV_14DATA       0xD
#define SPI_CFG1_FTHLV_15DATA       0xE
#define SPI_CFG1_FTHLV_16DATA       0xF

/* Behavior of slave transmitter at underrun condition */
#define SPI_CFG1_UDRCFG_MASK        0x3
#define SPI_CFG1_UDRCFG_SHIFT       9
/* Slave sends a constant pattern defined by the user at SPI_UDRDR register */
#define SPI_CFG1_UDRCFG_SEND_CONST      0x00
/* Slave repeats lastly received data frame from master */
#define SPI_CFG1_UDRCFG_REPEAT_RECV     0x01
/* Slave repeats its lastly transmitted data frame */
#define SPI_CFG1_UDRCFG_REPEAT_TRANS    0x02

/* Detection of underrun condition at slave transmitter */
#define SPI_CFG1_UDRDET_MASK            0x3
#define SPI_CFG1_UDRDET_SHIFT           11
/* Underrun is detected at begin of data frame (no protection of 1-st bit) */
#define SPI_CFG1_UDRDET_BEGIN_FRAME     0x00
/* Underrun is detected at end of last data frame */
#define SPI_CFG1_UDRDET_LAST_FRAME      0x01
/* Underrun is detected by begin of active SS signal */
#define SPI_CFG1_UDRDET_ACTIVE_SS       0x02

/**
 * @brief Rx DMA stream enable
 */
#define SPI_CFG1_RXDMAEN                (1 << 14)

/**
 * @brief Tx DMA stream enable
 */
#define SPI_CFG1_TXDMAEN                (1 << 15)

/**
 * @brief Length of CRC frame to be transacted and compared
 */
#define SPI_CFG1_CRCSIZE_MASK           0x1F
#define SPI_CFG1_CRCSIZE_SHIFT          16
#define SPI_CFG1_CRCSIZE_4              3
#define SPI_CFG1_CRCSIZE_5              4
#define SPI_CFG1_CRCSIZE_6              5
#define SPI_CFG1_CRCSIZE_7              6
#define SPI_CFG1_CRCSIZE_8              7
#define SPI_CFG1_CRCSIZE_9              8
#define SPI_CFG1_CRCSIZE_10             9
#define SPI_CFG1_CRCSIZE_11             10
#define SPI_CFG1_CRCSIZE_12             11
#define SPI_CFG1_CRCSIZE_13             12
#define SPI_CFG1_CRCSIZE_14             13
#define SPI_CFG1_CRCSIZE_15             14
#define SPI_CFG1_CRCSIZE_16             15
#define SPI_CFG1_CRCSIZE_17             16
#define SPI_CFG1_CRCSIZE_18             17
#define SPI_CFG1_CRCSIZE_19             18
#define SPI_CFG1_CRCSIZE_20             19
#define SPI_CFG1_CRCSIZE_21             20
#define SPI_CFG1_CRCSIZE_22             21
#define SPI_CFG1_CRCSIZE_23             22
#define SPI_CFG1_CRCSIZE_24             23
#define SPI_CFG1_CRCSIZE_25             24
#define SPI_CFG1_CRCSIZE_26             25
#define SPI_CFG1_CRCSIZE_27             26
#define SPI_CFG1_CRCSIZE_28             27
#define SPI_CFG1_CRCSIZE_29             28
#define SPI_CFG1_CRCSIZE_30             29
#define SPI_CFG1_CRCSIZE_31             30
#define SPI_CFG1_CRCSIZE_32             31

/**
 * @brief Hardware CRC computation enable
 *
 */
#define SPI_CFG1_CRCEN                  (1 << 22)

/**
 * @brief Master baud rate
 */
#define SPI_CFG1_MBR_MASK               0x7
#define SPI_CFG1_MBR_SHIFT              28
#define SPI_CFG1_MBR_DIV2               0x00
#define SPI_CFG1_MBR_DIV4               0x01
#define SPI_CFG1_MBR_DIV8               0x02
#define SPI_CFG1_MBR_DIV16              0x03
#define SPI_CFG1_MBR_DIV32              0x04
#define SPI_CFG1_MBR_DIV64              0x05
#define SPI_CFG1_MBR_DIV128             0x06
#define SPI_CFG1_MBR_DIV256             0x07

// -----------------------------------------------------------------------------------------
/**
 * @brief SPI configuration register 2 (SPIx_CFG2)
 */
#define SPI_CFG2(spi_base)          MMIO32((spi_base) + 0x0C)

/**
 * @brief Master SS idleness
 */
#define SPI_CFG2_MSSI_MASK          0x0F
#define SPI_CFG2_MSSI_SHIFT         0
#define SPI_CFG2_MSSI_DELAY_0_CLK   0x0
#define SPI_CFG2_MSSI_DELAY_1_CLK   0x1
#define SPI_CFG2_MSSI_DELAY_2_CLK   0x2
#define SPI_CFG2_MSSI_DELAY_3_CLK   0x3
#define SPI_CFG2_MSSI_DELAY_4_CLK   0x4
#define SPI_CFG2_MSSI_DELAY_5_CLK   0x5
#define SPI_CFG2_MSSI_DELAY_6_CLK   0x6
#define SPI_CFG2_MSSI_DELAY_7_CLK   0x7
#define SPI_CFG2_MSSI_DELAY_8_CLK   0x8
#define SPI_CFG2_MSSI_DELAY_9_CLK   0x9
#define SPI_CFG2_MSSI_DELAY_10_CLK  0xA
#define SPI_CFG2_MSSI_DELAY_11_CLK  0xB
#define SPI_CFG2_MSSI_DELAY_12_CLK  0xC
#define SPI_CFG2_MSSI_DELAY_13_CLK  0xD
#define SPI_CFG2_MSSI_DELAY_14_CLK  0xE
#define SPI_CFG2_MSSI_DELAY_15_CLK  0xF

/**
 * @brief Master Inter-Data Idleness
 */
#define SPI_CFG2_MIDI_MASK          0x0F
#define SPI_CFG2_MIDI_SHIFT         4
#define SPI_CFG2_MIDI_DELAY_0_CLK   0x0
#define SPI_CFG2_MIDI_DELAY_1_CLK   0x1
#define SPI_CFG2_MIDI_DELAY_2_CLK   0x2
#define SPI_CFG2_MIDI_DELAY_3_CLK   0x3
#define SPI_CFG2_MIDI_DELAY_4_CLK   0x4
#define SPI_CFG2_MIDI_DELAY_5_CLK   0x5
#define SPI_CFG2_MIDI_DELAY_6_CLK   0x6
#define SPI_CFG2_MIDI_DELAY_7_CLK   0x7
#define SPI_CFG2_MIDI_DELAY_8_CLK   0x8
#define SPI_CFG2_MIDI_DELAY_9_CLK   0x9
#define SPI_CFG2_MIDI_DELAY_10_CLK  0xA
#define SPI_CFG2_MIDI_DELAY_11_CLK  0xB
#define SPI_CFG2_MIDI_DELAY_12_CLK  0xC
#define SPI_CFG2_MIDI_DELAY_13_CLK  0xD
#define SPI_CFG2_MIDI_DELAY_14_CLK  0xE
#define SPI_CFG2_MIDI_DELAY_15_CLK  0xF

/**
 * @brief Swap functionality of MISO and MOSI pins
 */
#define SPI_CFG2_IOSWP  (1 << 15)

/**
 * @brief SPI communication mode
 */
#define SPI_CFG2_COMM_MASK              0x03
#define SPI_CFG2_COMM_SHIFT             17
#define SPI_CFG2_COMM_FULL_DUPLEX       0
#define SPI_CFG2_COMM_SIMPLEX_TRANS     1
#define SPI_CFG2_COMM_SIMPLEX_RECV      2
#define SPI_CFG2_COMM_HALF_DUPLEX       3

/**
 * @brief Serial protocol
 */
#define SPI_CFG2_SP_MASK                0x7
#define SPI_CFG2_SP_SHIFT               19
#define SPI_CFG2_SP_MOTOROLA            0
#define SPI_CFG2_SP_TI                  1

/**
 * @brief SPI master
 * 0: SPI Slave
 * 1: SPI Master
 */
#define SPI_CFG2_MASTER         (1 << 22)

/**
 * @brief Data frame format
 * 0: MSB transmitted first
 * 1: LSB transmitted first
 */
#define SPI_CFG2_LSBFRST        (1 << 23)

/* Clock Phase */
/* 0: the first clock transition is the first data capture edge */
/* 1: the second clock transition is the first data capture edge */
#define SPI_CFG2_CPHA           (1 << 24)

/* Clock polarity */
/* 0: SCK signal is at 0 when idle, 1: SCK signal is at 1 when idle */
#define SPI_CFG2_CPOL           (1 << 25)

/* Software management of SS signal input */
#define SPI_CFG2_SSM            (1 << 26)

/* SS input/output polarity */
/* 0: low level is active for SS signal, 1: high level is active for SS signal */
#define SPI_CFG2_SSIOP          (1 << 28)

/* SS output enable */
/* This bit is taken into account at master mode only */
/* 0: SS output is disabled and the SPI can work in multi-master configuration */
/* 1: SS output is enabled. The SPI cannot work in a multi-master environment.
It forces the SS pin at inactive level after the transfer is completed or SPI is disabled with respect to SSOM,
MIDI, MSSI, SSIOP bits setting */
#define SPI_CFG2_SSOE           (1 << 29)

/* SS output management in master mode */
/* This bit is taken into account in master mode when SSOE is enabled.
It allows to configure SS output between two consecutive data transfers */
/* 0: SS is kept at active level till data transfer is completed, it becomes inactive with EOT flag */
/* 1: SPI data frames are interleaved with SS non active pulses when MIDI[3:0]>1 */
#define SPI_CFG2_SSOM           (1 << 30)

/* Alternate function GPIOs control */
/* This bit is taken into account when SPE=0 only */
/* 0: the peripheral takes no control of GPIOs while it is disabled */
/* 1: the peripheral keeps always control of all associated GPIOs */
#define SPI_CFG2_AFCNTR         (1 << 31)

// -----------------------------------------------------------------------------------------
/**
 * @brief SPI/I2S interrupt enable register (SPIx_IER)
 */
#define SPI_IER(spi_base)           MMIO32((spi_base) + 0x10)
/* Data received in RxFIFO (one data packet available - FIFO threshold) */
#define SPI_IER_RXPIE           (1 << 0)
/* TxFIFO ready to be loaded (space available for one data packet - FIFO threshold)*/
#define SPI_IER_TXPIE           (1 << 1)
/* Both TXP and RXP active */
#define SPI_IER_DXPIE           (1 << 2)
/* End Of Transfer (EOT) (full transfer sequence completed - based on TSIZE value) */
/* Master mode suspended (SUSP) */
/* TxFIFO transmission complete (TxFIFO empty) */
#define SPI_IER_EOTIE           (1 << 3)
/* Transmission Transfer Filled */
#define SPI_IER_TXTFIE          (1 << 4)
/* Underrun */
#define SPI_IER_UDRIE           (1 << 5)
/* Overrun */
#define SPI_IER_OVRIE           (1 << 6)  /* OVR Interrupt Enable */
/* CRC Error */
#define SPI_IER_CRCEIE          (1 << 7)
/* TI Frame Format Error Interrupt Enable */
#define SPI_IER_TIFREIE         (1 << 8)
/* Mode Fault Interrupt Enable */
#define SPI_IER_MODFIE          (1 << 9)
/* Additional number of transactions reload interrupt enable */
#define SPI_IER_TSERFIE         (1 << 10)

// -----------------------------------------------------------------------------------------
/**
 * @brief SPI/I2S status register (SPIx_SR)
 */
#define SPI_SR(spi_base)            MMIO32((spi_base) + 0x14)

/**
 * @brief Rx-packet available
 * 0: RxFIFO is empty or a not complete data packet is received
 * 1: RxFIFO contains at least 1 data packet
 */
#define SPI_SR_RXP              (1 << 0)

/**
 * @brief Tx-packet space available
 * 0: there is not enough space to locate next data packet at TxFIFO
 * 1: TxFIFO has enough free location to host 1 data packet
 */
#define SPI_SR_TXP              (1 << 1)

/**
 * @brief Duplex packet
 * 0: TxFIFO is Full and/or RxFIFO is Empty
 * 1: Both TxFIFO has space for write and RxFIFO contains for read a single packet at least
 */
#define SPI_SR_DXP              (1 << 2)

/**
 * @brief End of transfer
 */
#define SPI_SR_EOT              (1 << 3)

/**
 * @brief Transmission transfer filled
 */
#define SPI_SR_TXTF             (1 << 4)

/**
 * @brief Underrun at slave transmission mode
 */
#define SPI_SR_UDR              (1 << 5)

/**
 * @brief Overrun
 */
#define SPI_SR_OVR              (1 << 6)

/**
 * @brief CRC error
 */
#define SPI_SR_CRCE             (1 << 7)

/**
 * @brief TI frame format error
 */
#define SPI_SR_TIFRE            (1 << 8)

/**
 * @brief Mode fault
 */
#define SPI_SR_MODF             (1 << 9)

/**
 * @brief Additional number of SPI data to be transacted was reload
 */
#define SPI_SR_TSERF            (1 << 10)

/**
 * @brief Suspension status
 */
#define SPI_SR_SUSP             (1 << 11)

/**
 * @brief TxFIFO transmission complete
 */
#define SPI_SR_TXC              (1 << 12)

/**
 * @brief RxFIFO packing level
 */
#define SPI_SR_RXPLVL_MASK      0x3
#define SPI_SR_RXPLVL_SHIFT     13
#define SPI_SR_RXPLVL_0_FRAME   0
#define SPI_SR_RXPLVL_1_FRAME   1
#define SPI_SR_RXPLVL_2_FRAME   2
#define SPI_SR_RXPLVL_3_FRAME   3

/**
 * @brief RxFIFO word not empty
 * 0: less than four bytes of RxFIFO space is occupied by data
 * 1: at least four bytes of RxFIFO space is occupied by data
 */
#define SPI_SR_RXWNE            (1 << 15)

/**
 * @brief Number of data frames remaining in current TSIZE session
 */
#define SPI_SR_CTSIZE_MASK      0xFFFF
#define SPI_SR_CTSIZE_SHIFT     16

// -----------------------------------------------------------------------------------------
/**
 * @brief SPI/I2S interrupt/status flags clear register (SPIx_IFCR)
 */
#define SPI_IFCR(spi_base)          MMIO32((spi_base) + 0x18)
#define SPI_IFCR_EOTC           (1 << 3)    /* End of transfer flag clear */
#define SPI_IFCR_TXTFC          (1 << 4)    /* Transmission Transfer Filled flag clear */
#define SPI_IFCR_UDRC           (1 << 5)    /* Underrun flag clear */
#define SPI_IFCR_OVRC           (1 << 6)    /* Overrun flag clear */
#define SPI_IFCR_CRCEC          (1 << 7)    /* CRC error flag clear */
#define SPI_IFCR_TIFREC         (1 << 8)    /* TI frame format error flag clear */
#define SPI_IFCR_MODFC          (1 << 9)    /* Mode fault flag clear */
#define SPI_IFCR_TSERFC         (1 << 10)   /* TSERFC flag clear */
#define SPI_IFCR_SUSPC          (1 << 11)   /* SUSPend flag clear */

// -----------------------------------------------------------------------------------------
/**
 * @brief SPI/I2S transmit data register (SPIx_TXDR)
 * The register serves as an interface with TxFIFO. A write to it accesses TxFIFO.

Note: data is always right-aligned. Unused bits are ignored when writing to the register,
and read as zero when the register is read.

Note: DR can be accessed
* byte-wise (8-bit access): in this case only one data-byte is written by single access.
* halfword-wise (16 bit access):in this case 2 data-bytes or 1 halfword-data can be written by single access.
* word-wise (32 bit access): In this case 4 data-bytes or 2 halfword-data or word-data can be written by single access.

Write access of this register less than the configured data size is forbidden.
 */
#define SPI_TXDR(spi_base)              MMIO32((spi_base) + 0x20)
#define SPI_TXDR_BYTE(spi_base)         MMIO8((spi_base) + 0x20)
#define SPI_TXDR_HALF_WORD(spi_base)    MMIO16((spi_base) + 0x20)
#define SPI_TXDR_WORD(spi_base)         MMIO32((spi_base) + 0x20)

// -----------------------------------------------------------------------------------------
/**
 * @brief SPI/I2S receive data register (SPIx_RXDR)
 * The register serves as an interface with RxFIFO. A write to it accesses RxFIFO.
 * Note: Data is always right-aligned. Unused bits are read as zero when the register is read.
 * Writing to the register is ignored.

DR can be accessed
* byte-wise (8-bit access): in this case only one data-byte is read by single access.
* halfword-wise (16 bit access) in this case 2 data-bytes or 1 halfword-data can be read by single access
* word-wise (32 bit access). In this case 4 data-bytes or 2 halfword-data or word-data can be read by single access.

Read access of this register less than the configured data size is forbidden.
 */
#define SPI_RXDR(spi_base)              MMIO32((spi_base) + 0x30)
#define SPI_RXDR_BYTE(spi_base)         MMIO8((spi_base) + 0x30)
#define SPI_RXDR_HALF_WORD(spi_base)    MMIO16((spi_base) + 0x30)
#define SPI_RXDR_WORD(spi_base)         MMIO32((spi_base) + 0x30)

// -----------------------------------------------------------------------------------------
/**
 * @brief SPI polynomial register (SPIx_CRCPOLY)
 * This register contains the polynomial for the CRC calculation.
 * The default 9-bit polynomial setting 0x107 corresponds to default 8-bit setting of DSIZE.
 * It is compatible with setting 0x07 used at some other ST products with fixed length of the
 * polynomial string where the most significant bit of the string is always kept hidden.
 * Length of the polynomial is given by the most significant bit of the value stored at this
 * register. It has to be set greater than DSIZE. CRC33_17 bit has to be set additionally with
 * CRCPOLY register when DSIZE is configured to maximum 32-bit or 16-bit size and CRC is
 * enabled (to keep polynomial length grater than data size).
 * Bits 31-16 are reserved at the peripheral instances with data size limited to 16-bit.
 * There is no constrain when 32-bit access is applied at these addresses.
 * Reserved bits 31-16 are always read zero while any write to them is ignored.
 */
#define SPI_CRCPOLY(spi_base)       MMIO32((spi_base) + 0x40)

// -----------------------------------------------------------------------------------------
/**
 * @brief SPI transmitter CRC register (SPIx_TXCRC)
 * When CRC calculation is enabled, the TXCRC[31:0] bits contain the computed CRC value
 * of the subsequently transmitted bytes. CRC calculation is initialized when the CRCEN bit of
 * SPI_CR1 is written to 1 or when a data block is transacted completely.
 * The CRC is calculated serially using the polynomial programmed in the SPI_CRCPOLY register.
 * The number of bits considered at calculation depends on SPI_CRCPOLY register and
 * CRCSIZE bits settings at SPI_CFG1 register.
 */
#define SPI_TXCRC(spi_base)         MMIO32((spi_base) + 0x44)

// -----------------------------------------------------------------------------------------
/**
 * @brief SPI receiver CRC register (SPIx_RXCRC)
 * When CRC calculation is enabled, the RXCRC[31:0] bits contain the computed CRC value
 * of the subsequently received bytes. CRC calculation is initialized when the CRCEN bit of
 * SPI_CR1 is written to 1 or when a data block is transacted completely.
 * The CRC is calculated serially using the polynomial programmed in the SPI_CRCPOLY register.
 * The number of bits considered at calculation depends on SPI_CRCPOLY register and
 * CRCSIZE bits settings at SPI_CFG1 register.
 */
#define SPI_RXCRC(spi_base)         MMIO32((spi_base) + 0x48)

// -----------------------------------------------------------------------------------------
/**
 * @brief SPI underrun data register (SPIx_UDRDR)
 * The register is taken into account at slave mode and at underrun condition only. The
 * number of bits considered depends on DSIZE bit settings at SPI_CFG1 register. Underrun
 * condition handling depends on setting if UDRDET and UDRCFG bits at SPI_CFG1 register.
 * Bits 31-16 are reserved at the peripheral instances with data size limited to 16-bit.
 * There is no constrain when 32-bit access is applied at these addresses.
 * Reserved bits 31-16 are always read zero while any write to them is ignored.
 */
#define SPI_UDRDR(spi_base)         MMIO32((spi_base) + 0x4C)

/* ---- SPI/I2S configuration register (SPIx_I2SCFGR) ---- */
#define SPI_I2SCFGR(spi_base)       MMIO32((spi_base) + 0x50)

/**
 * @brief I2S mode selection
 * 0: SPI mode is selected, 1: I2S/PCM mode is selected
 */
#define SPI_I2SCFGR_I2SMOD          (1 << 0)

/**
 * @brief I2S configuration mode
 */
#define SPI_I2SCFGR_I2SCFG_MASK                 0x7
#define SPI_I2SCFGR_I2SCFG_SHIFT                0x1
#define SPI_I2SCFGR_I2SCFG_SLAVE_TRANSMIT       0
#define SPI_I2SCFGR_I2SCFG_SLAVE_RECEIVE        1
#define SPI_I2SCFGR_I2SCFG_MASTER_TRANMIT       2
#define SPI_I2SCFGR_I2SCFG_MASTER_RECEIVE       3
#define SPI_I2SCFGR_I2SCFG_SLAVE_FULL_DUPLEX    4
#define SPI_I2SCFGR_I2SCFG_MASTER_FULL_DUPLEX   5

/**
 * @brief I2S standard selection
 */
#define SPI_I2SCFGR_I2SSTD_MASK                 0x3
#define SPI_I2SCFGR_I2SSTD_SHIFT                0x4
#define SPI_I2SCFGR_I2SSTD_PHILIPS              0  /* 00: I2S Philips standard. */
#define SPI_I2SCFGR_I2SSTD_MSB                  1  /* 01: MSB justified standard (left justified) */
#define SPI_I2SCFGR_I2SSTD_LSB                  2  /* 10: LSB justified standard (right justified) */
#define SPI_I2SCFGR_I2SSTD_PCM                  3  /* 11: PCM standard */

/**
 * @brief PCM frame synchronization
 * 0: short frame synchronization
 * 1: long frame synchronization
 */
#define SPI_I2SCFGR_PCMSYNC     (1 << 7)

/**
 * @brief Data length to be transferred
 */
#define SPI_I2SCFGR_DATLEN_MASK         0x3
#define SPI_I2SCFGR_DATLEN_SHIFT        0x8
#define SPI_I2SCFGR_DATLEN_16BITS       0  /* 00: 16-bit data length */
#define SPI_I2SCFGR_DATLEN_24BITS       1  /* 01: 24-bit data length */
#define SPI_I2SCFGR_DATLEN_32BITS       2  /* 02: 32-bit data length */

/**
 * @brief Channel length (number of bits per audio channel)
 * 0: 16-bit wide
 * 1: 32-bit wide
 * The bit write operation has a meaning only if DATLEN = 00 otherwise the channel length is fixed to
 * 32-bit by hardware whatever the value filled in.
 */
#define SPI_I2SCFGR_CHLEN       (1 << 10)

/**
 * @brief Serial audio clock polarity
 * 0: the signals generated by the SPI/I2S (i.e. SDO and WS) are changed on the falling edge of CK
 * and the signals received by the SPI/I2S (i.e. SDI and WS) are read of the rising edge of CK.
 * 1: the signals generated by the SPI/I2S (i.e. SDO and WS) are changed on the rising edge of CK
 * and the signals received by the SPI/I2S (i.e. SDI and WS) are read of the falling edge of CK.
 */
#define SPI_I2SCFGR_CKPOL       (1 << 11)

/**
 * @brief Fixed channel length in slave
 * 0: the channel length in slave mode is different from 16 or 32 bits (CHLEN not taken into account)
 * 1: the channel length in slave mode is supposed to be 16 or 32 bits (according to CHLEN)
 */
#define SPI_I2SCFGR_FIXCH       (1 << 12)

/**
 * @brief Word select inversion
 *
 * This bit is used to invert the default polarity of WS signal.
 *
 * 0: in I2S Philips standard, Left channel is transfered when WS is low, and right channel when WS is high.
 * In MSB or LSB justified mode, Left channel is transfered when WS is high, and right channel when WS is low.
 * In PCM mode the start of frame is indicated by a rising edge.
 *
 * 1: in I2S Philips standard, Left channel is transfered when WS is high, and right channel when WS is low.
 * In MSB or LSB justified mode, Left channel is transfered when WS is low, and right channel when WS is high.
 * In PCM mode the start of frame is indicated by a falling edge.
 */
#define SPI_I2SCFGR_WSINV       (1 << 13)

/**
 * @brief Data format
 * 0: the data inside the SPI_RXDR or SPI_TXDR are right aligned
 * 1: the data inside the SPI_RXDR or SPI_TXDR are left aligned.
 */
#define SPI_I2SCFGR_DATFMT      (1 << 14)

/**
 * @brief I2S linear prescaler
 * I2SDIV can take any values except the value 1, when ODD is also equal to 1.
 */
#define SPI_I2SCFGR_I2SDIV_MASK     0xFF
#define SPI_I2SCFGR_I2SDIV_SHIFT    16

/**
 * @brief Odd factor for the prescaler
 *
 * 0: Real divider value is = I2SDIV *2
 * 1: Real divider value is = (I2SDIV * 2) + 1
 */
#define SPI_I2SCFGR_ODD         (1 << 24)

/**
 * @brief Master clock output enable
 * 0: Master clock output is disabled
 * 1: Master clock output is enabled
 */
#define SPI_I2SCFGR_MCKOE       (1 << 25)

BEGIN_DECLS

void spi_reset(uint32_t spi_peripheral);
void spi_enable(uint32_t spi);
void spi_disable(uint32_t spi);
uint16_t spi_clean_disable(uint32_t spi);

void spi_write_byte(uint32_t spi, uint8_t data);
void spi_write_half_word(uint32_t spi, uint16_t data);
void spi_write_word(uint32_t spi, uint32_t data);
void spi_send_byte(uint32_t spi, uint8_t data);
void spi_send_half_word(uint32_t spi, uint16_t data);
void spi_send_word(uint32_t spi, uint32_t data);

uint8_t spi_read_byte(uint32_t spi);
uint16_t spi_read_half_word(uint32_t spi);
uint32_t spi_read_word(uint32_t spi);

uint8_t spi_xfer_byte(uint32_t spi, uint8_t data);
uint16_t spi_xfer_half_word(uint32_t spi, uint16_t data);
uint32_t spi_xfer_word(uint32_t spi, uint32_t data);
void spi_set_transfer_size(uint32_t spi, uint16_t size);
void spi_master_transfer_start(uint32_t spi);
void spi_master_transfer_suspend(uint32_t spi);
// void spi_set_bidirectional_mode(uint32_t spi);
// void spi_set_unidirectional_mode(uint32_t spi);
// void spi_set_bidirectional_receive_only_mode(uint32_t spi);
// void spi_set_bidirectional_transmit_only_mode(uint32_t spi);
// void spi_set_receive_only_mode(uint32_t spi);

void spi_set_full_duplex_mode(uint32_t spi);
void spi_set_simplex_transmitter_mode(uint32_t spi);
void spi_set_simplex_receiver_mode(uint32_t spi);
void spi_set_half_duplex_mode(uint32_t spi);

void spi_enable_crc(uint32_t spi);
void spi_disable_crc(uint32_t spi);
// void spi_set_next_tx_from_buffer(uint32_t spi);
// void spi_set_next_tx_from_crc(uint32_t spi);

void spi_disable_software_slave_management(uint32_t spi);
void spi_enable_software_slave_management(uint32_t spi);
void spi_set_nss_high(uint32_t spi);
void spi_set_nss_low(uint32_t spi);
void spi_send_lsb_first(uint32_t spi);
void spi_send_msb_first(uint32_t spi);
void spi_set_baudrate_prescaler(uint32_t spi, uint8_t baudrate);
uint8_t spi_get_baudrate_prescaler(uint32_t spi);
void spi_set_master_mode(uint32_t spi);
void spi_set_slave_mode(uint32_t spi);
void spi_set_clock_polarity_1(uint32_t spi);
void spi_set_clock_polarity_0(uint32_t spi);
void spi_set_clock_phase_1(uint32_t spi);
void spi_set_clock_phase_0(uint32_t spi);
void spi_enable_tx_buffer_empty_interrupt(uint32_t spi);
void spi_disable_tx_buffer_empty_interrupt(uint32_t spi);
void spi_enable_rx_buffer_not_empty_interrupt(uint32_t spi);
void spi_disable_rx_buffer_not_empty_interrupt(uint32_t spi);
// void spi_enable_error_interrupt(uint32_t spi);
// void spi_disable_error_interrupt(uint32_t spi);
void spi_enable_ss_output(uint32_t spi);
void spi_disable_ss_output(uint32_t spi);
void spi_enable_tx_dma(uint32_t spi);
void spi_disable_tx_dma(uint32_t spi);
bool spi_is_tx_dma_enabled(uint32_t spi);
void spi_enable_rx_dma(uint32_t spi);
void spi_disable_rx_dma(uint32_t spi);
bool spi_is_rx_dma_enabled(uint32_t spi);
void spi_set_standard_mode(uint32_t spi, uint8_t mode);
void spi_set_data_size(uint32_t spi, uint32_t size);
void spi_set_fifo_threshold_level(uint32_t spi, uint32_t level);
END_DECLS

#endif
