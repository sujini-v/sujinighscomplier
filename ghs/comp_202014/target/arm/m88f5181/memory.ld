MEMORY {

    dram_rsvd1   : ORIGIN = 0x00000000, LENGTH = 0
    dram_memory  : ORIGIN = .,          LENGTH = 256M
    dram_rsvd2   : ORIGIN = .,          LENGTH = 0

    flash_rsvd1  : ORIGIN = 0xF0000000, LENGTH = 0
    flash_memory : ORIGIN = .,          LENGTH = 128M
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0

}
