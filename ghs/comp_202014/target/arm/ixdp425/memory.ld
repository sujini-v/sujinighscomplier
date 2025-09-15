MEMORY {
// ?? of DRAM starting at 0x10100000
    dram_rsvd1   : ORIGIN = 0x10100000, LENGTH = 32K 
    dram_memory  : ORIGIN = .,          LENGTH = 16M-32K-48K
    dram_rsvd2   : ORIGIN = .,          LENGTH = 48K

// ?? of flash starting at 0x50000000 

    flash_rsvd1  : ORIGIN = 0x50000000, LENGTH = 128K
    flash_memory : ORIGIN = .,          LENGTH = 512K-128K 
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0K 
}
