unsigned short *SCREEN_BUFFER = (unsigned short *)0xB8000;

void kmain(void)
{
	SCREEN_BUFFER[0] = 8 << 8 | '6';
	SCREEN_BUFFER[1] = 8 << 8 | '7';
	while (1) {}
}