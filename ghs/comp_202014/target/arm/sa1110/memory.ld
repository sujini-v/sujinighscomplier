
    // Reserve 0x10000 bytes for use by target-resident code or debug monitor

MEMORY {

// Flash is at location 0x000000000 at startup but the first thing we will do
// is re-map it to location 0x010000000.

    dram_rsvd1   : ORIGIN = 0x00000000, LENGTH = 0x10000
    dram_memory  : ORIGIN = .,	 	LENGTH = 32M-0x10000
    dram_rsvd2   : ORIGIN = ., 	        LENGTH = 0

    flash_rsvd1  : ORIGIN = 0x00000000, LENGTH = 0
    flash_memory : ORIGIN = .,          LENGTH = 0
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0

}
