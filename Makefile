all:
	gcc -o build/emulate src/main.c src/emulator.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

dis:
	gcc src/display.c -o build/display

emu:
	gcc src/emulator.c -o build/emulate

asm:
	gcc src/assembler.c -o build/assemble

draw:
	gcc -o build/draw src/draw.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11


