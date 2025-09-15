
MEMORY {

// 16KB of internal RAM starting at 0x40000000

    sram_rsvd1   : ORIGIN = 0x40000000, LENGTH = 0
    sram_memory  : ORIGIN = .,	        LENGTH = 16K - 32
    sram_rsvd2   : ORIGIN = ., 	        LENGTH = 32

// 1MB of SRAM starting at 0x81000000

    dram_rsvd1   : ORIGIN = 0x81000000, LENGTH = 0
    dram_memory  : ORIGIN = .,	 	LENGTH = 1M
    dram_rsvd2   : ORIGIN = ., 		LENGTH = 0

// external flash starting at 0x80000000

    flash_rsvd1  : ORIGIN = 0x80000000, LENGTH = 0
    flash_memory : ORIGIN = .,          LENGTH = 1M
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0

// internal flash starting at 0x0

    flash2_rsvd1  : ORIGIN = 0x00000000, LENGTH = 16K
    flash2_memory : ORIGIN = .,          LENGTH = 256K - 24K
    flash2_rsvd2  : ORIGIN = .,          LENGTH = 8K

}

