CC := clang
QEMU := qemu-system-riscv32
CFLAGS := -std=c11 -O2 -g3 -Wall -Wextra \
          --target=riscv32-unknown-elf \
          -fno-stack-protector -ffreestanding -nostdlib \
          -fuse-ld=lld

all: kernel.elf

kernel.elf: boot.S kernel.c kernel.ld trap.S trap.c mm.c
	$(CC) $(CFLAGS) -Wl,-Tkernel.ld -Wl,-Map=kernel.map -o $@ boot.S kernel.c trap.S trap.c mm.c

run: kernel.elf
	$(QEMU) -machine virt -bios default -nographic -serial mon:stdio --no-reboot -kernel $<

clean:
	rm -f kernel.elf kernel.map

.PHONY: all run clean
