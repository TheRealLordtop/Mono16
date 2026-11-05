emu:
	gcc -o emulator/build/emulator \
	emulator/src/main.c \
	emulator/src/mem.c \
	emulator/src/vdc.c \
	emulator/src/kbd.c \
	emulator/src/dsk.c \
	emulator/src/cpu.c \
	-lraylib -lGL -lm -lpthread -ldl -lrt -lX11

asm:
	gcc emulator/src/asm.c -o emulator/build/assembler

draw:
	gcc -o emulator/build/draw src/draw.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11


