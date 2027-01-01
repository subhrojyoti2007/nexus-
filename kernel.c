#include<stdint.h>
#include<stdarg.h>
struct sbiret{
         long error;
         long value;
};

struct sbiret sbi_call(long arg0, long arg1, long arg2,long arg3,long arg4,long arg5,long fid,long eid){
         register long a0 __asm__("a0") = arg0;
         register long a1 __asm__("a1") = arg1;
         register long a2 __asm__("a2") = arg2;
         register long a3 __asm__("a3") = arg3;
         register long a4 __asm__("a4") = arg4;
         register long a5 __asm__("a5") = arg5;
         register long a6 __asm__("a6") = fid;       
         register long a7 __asm__("a7") = eid;
         
         __asm__ __volatile__(
        "ecall"
        : "=r"(a0), "=r"(a1)
        : "r"(a0), "r"(a1), "r"(a2), "r"(a3), "r"(a4), "r"(a5), "r"(a6), "r"(a7)
        : "memory"
    );

    return (struct sbiret){ .error = a0, .value = a1 };
}

void sbi_set_timer(uint64_t stime) {
    sbi_call((long)(stime & 0xffffffff), (long)(stime >> 32), 0, 0, 0, 0, 0, 0x54494D45);
}

void putchar(char ch) {
         sbi_call( ch, 0, 0, 0, 0, 0, 0, 1);
}

void puts(const char *s) {
        for(int i=0; s[i] != '\0' ; i++ ) {
                 putchar( s[i] );
         }
}


char getchar(void) {
    volatile unsigned char *lsr = (volatile unsigned char *)0x10000005;
    volatile unsigned char *rbr = (volatile unsigned char *)0x10000000;
    while ((*lsr & 0x01) == 0) {
    }
    return (char)(*rbr);
}

void print_hex(unsigned int value) {
    const char *digits = "0123456789abcdef";

    for (int i = 7; i >= 0; i--) {
        unsigned int nibble = (value >> (i * 4)) & 0xf;
        putchar(digits[nibble]);
    }
}

void print_dec(int value) {
    unsigned int num = (unsigned int)value;
    if (value < 0) {
        putchar('-');
        num = -num;
    }

    unsigned int div = 1;
    while (num / div >= 10) {
        div *= 10;
    }

    while (div > 0) {
        putchar('0' + (num / div));
        num %= div;
        div /= 10;
    }
}

void printf(const char *fmt, ...) {
    va_list vargs;
    va_start(vargs, fmt);

    for (int i = 0; fmt[i] != '\0'; i++) {
        if (fmt[i] == '%') {
            i++;
            if (fmt[i] == '\0') {
                break;
            }
            switch (fmt[i]) {
                case '%':
                    putchar('%');
                    break;
                case 's': {
                    const char *s = va_arg(vargs, const char *);
                    puts(s);
                    break;
                }
                case 'x': {
                    unsigned int value = va_arg(vargs, unsigned int);
                    print_hex(value);
                    break;
                }
                case 'd': {
                    int value = va_arg(vargs, int);
                    print_dec(value);
                    break;
                }
            }
        } else {
            putchar(fmt[i]);
        }
    }

    va_end(vargs);
}



extern void trap_init(void);
extern void* alloc_page( void );
extern void free_page ( void *ptr ) ;

void kernel_main(void){
         trap_init();

         puts("\nHello from NEXUS!\n");
 
         printf("Booting %s v%d at 0x%x | Check: %d | Ready: 100%%\r\n", "NEXUS", 1, 0x80200000, -42);
         uint32_t *p1 = alloc_page();
         uint32_t *p2 = alloc_page();

         p1[0] = 0x11111111;

         p2[0] = 0x22222222;

         printf(" 0x%x , 0x%x , 0x%x , 0x%x \n" , (uint32_t)p1, p1[0] , (uint32_t)p2, p2[0] );

         free_page(p1);

         uint32_t *p3 = alloc_page();

         printf(" 0x%x , 0x%x , 0x%x\n", (uint32_t)p3, p3[0] , p2[0] );

         free_page(p2);

         free_page(p3);

         for(; ;){
              char ch = getchar();
              if (ch == '\r') {
                  putchar('\r');
                  putchar('\n');
              } else {
                  putchar(ch);
              }
         }
}
