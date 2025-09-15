MEMORY {
    // TCM_RAM
    dram_rsvd1   : ORIGIN = 0x0,        LENGTH = 0x100
    dram_memory  : ORIGIN = .,          LENGTH = 64K-0x100
    dram_rsvd2	 : ORIGIN = .,		LENGTH = 0K

    // AXI_FLASH
    flash_rsvd1  : ORIGIN = 0x01000000, LENGTH = 0K
    flash_memory : ORIGIN = .,          LENGTH = 1M
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0K

    // EE Flash
    flash_rsvd3  : ORIGIN = 0xb0440000, LENGTH = 8K	// ECC
//  flash_rsvd3  : ORIGIN = 0xb04c0000, LENGTH = 8K	// no ECC
    flash_ee     : ORIGIN = .,          LENGTH = 48K-8K
}
