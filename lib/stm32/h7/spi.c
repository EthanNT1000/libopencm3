#include <libopencm3/stm32/spi.h>

/**
 * @brief SPI Data Write.
 * Data is written to the SPI interface.
 * @param spi SPI peripheral identifier
 * @param data Data to write
 */
void spi_write_byte(uint32_t spi, uint8_t data) {
    SPI_TXDR_BYTE(spi) = data;
}

/**
 * @brief SPI Data Write.
 * Data is written to the SPI interface.
 * @param spi SPI peripheral identifier
 * @param data Data to write
 */
void spi_write_half_word(uint32_t spi, uint16_t data) {
    SPI_TXDR_HALF_WORD(spi) = data;
}

/**
 * @brief SPI Data Write.
 * Data is written to the SPI interface.
 * @param spi SPI peripheral identifier
 * @param data Data to write
 */
void spi_write_word(uint32_t spi, uint32_t data) {
    SPI_TXDR_WORD(spi) = data;
}

/**
 * @brief SPI Data Write with Blocking.
 * Data is written to the SPI interface if TX FIFO is available

 * @param spi SPI peripheral identifier
 * @param data Data to write
 */
void spi_send_byte(uint32_t spi, uint8_t data) {
    while (!(SPI_SR(spi) & SPI_SR_TXP));  // wait until TX fifo available
    SPI_TXDR_BYTE(spi) = data;
}

/**
 * @brief SPI Data Write with Blocking.
 * Data is written to the SPI interface if TX FIFO is available

 * @param spi SPI peripheral identifier
 * @param data Data to write
 */
void spi_send_half_word(uint32_t spi, uint16_t data) {
    while (!(SPI_SR(spi) & SPI_SR_TXP));  // wait until TX fifo available
    SPI_TXDR_HALF_WORD(spi) = data;
}

/**
 * @brief SPI Data Write with Blocking.
 * Data is written to the SPI interface if TX FIFO is available

 * @param spi SPI peripheral identifier
 * @param data Data to write
 */
void spi_send_word(uint32_t spi, uint32_t data) {
    while (!(SPI_SR(spi) & SPI_SR_TXP));  // wait until TX fifo available
    SPI_TXDR_WORD(spi) = data;
}

/**
 * @brief SPI Data read.
 * Read the data from the SPI interface.
 * @param spi SPI peripheral identifier
 * @return uint8_t Data to read
 */
uint8_t spi_read_byte(uint32_t spi) {
    while (!(SPI_SR(spi) & SPI_SR_RXP));  // RxFIFO not empty
    return SPI_RXDR_BYTE(spi);
}

/**
 * @brief SPI Data read.
 * Read the data from the SPI interface.
 * @param spi SPI peripheral identifier
 * @return uint8_t Data to read
 */
uint16_t spi_read_half_word(uint32_t spi) {
    while (!(SPI_SR(spi) & SPI_SR_RXP));  // RxFIFO not empty
    return SPI_RXDR_HALF_WORD(spi);
}

/**
 * @brief SPI Data read.
 * Read the data from the SPI interface.
 * @param spi SPI peripheral identifier
 * @return uint8_t Data to read
 */
uint32_t spi_read_word(uint32_t spi) {
    while (!(SPI_SR(spi) & SPI_SR_RXP));  // RxFIFO not empty
    return SPI_RXDR_WORD(spi);
}

/**
 * @brief SPI data transfer
 * Write and read the data to SPI interface
 * @param spi SPI peripheral identifier
 * @param data Data to write
 * @return uint8_t Data to read
 */
uint8_t spi_xfer_byte(uint32_t spi, uint8_t data) {
    spi_send_byte(spi, data);
    return spi_read_byte(spi);
}

/**
 * @brief SPI data transfer
 * Write and read the data to SPI interface
 * @param spi SPI peripheral identifier
 * @param data Data to write
 * @return uint16_t Data to read
 */
uint16_t spi_xfer_half_word(uint32_t spi, uint16_t data) {
    spi_send_half_word(spi, data);
    return spi_read_half_word(spi);
}

