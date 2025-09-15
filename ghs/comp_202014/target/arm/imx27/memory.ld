MEMORY {

    sram_rsvd1   : ORIGIN = 0xd6000000, LENGTH = 0
    sram_memory  : ORIGIN = ., 		LENGTH = 16M
    sram_rsvd2   : ORIGIN = .,          LENGTH = 0

    dram_rsvd1   : ORIGIN = 0xa0000000, LENGTH = 0
    dram_memory  : ORIGIN = ., 		LENGTH = 128M
    dram_rsvd2   : ORIGIN = .,          LENGTH = 0

    flash_rsvd1  : ORIGIN = 0xc0000000, LENGTH = 0
    flash_memory : ORIGIN = .,          LENGTH = 32M
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0
}
