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

/* Declare routines needed by I/O functions. */
int __ghs_board_serial_receive(int usart, char *chr);
int __ghs_board_serial_transmit(int usart, char chr);

/* Declare routine to initialize hardware I/O. */
int __ghs_altio_init(int device);

/* Declare assembly language routine to setup board. */
void __ghs_board_devices_init_asm(void);
