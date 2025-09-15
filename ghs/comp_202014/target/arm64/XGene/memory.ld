MEMORY {
    dram_rsvd1   : ORIGIN = 0x0000004000000000, LENGTH = 0
    dram_memory  : ORIGIN = .,	 	        LENGTH = 1024M
    dram_rsvd2   : ORIGIN = ., 	                LENGTH = 0

    flash_rsvd1  : ORIGIN = 0x0000000000000000, LENGTH = 0
    flash_memory : ORIGIN = .,                  LENGTH = 0
    flash_rsvd2  : ORIGIN = .,                  LENGTH = 0
}
