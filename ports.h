//              ---- ports.h ----
// this source code (making up part of the serial driver)
// is copyright 2008 Scott Parlane, ALL RIGHTS RESERVED
// this code is covered by the BGL (BFOS Global License)

#ifndef ports_h
#define ports_h

#include "sys/types.h"

// Where a port's registers are, from its first one
#define PORT_THB	0x0	// Transmit Holding Register	(W, DLAB=0)
#define PORT_RB		0x0	// Receiver Buffer		(R, DLAB=0)
#define PORT_DLL	0x0	// Divisor Latch Low byte	(R/W, DLAB=1)
#define PORT_IER	0x1	// Interrupt Enable Register	(R/W, DLAB=0)
#define PORT_DLH	0x1	// Divisor Latch High byte	(R/W, DLAB=1)
#define PORT_IIR	0x2	// Interrupt Identification Register (R)
#define PORT_FCR	0x2	// Fifo Control Register	(W)
#define PORT_LCR	0x3	// Line Control Register	(R/W)
#define PORT_MCR	0x4	// Modem Control Register	(R/W)
#define PORT_LSR	0x5	// Line Status Register		(R)
#define PORT_MSR	0x6	// Modem Status Register	(R)
#define PORT_SCRATCH	0x7	// Scratch Register		(R/W)

// interrupt enable bits
#define IER_RDA		0x1	// receive data available
#define IER_TDS		0x2	// transmit data sent
#define IER_RLS		0x4	// receive line status
#define IER_MS		0x8	// modem status
#define IER_ES		0x10	// enable sleep (16750)
#define IER_LPM		0x20	// enable low power mode (16750)

// interrupt identification register
#define IIR_FIFO	0xC0	// fifo present (and usable)
#define IIR_FIFO64	0x20	// 64-byte fifo (16750)
#define IIR_TOIP	0x8	// time-out interrupt pending (0 on 8250, 16450)
#define IIR_STATUS	0x6	// which interrupt has occurred (0 = MSI, 1 = THRE, 2 = RDA, 3 = RLS)
#define IIR_PEND	0x1 	// an interrupt is pending

// first in first out, control register
#define FCR_ITL		0xC0	// interrupt trigger level
#define FCR_64BYTE	0x20	// enable 64-byte fifo (16750)
#define FCR_DMA		0x8	// DMA mode select
#define FCR_CTF		0x4	// clear transmit fifo
#define FCR_CRF		0x2	// clear receive fifo
#define FCR_FIFO	0x1	// enable fifo

// line control register
#define LCR_DLAB	0x80	// divisor latch access bit (DLAB)
#define LCR_SBE		0x40	// set break enable
#define LCR_SP		0x20	// sticky parity
#define LCR_PM		0x10	// parity mode (0 = odd, 1 = even)
#define LCR_EP		0x8	// enable parity
#define LCR_SL		0x4	// length of stop bit (0 = one, 1 = two (1.5 for 5bit bytes)
#define LCR_WL		0x3	// word length (0 = 5bits, 1 = 6bits, 2 = 7bits, 3 = 8bits)

// modem control register
#define MCR_ACE		0x20	// autoflow control enabled
#define MCR_LBM		0x10	// loop-back mode
#define MCR_AUX2	0x8	// aux out 2
#define MCR_AUX1	0x4	// aux out 1
#define MCR_FRTS	0x2	// force request to send
#define MCR_FDTR	0x1	// force data terminal ready

// line status register
#define LSR_ERF		0x80	// error in received fifo
#define LSR_EDH		0x40	// empty data holding register
#define LSR_ETH		0x20	// empty transmit holding register
#define LSR_BI		0x10	// break interrupt
#define LSR_FE		0x8	// framing error
#define LSR_PE		0x4	// parity error
#define LSR_OE		0x2	// overrun error
#define LSR_DR		0x1	// data ready

// modem status register
#define MSR_CD		0x80	// carrier detected
#define MSR_RI		0x40	// the phone is ringing
#define MSR_DSR		0x20	// data set ready
#define MSR_CTS		0x10	// clear to send
#define MSR_DDCD	0x8	// delta data carrier detect
#define MSR_TERI	0x4	// trailing edge ring indicator
#define MSR_DDSR	0x2	// delta data set ready
#define MSR_DCTS	0x1	// delta clear to send

// Find the ports
bool setup_ports(void);

#endif
