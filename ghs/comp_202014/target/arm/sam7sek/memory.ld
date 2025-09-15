
MEMORY {

    dram_rsvd1   : ORIGIN = 0x00200000, LENGTH = 0
    dram_memory  : ORIGIN = .,	 	LENGTH = 16K
    dram_rsvd2   : ORIGIN = ., 	        LENGTH = 0

    flash_rsvd1  : ORIGIN = 0x00100000, LENGTH = 8K
    flash_memory : ORIGIN = .,          LENGTH = 64K - 8K
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0

}
