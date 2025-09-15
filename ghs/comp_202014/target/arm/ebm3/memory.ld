MEMORY {

    sram_rsvd1   : ORIGIN = 0x00000000,	LENGTH = 0
    sram_ttbase  : ORIGIN = .,		LENGTH = 0
    sram_memory  : ORIGIN = .,		LENGTH = 0

    dram_rsvd1   : ORIGIN = 0x20000000, LENGTH = 0x0
    dram_memory  : ORIGIN = .,          LENGTH = 2M
    dram_rsvd2   : ORIGIN = .,          LENGTH = 0

    flash_rsvd1  : ORIGIN = 0x00000000, LENGTH = 0
    flash_memory : ORIGIN = .,          LENGTH = 0
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0

}
