
MEMORY {

// minimal configuration of 16MB of dram starting at 0x00000000

    dram_rsvd1   : ORIGIN = 0x00000000, LENGTH = 32K
    dram_memory  : ORIGIN = .,	 	LENGTH = 16M-32K
    dram_rsvd2   : ORIGIN = ., 	        LENGTH = 0

// minimal configuration of 4 MB of flash starting at 0x50000000

    flash_rsvd1  : ORIGIN = 0x50000000, LENGTH = 0
    flash_memory : ORIGIN = .,          LENGTH = 4M
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0

}

