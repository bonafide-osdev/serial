#include "io.h"
#include "os.h"
#include "malloc.h"
#include "serial.h"
#include "diag.h"
#include "vfs.h"

struct serial *serial[4];
int num_serial_ports=0;
int detect_UART(unsigned baseaddr)
{
	// this function returns 0 if no UART is installed.
	// 1: 8250, 2: 16450 or 8250 with scratch reg., 3: 16550, 4: 16550A
	int x,olddata;
	// check if a UART is present anyway
	olddata=inportb(baseaddr+4);
	outportb(baseaddr+4,0x10);
	if ((inportb(baseaddr+6)&0xf0)) return 0;
	outportb(baseaddr+4,0x1f);
	if ((inportb(baseaddr+6)&0xf0)!=0xf0) return 0;
	outportb(baseaddr+4,olddata);
	// next thing to do is look for the scratch register
	olddata=inportb(baseaddr+7);
	outportb(baseaddr+7,0x55);
	if (inportb(baseaddr+7)!=0x55) return 1;
	outportb(baseaddr+7,0xAA);
	if (inportb(baseaddr+7)!=0xAA) return 1;
	outportb(baseaddr+7,olddata); // we don't need to restore it if it's not there
	// then check if there's a FIFO
	outportb(baseaddr+2,1);
	x=inportb(baseaddr+2);
	// some old-fashioned software relies on this!
	outportb(baseaddr+2,0x0);
	if ((x&0x80)==0) return 2;
	if ((x&0x40)==0) return 3;
   
	return 4;
}

struct serial *setup_serial(int port){
	struct serial *dev = (struct serial *)malloc(sizeof(struct serial));
	dev->buad = 12; // 12 = 9600
	dev->mode = 3; // 3 = 8n1
	dev->type = detect_UART(port);
	dev->ioaddr = port;
	UART_init(dev);
	return (struct serial *)dev;
}

void register_serial(int port){
	if(num_serial_ports < 4){
		serial[num_serial_ports] = setup_serial(port);
	}
	num_serial_ports++;
}

void UART_init(struct serial *dev)
{
	/*
	 * Clear the interrupt registers.
	 */
	inportb(dev->ioaddr);
	inportb(dev->ioaddr+2);
	inportb(dev->ioaddr+6);
	/*
	 * Now, initialize the UART 
	 */
	outportb(dev->ioaddr+3, 0x03);    /* reset DLAB */
	outportb(dev->ioaddr+4, 0x01 | 0x02 | 0x08);
	/*
	 * Finally, enable interrupts
	 */
	outportb(dev->ioaddr+1, 0x08 | 0x04 | 0x02 | 0x01); /* enable interrupts */

	/*
	 * And clear the interrupt registers again for luck.
	 */
	inportb(dev->ioaddr+5);
	inportb(dev->ioaddr+0);
	inportb(dev->ioaddr+2);
	inportb(dev->ioaddr+6);

	/*
	 * and set the speed of the serial port
	 */

	outportb(dev->ioaddr+3, dev->mode | 0x80);      /* set DLAB */
	outportb(dev->ioaddr+0, dev->buad & 0xff);       /* LS of divisor */
	outportb(dev->ioaddr+1, dev->buad >> 8);         /* MS of divisor */
	outportb(dev->ioaddr+3, dev->mode);              /* reset DLAB */
	outportb(dev->ioaddr+2, 0);       /* set fcr */
}

void UART_send(short id,char character){
	if(id > 3) return;
	if(serial[id] == NULL) return;
	while ((inportb(serial[id]->ioaddr+5)&0x20)==0);
	outportb(serial[id]->ioaddr,character);
}

void UART_send_string(short id,char *string){
	int i;
	if(id > 3) return;
	if(serial[id] == NULL) return;
	for(i=0;string[i]!=0; i++){
		while ((inportb(serial[id]->ioaddr+5)&0x20)==0);
		outportb(serial[id]->ioaddr,string[i]);
	}
}

#define BUFFER_SIZE 1024

void entry(void) {
	int i;
	u32 code;
	int ports[5] = {0x3f8,0x2f8,0x3E8,0x2E8,0};
	char * buffer = (char *) malloc(BUFFER_SIZE);
	set_ipc_name("SERIAL");

	for(i=0;ports[i] != 0;i++){
		grab_ioports(ports[i], 8);
		if(detect_UART(ports[i])){
			register_serial(ports[i]);
		}else{
			release_ioports(ports[i], 8);
		}
	}

	for(i=0;i<5;i++){
		send_ipc(get_vfs(),i,NULL,0,NULL,0);
	}

	while(1){
		thread_num sender;

		receive_ipc(&sender, &code, buffer, BUFFER_SIZE, NULL, 0);
		
		if(code < (u32)num_serial_ports){
			UART_send_string(code,buffer);
		}else{
			grab_console();
			print("Serial: no port %i, asked for by pid %i\n",(int)code,sender.pid);
			release_console();
		}
		i_give_up();
	}
}
