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
static inline void flash_set_program_size(uint32_t bank, uint32_t psize)
{
    FLASH_CR(bank) &= ~(FLASH_CR_PROGRAM_MASK << FLASH_CR_PROGRAM_SHIFT);
    FLASH_CR(bank) |= psize << FLASH_CR_PROGRAM_SHIFT;
}

/**
 * @brief Unlock the Flash Program and Erase Controller
 * This enables write access to the Flash memory. It is locked by default on
 * reset
 * @param bank FLASH_BANK1 or FLASH_BANK2
 */
void flash_unlock(uint32_t bank)
{
	/* Authorize the FPEC access. */
	FLASH_KEYR(bank) = FLASH_KEYR_KEY1;
	FLASH_KEYR(bank) = FLASH_KEYR_KEY2;
}

/**
 * @brief Lock the Flash Program and Erase Controller
 * Used to prevent spurious writes to FLASH.
 * @param bank FLASH_BANK1 or FLASH_BANK2
 */
void flash_lock(uint32_t bank)
{
	FLASH_CR(bank) |= FLASH_CR_LOCK;
}

/**
 * @brief The bit number for EOP moves sometimes,
 * but it's always a write 1 to clear
 * @param bank FLASH_BANK1 or FLASH_BANK2
 */
void flash_clear_eop_flag(uint32_t bank)
{
	FLASH_SR(bank) |= FLASH_SR_EOP;
}

/**
 * @brief Set the Number of Wait States.
 * Used to match the system clock to the FLASH memory access time. See the
 * programming manual for more information on clock speed ranges. The latency must
 * be changed to the appropriate value before any increase in clock
 * speed, or after any decrease in clock speed.
 * @param bank FLASH_BANK1 or FLASH_BANK2
 * @param ws ws values from @ref flash_latency.
 */
void flash_set_ws(uint32_t bank, uint32_t ws)
{
	uint32_t reg32;

	reg32 = FLASH_ACR(bank);
	reg32 &= ~(FLASH_ACR_LATENCY_MASK << FLASH_ACR_LATENCY_SHIFT);
	reg32 |= (ws << FLASH_ACR_LATENCY_SHIFT);
	FLASH_ACR(bank) = reg32;
}

void flash_unlock_option_bytes(uint32_t bank)
{
	FLASH_OPTKEYR(bank) = FLASH_OPTKEYR_KEY1;
	FLASH_OPTKEYR(bank) = FLASH_OPTKEYR_KEY2;
}

/*---------------------------------------------------------------------------*/
/** @brief Wait until Last Operation has Ended

This loops indefinitely until an operation (write or erase) has completed by
testing the busy flag.
*/
void flash_wait_for_last_operation(uint32_t bank) {
    flash_pipeline_stall();
    while ((FLASH_SR(bank) & FLASH_SR_BSY) == FLASH_SR_BSY) {}
}

/**
 * @brief Lock the Option Byte Access
 * This disables write access to the option bytes. It is locked by default on
 * reset.
 * @param bank FLASH_BANK1 or FLASH_BANK2
 */
void flash_lock_option_bytes(uint32_t bank) {
    FLASH_OPTCR(bank) |= FLASH_OPTCR_OPTLOCK;
}

void flash_erase_sector(uint32_t bank, uint8_t sector, uint32_t program_size) {
    flash_wait_for_last_operation(bank);
    flash_unlock(bank);
    flash_set_program_size(bank, program_size);

    /** Enable sector erase */
    FLASH_CR(bank) &= ~(FLASH_CR_SNB_MASK << FLASH_CR_SNB_SHIFT);
    FLASH_CR(bank) |= (sector & FLASH_CR_SNB_MASK) << FLASH_CR_SNB_SHIFT;
    FLASH_CR(bank) |= FLASH_CR_START;		/* Trigger the erase. */
    flash_wait_for_last_operation(bank);
    FLASH_CR(bank) &= ~(FLASH_CR_SNB_MASK << FLASH_CR_SNB_SHIFT); /* Disable sector erase. */
    flash_lock(bank);
}

void flash_erase_all_sectors(uint32_t bank, uint32_t program_size) {
    flash_wait_for_last_operation(bank);
    flash_unlock(bank);
    flash_set_program_size(bank, program_size);

    FLASH_CR(bank) |= FLASH_CR_BER;		/* Enable mass erase. */
    FLASH_CR(bank) |= FLASH_CR_START;   /* Trigger the erase. */

    flash_wait_for_last_operation(bank);
    FLASH_CR(bank) &= ~FLASH_CR_BER;		/* Disable mass erase. */
    flash_lock(bank);
}

/*---------------------------------------------------------------------------*/
/** @brief Program a 64 bit Word to FLASH

This performs all operations necessary to program a 64 bit word to FLASH memory.
The program error flag should be checked separately for the event that memory
was not properly erased.

@param[in] address Starting address in Flash.
@param[in] data Double word to write
*/

