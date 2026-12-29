//              ---- ports.c ----
// this source code (making up part of the serial driver)
// is copyright 2008 Scott Parlane, ALL RIGHTS RESERVED
// this code is covered by the BGL (BFOS Global License)

#include "sys/os.h"
#include "stdio.h"
#include "string.h"

#include "ports.h"

// The BIOS says where they are, in the first page of memory
#define BIOS_PAGE 0x0
#define BIOS_SIZE 4096
#define BIOS_PORTS 0x400
#define PORTS 4

static u16 iobase[PORTS]; // (0: there isn't one)

bool setup_ports(void){
	u8 *bda = palloc(BIOS_PAGE, BIOS_SIZE);
	if(bda == NULL){
		return false;
	}
	memcpy(iobase, bda + BIOS_PORTS, sizeof(iobase));
	bunalloc((pointer)bda, BIOS_SIZE);
	for(size_t i = 0; i < PORTS; i++){
		if(iobase[i] != 0){
			printf("Serial: port %u is @ 0x%x\n", (unsigned)i + 1, (unsigned)iobase[i]);
		}
	}
	return true;
}
