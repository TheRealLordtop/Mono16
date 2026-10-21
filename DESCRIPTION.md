## ISA

Instruction - 16 bit wide

2-byte sequence:

## __0123__

- 0 - opcode
- 1 - register 1 (destination)
- 2 - register 2 (source)
- 3 - register 3 (source)

### Opcodes

- 0x0 nop        (no operation)
- 0x1 mov y,  x
- 0x2 ldr y, [x] (load to register y from memory x)
- 0x3 ldi y,  x  (load immediate x to register y)
- 0x4 lda        (load immediate address to register ar)
- 0x5 str [y], x (store register x contents in memory y)
- 0x6 jmp x
- 0x7 jiz y, x   (jump to memory y if register x is zero)
- 0x8 add z, y, x
- 0x9 sub z, y, x
- 0xA and z, y, x
- 0xB ior z, y, x (inclusive OR)
- 0xC xor z, y, x
- 0xD shr z, y, x
- 0xE shl z, y, x
- 0xF hlt (halt cpu)

### Registers

- 0x0 r0
- 0x1 r1
- 0x2 r2
- 0x3 r3
- 0x4 r4
- 0x5 r5
- 0x6 r6
- 0x7 r7
- 0x8 pc 
- 0x9 -
- 0xA sp 
- 0xB bp 
- 0xC ar
- 0xD -
- 0xE -
- 0xF -

### Examples

30 01 31 09 80 01 40 0C 7C 00 60 00 F0 00

- 0x0 0x3001 LDI R0 01H
- 0x2 0x3109 LDI R1 09H
- 0x4 0x8001 ADD R0 R0 R1
- 0x6 0x400C LDA 00CH
- 0x8 0x7C00 JIZ AR R0 
- 0xA 0x6000 JMP 000H
- 0xC 0xF000 HLT
