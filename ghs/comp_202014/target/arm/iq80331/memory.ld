
MEMORY {
    dram_rsvd1   : ORIGIN = 0x00000000, LENGTH = 0x1000
    dram_memory  : ORIGIN = .,	 	LENGTH = 16M-0x1000
    dram_rsvd2   : ORIGIN = ., 	        LENGTH = 0

    flash_rsvd1  : ORIGIN = 0xc0000000, LENGTH = 256K
    flash_memory : ORIGIN = .,          LENGTH = 8M-256K-128K
    flash_rsvd2  : ORIGIN = .,          LENGTH = 128K
}

