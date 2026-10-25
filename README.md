# Mono16

- Monolithic Von Neumann 16 bit architecture
- 16 different opcodes
- 16 registers with 12 of which are general purpose registers (R0 - RA, BP and SP)
- Fixed instruction length (4 bytes)
- Instruction predications with instructions flags IF
- All instructions can be executed conditionally with instruction flags IF
- All arithmetic instructions can optionally set flags register FL
- Writable program counter register (PC) and flags register FL

## ISA Description

### Opcodes

```
0x0: NOP             (no operation)
0x1: MOV RX RY       (move register y into register x)
0x2: LDI RX VVVVH    (load immediate value VVVV to register x)
0x3: LDR RX RY       (load to register x from memory pointed by register y)
0x4: STR RX RY       (store register x contents in memory pointed by register y)
0x5: ADD RX RY RZ
0x6: SUB RX RY RZ
0x7: MUL RX RY RZ
0x8: DIV RX RY RZ
0x9: IOR RX RY RZ    (inclusive OR)
0xA: AND RX RY RZ
0xB: XOR RX RY RZ
0xC: SHR RX RY RZ
0xD: SHL RX RY RZ
0xE: ERR             (invalid instruction that halts the cpu immediatly) 
0xF: HLT             (halt cpu)
```

### Registers

```
0x0: R0
0x1: R1
0x2: R2
0x3: R3
0x4: R4
0x5: R5
0x6: R6
0x7: R7
0x8: R8
0x9: R9
0xA: RA
0xB: BP (stack pointer)
0xC: SP (base pointer)
0xD: PC (program counter register)
0xE: IR (instruction register)
0xF: FL (flags register)
```
 
### Instruction representation

#### Special instructions (NOP, HLT)

4 bit sequences (0x0 - 0xF):

```MSB -> LSB
7654 3210
|||| ||||
ONNN NNFF
```

- 7: opcode
- 6: not set
- 5: not set
- 4: not set
- 3: not set
- 2: not set
- 1: instruction flags
- 0: instruction flags

#### Load immediate instruction (LDI)

4 bit sequences (0x0 - 0xF):

```MSB -> LSB
7654 3210
|||| ||||
OXCF VVVV
```

- 7: opcode
- 6: destination register X
- 5: instruction flags
- 4: instruction flags
- 3: value V
- 2: value V
- 1: value V
- 0: value V

#### Transport instructions (MOV, LDR, STR)

4 bit sequences (0x0 - 0xF):

```MSB -> LSB
7654 3210
|||| ||||
OXYN NNFF
```

- 7: opcode
- 6: destination register X
- 5: source register Y
- 4: not set
- 3: not set
- 2: not set
- 1: instruction flags
- 0: instruction flags

#### Arithmetic instructions (ADD, SUB AND, IOR, XOR, SHR, SHL)

4 bit sequences (0x0 - 0xF):

```MSB -> LSB
7654 3210
|||| ||||
OXYZ NNFF
```

- 7: opcode
- 6: destination register X
- 5: source register Y
- 4: source register Z
- 3: not set
- 2: not set
- 1: instruction flags
- 0: instruction flags

### Instruction flags

1 bit sequences (0b0 or 0b1):

```MSB -> LSB
7654 3210
|||| ||||
CIUN COSZ
```

- 7: 0 - execute regardless, 1 - execute based on the flag
- 6: 0 - execute if flag not is set, 1 - execute if flag is set
- 5: 0 - do not update FL register, 1 - update FL register
- 4: 0 - operate on WORD (default), 1 - operate on BYTE (used by LDR and STR)
- 3: 0 - carry flag CF is not set, 1 - is set
- 2: 0 - overflow flag OF is not set, 1 - is set
- 1: 0 - sign flag SF is not set, 1 - is set
- 0: 0 - zero flag ZF is not set, 1 - is set

#### Conditionals example

LDI PC __LOOP >F ?ZF - update flags and jump to __LOOP if zero flag is set
LDI PC __LOOP ?NZ - don't update flags and jump to __LOOP if zero flag is not set
LDI PC __LOOP - don't update flags and jump to __LOOP regardless

### Example

#### Machine code:

```
0x0000: 2000 0001
0x0004: 2100 0001
0x0008: 2200 0010
0x000C: 5001 0000
0x0010: 6302 0020
0x0014: F000 00C1
0x0018: 2D00 000C
```

#### Assembly
```assembly
0x0000: LDI R0 0001H
0x0004: LDI R1 0001H
0x0008: LDI R2 0010H
0x000C: ADD R0 R0 R1
0x0010: SUB R3 R2 R0 >FL
0x0014: HLT ?ZF
0x0018: LDI PC 000CH
```
