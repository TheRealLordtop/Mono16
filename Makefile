emu:
	gcc -o emulator/build/mono16_emu.x86_64 \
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
	gcc -o emulator/build/draw emulator/src/draw.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11


