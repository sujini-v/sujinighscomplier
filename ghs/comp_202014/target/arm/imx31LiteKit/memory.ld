MEMORY {

// The i.MX31 has 0x4000 of memory at 0x1fff0000

    sram_rsvd1   : ORIGIN = 0x00000000, LENGTH = 0
    sram_memory  : ORIGIN = 0x1fff0000, LENGTH = 0x4000
    sram_rsvd2   : ORIGIN = .,          LENGTH = 0
    
    dram_rsvd1   : ORIGIN = 0x80000000, LENGTH = 0
    dram_memory  : ORIGIN = ., 		LENGTH = 128M
    dram_rsvd2   : ORIGIN = .,          LENGTH = 0

    flash_rsvd1  : ORIGIN = 0xa0000000, LENGTH = 0
    flash_memory : ORIGIN = .,          LENGTH = 32M
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0
}
