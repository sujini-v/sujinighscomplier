
MEMORY {

// 8KB of SRAM starting at 0x10000000

    dram_rsvd1   : ORIGIN = 0x10000000, LENGTH = 0
    dram_memory  : ORIGIN = .,	 	LENGTH = 8K
    dram_rsvd2   : ORIGIN = ., 		LENGTH = 0

// No Flash but compiler expects flash_rsvd1

    flash_rsvd1  : ORIGIN = 0x00000000, LENGTH = 0
    flash_memory : ORIGIN = .,          LENGTH = 0
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0

}

