## ISA

Instruction - 2-4 byte wide

2-byte sequence:

## __0123__

- 3 - opcode (MSB)
- 2 - register 1 (destination)
- 1 - register 2 (source)
- 0 - register 3 (source) (LSB)

### Opcodes

- 0x0 NOP             (no operation)
- 0x1 MOV RX RY
- 0x2 LDI RX VVVVH    (load immediate value VVVV to register x)
- 0x3 LDR RX RY       (load to register x from memory pointed by register y)
- 0x4 STR RX RY       (store register x contents in memory pointed by register y)
- 0x5 JMP RX          (unconditional jump to memory pointed by x)
- 0x6 JIS RX LH       (jump to memory x if flag L is set (not zero))
- 0x7 CMP RX RY       (compare two values and update FL register)
- 0x8 ADD RX RY RZ
- 0x9 SUB RX RY RZ
- 0xA AND RX RY RZ
- 0xB IOR RX RY RZ    (inclusive OR)
- 0xC XOR RX RY RZ
- 0xD SHR RX RY RZ
- 0xE SHL RX RY RZ
- 0xF HLT             (halt cpu)

### Encoding

- NOP O000
- MOV ORR0
- LDI OR00 VVVV
- LDR ORRM
- STR ORRM
- JMP OR00
- JIS OR0M
- CMP ORR0
- ADD ORRR
- SUB ORRR
- AND ORRR
- IOR ORRR
- XOR ORRR
- SHR ORRR
- SHL ORRR
- HLT O000
- 

### Registers

- 0x0 R0
- 0x1 R1
- 0x2 R2
- 0x3 R3
- 0x4 R4
- 0x5 R5
- 0x6 R6
- 0x7 R7
- 0x8 R8 
- 0x9 R9
- 0xA RA 
- 0xB BP (stack pointer)
- 0xC SP (base pointer)
- 0xD PC (program counter)
- 0xE IR (instruction register)
- 0xF FL (flags)

### Flags register (4 bit)

bits:

- 3: carry (1 - carry, 0 - not carry) (MSB)
- 2: overflow (1 - overflow, 0 - not overflow)
- 1: sign (1 - negative, 0 - positive)
- 0: zero (1 - zero, 0 - not zero) (LSB)

### Example

2000 0001 2100 0009 2200 0000 2A00 000C 8001 7020 6A10 2A00 000C 5A00 F000

- 0x0000: 0x2000 0x0001 LDI R0 0001H
- 0x0004: 0x2100 0x0009 LDI R1 0009H
- 0x0008: 0x2200 0x0000 LDI R2 0000H
- 0x000C: 0x2A00 0x001C LDI RA 001CH
- 0x0010: 0x8001        ADD R0 R0 R1
- 0x0012: 0x7020        CMP R0 R2
- 0x0014: 0x6A10        JIS RA 1H 
- 0x0016: 0x2A00 0x000C LDI RA 000CH
- 0x001A: 0x5A00        JMP RA
- 0x001C: 0xF000        HLT
