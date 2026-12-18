.section .text.boot
.global boot
boot:
    la sp, __stack_top
    la t0, __bss_start
    la t1, __bss_end

bss_loop:
      bgeu t0, t1,  bss_done
      sb zero, 0(t0)
      addi t0, t0, 1
      j bss_loop

bss_done:
      call kernel_main

halt:
      wfi
       j halt
