CONSTANTS {
    sram_size = 0x20000
}
MEMORY {
    dram_rsvd1   : ORIGIN = 0x20000000 - sram_size/2, LENGTH = 0
    dram_memory  : ORIGIN = .,	        LENGTH = sram_size
    dram_rsvd2   : ORIGIN = ., 	        LENGTH = 0

    flash_rsvd1  : ORIGIN = 0x00000000, LENGTH = 0x1000
    flash_memory : ORIGIN = .,          LENGTH = 512K - 0x1000
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0

}
