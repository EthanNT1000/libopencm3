#include <libopencm3/stm32/flash.h>

/*---------------------------------------------------------------------------*/
/** @brief Issue Pipeline Stall

Issue a pipeline stall to make sure all write operations completed.

RM0385: After performing a data write operation and before polling the BSY bit
to be cleared, the software can issue a DSB instruction to guarantee the
completion of a previous data write operation.

*/
static inline void flash_pipeline_stall(void)
{
    __asm__ volatile("dsb":::"memory");
}

/*---------------------------------------------------------------------------*/
/** @brief Set the Program Parallelism Size

Set the programming word width. Note carefully the power supply voltage
restrictions under which the different word sizes may be used. See the
programming manual for more information.
@param[in] psize The programming word width one of: @ref flash_cr_program_width
*/

static inline void flash_set_program_size(uint32_t psize)
{
    FLASH_CR &= ~(FLASH_CR_PROGRAM_MASK << FLASH_CR_PROGRAM_SHIFT);
    FLASH_CR |= psize << FLASH_CR_PROGRAM_SHIFT;
}

/*---------------------------------------------------------------------------*/
/** @brief Wait until Last Operation has Ended

This loops indefinitely until an operation (write or erase) has completed by
testing the busy flag.
*/
void flash_wait_for_last_operation() {
    flash_pipeline_stall();
    while ((FLASH_SR & FLASH_SR_BSY) == FLASH_SR_BSY);
}


void flash_lock_option_bytes() {
    FLASH_OPTCR |= FLASH_OPTCR_OPTLOCK;
}

void flash_erase_all_sectors(uint32_t program_size) {
    flash_wait_for_last_operation();
    flash_unlock();
    flash_set_program_size(program_size);

    FLASH_CR |= FLASH_CR_BER;		/* Enable mass erase. */
    FLASH_CR |= FLASH_CR_START;		/* Trigger the erase. */

    flash_wait_for_last_operation();
    FLASH_CR &= ~FLASH_CR_BER;		/* Disable mass erase. */
    flash_lock();
}

void flash_erase_sector(uint8_t sector, uint32_t program_size) {
    flash_wait_for_last_operation();
    flash_unlock();
    flash_set_program_size(program_size);

    /** Enable sector erase */
    FLASH_CR &= ~(FLASH_CR_SNB_MASK << FLASH_CR_SNB_SHIFT);
    FLASH_CR |= (sector & FLASH_CR_SNB_MASK) << FLASH_CR_SNB_SHIFT;
    FLASH_CR |= FLASH_CR_START;		/* Trigger the erase. */
    flash_wait_for_last_operation();
    FLASH_CR &= ~(FLASH_CR_SNB_MASK << FLASH_CR_SNB_SHIFT); /* Disable sector erase. */
    flash_lock();
}

/*---------------------------------------------------------------------------*/
/** @brief Program a 64 bit Word to FLASH

This performs all operations necessary to program a 64 bit word to FLASH memory.
The program error flag should be checked separately for the event that memory
was not properly erased.

@param[in] address Starting address in Flash.
@param[in] data Double word to write
*/

void flash_program_double_word(uint32_t address, const uint64_t* data, uint32_t len)
{
    /* Ensure that all flash operations are complete. */
    flash_wait_for_last_operation();
    flash_unlock();
    flash_set_program_size(FLASH_CR_PROGRAM_X64);

    /* Enable writes to flash. */
    FLASH_CR |= FLASH_CR_PG;
    flash_wait_for_last_operation();

    /* Program the double_word. */
    for (uint32_t i = 0; i < len; i++) {
        MMIO64(address + (i << FLASH_CR_PROGRAM_X64)) = data[i];
        flash_wait_for_last_operation();
    }

    FLASH_CR |= FLASH_CR_FW;
    flash_wait_for_last_operation();
    /* Disable writes to flash. */
    FLASH_CR &= ~(FLASH_CR_PG | FLASH_CR_FW);
    flash_lock();
}

/*---------------------------------------------------------------------------*/
/** @brief Program a 32 bit Word to FLASH

This performs all operations necessary to program a 32 bit word to FLASH memory.
The program error flag should be checked separately for the event that memory
was not properly erased.

@param[in] address Starting address in Flash.
@param[in] data word to write
*/

void flash_program_word(uint32_t address, const uint32_t* data, uint32_t len)
{
    /* Ensure that all flash operations are complete. */
    flash_wait_for_last_operation();
    flash_unlock();
    flash_set_program_size(FLASH_CR_PROGRAM_X32);

    /* Enable writes to flash. */
    FLASH_CR |= FLASH_CR_PG;
    flash_wait_for_last_operation();

    /* Program the double_word. */
    for (uint32_t i = 0; i < len; i++) {
        MMIO32(address + (i << FLASH_CR_PROGRAM_X32)) = data[i];
        flash_wait_for_last_operation();
    }

    FLASH_CR |= FLASH_CR_FW;
    flash_wait_for_last_operation();
    /* Disable writes to flash. */
    FLASH_CR &= ~(FLASH_CR_PG | FLASH_CR_FW);
    flash_lock();
}

/*---------------------------------------------------------------------------*/
/** @brief Program a Half Word to FLASH

This performs all operations necessary to program a 16 bit word to FLASH memory.
The program error flag should be checked separately for the event that memory
was not properly erased.

@param[in] address Starting address in Flash.
@param[in] data half word to write
*/

void flash_program_half_word(uint32_t address, const uint16_t* data, uint32_t len)
{
    /* Ensure that all flash operations are complete. */
    flash_wait_for_last_operation();
    flash_unlock();
    flash_set_program_size(FLASH_CR_PROGRAM_X16);

    /* Enable writes to flash. */
    FLASH_CR |= FLASH_CR_PG;
    flash_wait_for_last_operation();

    /* Program the double_word. */
    for (uint32_t i = 0; i < len; i++) {
        MMIO16(address + (i << FLASH_CR_PROGRAM_X16)) = data[i];
        flash_wait_for_last_operation();
    }

    FLASH_CR |= FLASH_CR_FW;
    flash_wait_for_last_operation();
    /* Disable writes to flash. */
    FLASH_CR &= ~(FLASH_CR_PG | FLASH_CR_FW);
    flash_lock();
}

/*---------------------------------------------------------------------------*/
/** @brief Program an 8 bit Byte to FLASH

This performs all operations necessary to program an 8 bit byte to FLASH memory.
The program error flag should be checked separately for the event that memory
was not properly erased.

@param[in] address Starting address in Flash.
@param[in] data byte to write
*/

void flash_program_byte(uint32_t address, const uint8_t* data, uint32_t len)
{
    /* Ensure that all flash operations are complete. */
    flash_wait_for_last_operation();
    flash_unlock();
    flash_set_program_size(FLASH_CR_PROGRAM_X8);

    /* Enable writes to flash. */
    FLASH_CR |= FLASH_CR_PG;
    flash_wait_for_last_operation();

    /* Program the double_word. */
    for (uint32_t i = 0; i < len; i++) {
        MMIO8(address + i) = data[i];
        flash_wait_for_last_operation();
    }
    FLASH_CR |= FLASH_CR_FW;
    flash_wait_for_last_operation();
    /* Disable writes to flash. */
    FLASH_CR &= ~(FLASH_CR_PG | FLASH_CR_FW);
    flash_lock();
}
