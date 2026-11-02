emu:
	gcc -o build/emulate emulator/src/main.c emulator/src/gpu.c emulator/src/kbd.c emulator/src/disk.c emulator/src/cpu.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

asm:
	gcc emulator/src/asm.c -o build/assemble

draw:
	gcc -o build/draw src/draw.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11


