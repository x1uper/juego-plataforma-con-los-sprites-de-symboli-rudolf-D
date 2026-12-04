__attribute__((naked, section(".text.boot")))
void _start(void) {
    asm volatile(
        "ldr r0, =0x03007F00\n"
        "mov sp, r0\n"
        "bl main\n"
        "1: b 1b\n"
    );
}
void main(void);
