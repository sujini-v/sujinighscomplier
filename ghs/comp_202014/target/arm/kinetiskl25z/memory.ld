
MEMORY {
    dram_rsvd1   : ORIGIN = 0x1ffff000, LENGTH = 0
    dram_memory  : ORIGIN = .,	        LENGTH = 16K
    dram_rsvd2   : ORIGIN = ., 	        LENGTH = 0

    flash_rsvd1  : ORIGIN = 0x00000000, LENGTH = 0x800
    flash_memory : ORIGIN = .,          LENGTH = 128K - 0x800
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0
}
