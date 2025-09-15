/*
*
*                Board Initialization Library
*
*        Copyright 2006 Green Hills Software,Inc.
*
*  This program is the property of Green Hills Software, Inc,
*  its contents are proprietary information and no part of it
*  is to be disclosed to anyone except employees of Green Hills
*  Software, Inc., or as agreed in writing signed by the President
*  of Green Hills Software, Inc.
*
*/

#include <errno.h>
#include "../libsys/ind_io.h"
#include "../libsys/indos.h"
#include "at91rm9200.h"

static int uart_ok;
static int uart_num;

int __ghs_altio_init(int device)
{
    uart_ok = 1;
    uart_num = device;
    return uart_ok;
}

/* This overrides the write function in ind_io.c. */
long write(int fno, const void *buf, long size)
{
    int i;
    char *s = (char *)buf;

    /* Check for stdout and stderr */
    if (!uart_ok || (fno != 1 && fno != 2)) {
        return __ghs_syscall(SYSCALL_WRITE, fno, buf, size);
    }

    for(i=0; i<size; ++i) {
        while(__ghs_board_serial_transmit(uart_num, s[i]))
            ;
        /* If a problem happens, set errno = EIO */
    }
    return i;
}

/* This overrides the read function in ind_io.c. */
long read(int fno, void *buf, long size)
{
    int i;
    char c, *s = (char *)buf;

    /* Check for stdin */
    if (!uart_ok || fno != 0) {
        return __ghs_syscall(SYSCALL_READ, fno, buf, size);
    }

    if(size < 1) {
        errno = EIO;
        return -1;
    }

    for(i=0; i<size; ++i) {
        while(__ghs_board_serial_receive(uart_num, &c))
            ;
        /* If a problem happens, set errno = EIO */

        if(c == '\r') {
            s[i] = '\n';
            while(__ghs_board_serial_transmit(uart_num, '\r'))
                ;
            while(__ghs_board_serial_transmit(uart_num, '\n'))
                ;
            return i+1;
        } else {
            s[i] = c;
            while(__ghs_board_serial_transmit(uart_num, c))
                ;
        }
    }
    return i;
}
