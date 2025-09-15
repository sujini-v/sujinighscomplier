
MEMORY {

// 32MB of dram starting at 0xa0000000

    dram_rsvd1   : ORIGIN = 0xa0000000, LENGTH = 128K
    dram_memory  : ORIGIN = .,	 	LENGTH = 32M-128K
    dram_rsvd2   : ORIGIN = ., 	        LENGTH = 0

// 8MB of flash starting at 0x00000000

    flash_rsvd1  : ORIGIN = 0x00000000, LENGTH = 256K
    flash_memory : ORIGIN = .,          LENGTH = 8M-256K-128K
    flash_rsvd2  : ORIGIN = .,          LENGTH = 128K

}