void flash_program_double_word(uint32_t bank, uint32_t address, const uint64_t* data, uint32_t len)
{
    /* Ensure that all flash operations are complete. */
    flash_wait_for_last_operation(bank);
    flash_unlock(bank);
    flash_set_program_size(bank, FLASH_CR_PROGRAM_X64);

    /* Enable writes to flash. */
    FLASH_CR(bank) |= FLASH_CR_PG;
    flash_wait_for_last_operation(bank);

    /* Program the double_word. */
    for (uint32_t i = 0; i < len; i++) {
        MMIO64(address + (i << FLASH_CR_PROGRAM_X64)) = data[i];
        flash_wait_for_last_operation(bank);
    }

    FLASH_CR(bank) |= FLASH_CR_FW;
    flash_wait_for_last_operation(bank);
    /* Disable writes to flash. */
    FLASH_CR(bank) &= ~(FLASH_CR_PG | FLASH_CR_FW);
    flash_lock(bank);
}

/*---------------------------------------------------------------------------*/
/** @brief Program a 32 bit Word to FLASH

This performs all operations necessary to program a 32 bit word to FLASH memory.
The program error flag should be checked separately for the event that memory
was not properly erased.

@param[in] address Starting address in Flash.
@param[in] data word to write
*/

void flash_program_word(uint32_t bank, uint32_t address, const uint32_t* data, uint32_t len)
{
    /* Ensure that all flash operations are complete. */
    flash_wait_for_last_operation(bank);
    flash_unlock(bank);
    flash_set_program_size(bank, FLASH_CR_PROGRAM_X32);

    /* Enable writes to flash. */
    FLASH_CR(bank) |= FLASH_CR_PG;
    flash_wait_for_last_operation(bank);

    /* Program the double_word. */
    for (uint32_t i = 0; i < len; i++) {
        MMIO32(address + (i << FLASH_CR_PROGRAM_X32)) = data[i];
        flash_wait_for_last_operation(bank);
    }

    FLASH_CR(bank) |= FLASH_CR_FW;
    flash_wait_for_last_operation(bank);
    /* Disable writes to flash. */
    FLASH_CR(bank) &= ~(FLASH_CR_PG | FLASH_CR_FW);
    flash_lock(bank);
}

/*---------------------------------------------------------------------------*/
/** @brief Program a Half Word to FLASH

This performs all operations necessary to program a 16 bit word to FLASH memory.
The program error flag should be checked separately for the event that memory
was not properly erased.

@param[in] address Starting address in Flash.
@param[in] data half word to write
*/

void flash_program_half_word(uint32_t bank, uint32_t address, const uint16_t* data, uint32_t len)
{
    /* Ensure that all flash operations are complete. */
    flash_wait_for_last_operation(bank);
    flash_unlock(bank);
    flash_set_program_size(bank, FLASH_CR_PROGRAM_X16);

    /* Enable writes to flash. */
    FLASH_CR(bank) |= FLASH_CR_PG;
    flash_wait_for_last_operation(bank);

    /* Program the double_word. */
    for (uint32_t i = 0; i < len; i++) {
        MMIO16(address + (i << FLASH_CR_PROGRAM_X16)) = data[i];
        flash_wait_for_last_operation(bank);
    }

    FLASH_CR(bank) |= FLASH_CR_FW;
    flash_wait_for_last_operation(bank);
    /* Disable writes to flash. */
    FLASH_CR(bank) &= ~(FLASH_CR_PG | FLASH_CR_FW);
    flash_lock(bank);
}

/*---------------------------------------------------------------------------*/
/** @brief Program an 8 bit Byte to FLASH

This performs all operations necessary to program an 8 bit byte to FLASH memory.
The program error flag should be checked separately for the event that memory
was not properly erased.

@param[in] address Starting address in Flash.
@param[in] data byte to write
*/

void flash_program_byte(uint32_t bank, uint32_t address, const uint8_t* data, uint32_t len)
{
    /* Ensure that all flash operations are complete. */
    flash_wait_for_last_operation(bank);
    flash_unlock(bank);
    flash_set_program_size(bank, FLASH_CR_PROGRAM_X8);

    /* Enable writes to flash. */
    FLASH_CR(bank) |= FLASH_CR_PG;
    flash_wait_for_last_operation(bank);

    /* Program the double_word. */
    for (uint32_t i = 0; i < len; i++) {
        MMIO8(address + i) = data[i];
        flash_wait_for_last_operation(bank);
    }
    FLASH_CR(bank) |= FLASH_CR_FW;
    flash_wait_for_last_operation(bank);
    /* Disable writes to flash. */
    FLASH_CR(bank) &= ~(FLASH_CR_PG | FLASH_CR_FW);
    flash_lock(bank);
}
