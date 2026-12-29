//              ---- main.c ----
// this source code (making up part of the serial driver)
// is copyright 2008 Scott Parlane, ALL RIGHTS RESERVED
// this code is covered by the BGL (BFOS Global License)

#include "sys/os.h"
#include "stdio.h"
#include "devmgr/devmgr.h"

#include "ports.h"

int main(void){
	if(!devmgr_driv_init("Serial", "SERIAL", "EXTPORT")){
		printf("Serial: FAILED TO INIT DevMgr\n");
		return 1;
	}
	if(!setup_ports()){
		printf("Serial: couldn't find the ports\n");
	}
	while(1){ // (loader and devmgr have caps for it, so it can't end)
		devmgr_packet p;
		cap_id from = devmgr_get_cap();
		if(ipc_recv(&from, &p, sizeof(p), NULL, 0, true) != 0){
			printf("Serial: not handling 0x%x atm\n", (unsigned)p.type);
		}
	}
}
