// serial
struct serial {
	short ioaddr;
	short type;
	short mode;
	short buad;
};
void register_serial(int port);
struct serial *setup_serial(int port);
int detect_UART(unsigned baseaddr);
void UART_init(struct serial *dev);
void UART_send(short id,char character);
void UART_send_string(short id,char *string);
