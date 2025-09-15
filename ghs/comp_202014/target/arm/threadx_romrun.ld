//
// Program layout for starting in ROM, copying data to RAM,
// and continuing to execute out of ROM.
//

SECTIONS
{

//
// ROM SECTIONS
//

    .reset                                                  : > flash_memory
    .text 				    	            : > .
    .syscall					            : > .
    .intercall					            : > .
    .interfunc  				            : > .
    
    .rodata 					            : > .
    .execname                                               : > .
    .sdata2 					            : > .

    .secinfo 					            : > .
    .fixaddr 					            : > .
    .fixtype 					            : > .

    .CROM.sdata  	                       CROM(.sdata) : > .
    .CROM.data 	                                CROM(.data) : > .

//
// RAM SECTIONS
//

    .sdabase 					            : > dram_memory	
    .sbss 					            : > .
    .sdata 					            : > .
    .data 					            : > .
    .bss 					            : > .
    .ghcovfz 					      CLEAR : > .
    .ghcovcz 					      CLEAR : > .
    .ghcovdz 					      CLEAR : > .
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

//
// These special symbols mark the bounds of RAM and ROM images of boot code.
// They are used by the GHS startup code (_start and __ghs_ind_crt0).
//
    __ghs_rombootcodestart  = ADDR(.text);
    __ghs_rombootcodeend    = ENDADDR(.fixtype);
    __ghs_rambootcodestart  = 0;
    __ghs_rambootcodeend    = 0;

}

