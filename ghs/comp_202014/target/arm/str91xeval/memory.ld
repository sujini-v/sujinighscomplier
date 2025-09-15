
MEMORY {

    dram_rsvd1   : ORIGIN = 0x04000000, LENGTH = 1K
    dram_memory  : ORIGIN = .,	 	LENGTH = 96K-1K
    dram_rsvd2   : ORIGIN = ., 	        LENGTH = 0

    flash_rsvd1  : ORIGIN = 0x00000000, LENGTH = 256K
    flash_memory : ORIGIN = .,          LENGTH = 512K-256K
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0

}
