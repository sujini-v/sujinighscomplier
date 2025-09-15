MEMORY {
    // DRAM
    dram_rsvd1   : ORIGIN = 0x40000000, LENGTH = 0
    dram_memory  : ORIGIN = .,          LENGTH = 1024M
    dram_rsvd2	 : ORIGIN = .,		LENGTH = 0

    // SPI flash, no R/W in global memory space
    flash_rsvd1  : ORIGIN = 0x00000000, LENGTH = 0
    flash_memory : ORIGIN = .,          LENGTH = 16M
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0  
}

