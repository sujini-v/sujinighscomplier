MEMORY {
// 256MiB of DRAM starting at 0x0
    dram_rsvd1   : ORIGIN = 0x0, 	LENGTH = 4K
    dram_memory  : ORIGIN = .,          LENGTH = 256M-4K
    dram_rsvd2	 : ORIGIN = .,		LENGTH = 0K

// 64 MB of flash starting at 0x90000000
    flash_rsvd1  : ORIGIN = 0x90000000, LENGTH = 16M
    flash_memory : ORIGIN = .,          LENGTH = 32M
    flash_rsvd2  : ORIGIN = .,          LENGTH = 16M
}

