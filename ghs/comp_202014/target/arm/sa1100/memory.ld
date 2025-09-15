
MEMORY {

// Angel remaps RAM to start at 0x0

    dram_rsvd1   : ORIGIN = 0x0,	LENGTH = 0x8000
    dram_memory  : ORIGIN = .,	 	LENGTH = 16M-0x8000
    dram_rsvd2   : ORIGIN = ., 	        LENGTH = 0

// Just put flash out of the way
    flash_rsvd1  : ORIGIN = 0x01000000, LENGTH = 0
    flash_memory : ORIGIN = .,          LENGTH = 0
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0

}
