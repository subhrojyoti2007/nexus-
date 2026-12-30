#include<stdint.h>
extern void printf (const char *fmt, ... ) ;
extern void trap_entry ( void ) ;
extern void sbi_set_timer(uint64_t stime);


struct trap_frame {
       uint32_t ra;
       uint32_t gp;
       uint32_t tp;
       uint32_t t0;
       uint32_t t1;
       uint32_t t2;
       uint32_t t3;
       uint32_t t4;
       uint32_t t5;
       uint32_t t6;
       uint32_t a0;
       uint32_t a1;
        uint32_t a2;
        uint32_t  a3;
        uint32_t  a4;
        uint32_t  a5;
        uint32_t a6;
        uint32_t a7;   
       uint32_t s0;
       uint32_t s1;
       uint32_t s2;
       uint32_t s3;
       uint32_t s4;
       uint32_t s5;
       uint32_t s6;
        uint32_t s7;
        uint32_t  s8;
        uint32_t  s9;
        uint32_t  s10;
        uint32_t s11;
        uint32_t sp;
        uint32_t reserved;
};

uint64_t read_time(void) {
    uint32_t hi1;
    uint32_t lo;
    uint32_t hi2;
    do {
        __asm__ __volatile__("csrr %0, timeh" : "=r"(hi1));
        __asm__ __volatile__("csrr %0, time" : "=r"(lo));
        __asm__ __volatile__("csrr %0, timeh" : "=r"(hi2));
    } while (hi1 != hi2);
    return ((uint64_t)hi1 << 32) | lo;
}

void trap_init ( void ) {
          uint32_t  addr =  ( uint32_t ) trap_entry ;
          __asm__ __volatile__("csrw stvec, %0" : : "r"(  addr  )) ;
          sbi_set_timer(read_time() + 10000000);
          __asm__ __volatile__("csrs sie, %0" : : "r"(1 << 5));
          __asm__ __volatile__("csrs sstatus, %0" : : "r"(1 << 1));
}

uint32_t ticks = 0;

void trap_handler ( struct trap_frame *tf ) {
        (void )tf ;
        uint32_t  scause ;
        uint32_t   sepc ;
        uint32_t   stval ;
        __asm__ __volatile__("csrr %0,  scause" : "=r"( scause ));
        __asm__ __volatile__("csrr %0,  sepc " : "=r"( sepc ));
        __asm__ __volatile__("csrr %0,  stval " : "=r"( stval ));
        uint32_t  is_interrupt = scause >> 31 ;
        uint32_t  cause_code = scause & 0x7fffffff ;
        if ( is_interrupt ==  1 ) {
             if (cause_code == 5) {
                 sbi_set_timer(read_time() + 10000000);
                 ticks += 1;
                 printf("%d\n", ticks);
             } else {
                 printf(" %d\n", cause_code);
             }
        }else {
             printf ( " cause code ( %d ) , sepc ( 0x%x ), stval ( 0x%x ) \n " , cause_code,  sepc ,  stval );
             for ( ; ; ) {
                 __asm__ __volatile__("wfi") ;
             }
        }
}
