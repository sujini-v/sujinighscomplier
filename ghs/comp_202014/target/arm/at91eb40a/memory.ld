
MEMORY {

// 128KB of dram starting at 0x00000000

    dram_rsvd1   : ORIGIN = 0x00000000, LENGTH = 8K
    dram_memory  : ORIGIN = .,	 	LENGTH = 256K-8K
    dram_rsvd2   : ORIGIN = ., 	        LENGTH = 0

// 2M of flash starting at 0x01000000

    flash_rsvd1  : ORIGIN = 0x01000000, LENGTH = 1M
    flash_memory : ORIGIN = .,          LENGTH = 2M-1M
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0

}

