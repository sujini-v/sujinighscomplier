//
// Program layout for running out of RAM.
//
//

SECTIONS
{

//
// The text segment
//

    .reset                                    PAD(0)        : > dram_rsvd1 
    .picbase                                                : > dram_memory
    .text                                                   : > .
    .syscall                                                : > .
    .intercall                                              : > .
    .interfunc                                              : > .
    .fixaddr                                                : > .
    .fixtype                                                : > .
    .rodata                                                 : > .
    .execname                                               : > .
    .secinfo                                                : > .

//
// The data segment
//

    .pidbase                                      ALIGN(16) : > .
    .sdabase                                                : > .
    .sbss                                                   : > .
    .sdata                                                  : > .
    .data                                                   : > .
    .bss                                                    : > .
    .ghcovfz                                          CLEAR : > .
    .ghcovcz                                          CLEAR : > .
    .ghcovdz                                          CLEAR : > .
    .eventlog               ALIGN(16) PAD(eventlog_reserve) : > .
    .heap                   ALIGN(16) PAD(heap_reserve)     : > .
    .stack                  ALIGN(16) PAD(stack_reserve)    : > .
    .free_mem               ALIGN(16) PAD(free_mem_reserve) : > .


//
// These special symbols mark the bounds of RAM and ROM memory.
// They are used by the MULTI debugger.
//
    __ghs_romstart  = MEMADDR(flash_rsvd1);
    __ghs_romend    = MEMENDADDR(flash_rsvd2);
    __ghs_ramstart  = MEMADDR(dram_rsvd1);
    __ghs_ramend    = MEMENDADDR(dram_rsvd2);
        
}