/**
 * @brief SPI data transfer
 * Write and read the data to SPI interface
 * @param spi SPI peripheral identifier
 * @param data Data to write
 * @return uint32_t Data to read
 */
uint32_t spi_xfer_word(uint32_t spi, uint32_t data) {
    spi_send_word(spi, data);
    return spi_read_word(spi);
}

/**
 * @brief Set SPI transfer data size
 * SPI must be disabled while calling this API
 *
 * @param spi SPI peripheral identifier
 * @param size SPI tansfer data size
 */
void spi_set_transfer_size(uint32_t spi, uint16_t size) {
    SPI_CR2(spi) = (SPI_CR2(SPI5) & ~(SPI_CR2_TSIZE_MASK)) | size;
}

/**
 * @brief Start SPI master data transfer
 * @param spi SPI peripheral identifier
 */
void spi_master_transfer_start(uint32_t spi) {
    SPI_CR1(spi) |= SPI_CR1_CSTART;
}

/**
 * @brief Suspend SPI master data transfer
 * @param spi SPI peripheral identifier
 */
void spi_master_transfer_suspend(uint32_t spi) {
    SPI_CR1(spi) |= SPI_CR1_CSUSP;
}

/**
 * @brief SPI communication mode
 * Set the communication mode to simplex transmitter.
 * @param spi SPI peripheral identifier
 */
void spi_set_simplex_transmitter_mode(uint32_t spi) {
    uint32_t value = SPI_CFG2(spi);
    value &= ~(SPI_CFG2_COMM_MASK << SPI_CFG2_COMM_SHIFT);
    value |= (SPI_CFG2_COMM_SIMPLEX_TRANS << SPI_CFG2_COMM_SHIFT);
    SPI_CFG2(spi) = value;
}

/**
 * @brief SPI communication mode
 * Set the communication mode to simplex receiver.
 * @param spi SPI peripheral identifier
 */
void spi_set_simplex_receiver_mode(uint32_t spi) {
    uint32_t value = SPI_CFG2(spi);
    value &= ~(SPI_CFG2_COMM_MASK << SPI_CFG2_COMM_SHIFT);
    value |= (SPI_CFG2_COMM_SIMPLEX_RECV << SPI_CFG2_COMM_SHIFT);
    SPI_CFG2(spi) = value;
}

/**
 * @brief SPI communication mode
 * Set the communication mode to half duplex.
 * @param spi SPI peripheral identifier
 */
void spi_set_half_duplex_mode(uint32_t spi) {
    uint32_t value = SPI_CFG2(spi);
    value &= ~(SPI_CFG2_COMM_MASK << SPI_CFG2_COMM_SHIFT);
    value |= (SPI_CFG2_COMM_HALF_DUPLEX << SPI_CFG2_COMM_SHIFT);
    SPI_CFG2(spi) = value;
}

/**
 * @brief SPI data size
 * Set the data size of each SPI transfer
 * @param spi SPI peripheral identifier
 * @param size SPI data size
 */
void spi_set_data_size(uint32_t spi, uint32_t size) {
    if (size > SPI_CFG1_DSIZE_32BITS)
        return;
    uint32_t reg32 = SPI_CFG1(spi) & ~(SPI_CFG1_DSIZE_MASK << SPI_CFG1_DSIZE_SHIFT);
    SPI_CFG1(spi) = reg32 | (size << SPI_CFG1_DSIZE_SHIFT);
}

/**
 * @brief SPI FIFO threshold level
 * Set the level of SPI FIFO threshold
 * @param spi SPI peripheral identifier
 * @param level FIFO threshold level
 */
void spi_set_fifo_threshold_level(uint32_t spi, uint32_t level) {
    if (level > SPI_CFG1_FTHLV_16DATA)
        return;
    uint32_t reg32 = SPI_CFG1(spi) & ~(SPI_CFG1_FTHLV_MASK << SPI_CFG1_FTHLV_SHIFT);
    SPI_CFG1(spi) = reg32 | (level << SPI_CFG1_FTHLV_SHIFT);
}
