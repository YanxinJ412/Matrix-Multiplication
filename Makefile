mm_no_vec.o: mm.c
	riscv64-linux-gnu-gcc -O3 -o mm_no_vec.o mm.c
	
mm_vec.o: mm.c
	riscv64-linux-gnu-gcc -O3 -march=rv64gcv -o mm_vec.o mm.c

run: mm_no_vec.o mm_vec.o
	@echo "Without vector instructions"
	# qemu-riscv64 ./mm_no_vec.o
	qemu-riscv64 -L /usr/riscv64-linux-gnu ./mm_no_vec.o
	@echo "With vector instructions"
	# qemu-riscv64 ./mm_vec.o
	qemu-riscv64 -L /usr/riscv64-linux-gnu ./mm_vec.o

clean:
	rm -f mm_no_vec.o mm_vec.o 
