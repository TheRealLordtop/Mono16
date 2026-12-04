# Mono16

- Monolithic Von Neumann 16 bit architecture
- 16 different opcodes
- 16 registers with 12 of which are general purpose registers (R0 - RA, BP and SP)
- Fixed instruction length (4 bytes)
- Instruction predicates with instructions flags MF, TF or AF
- MOV instruction can be executed conditionally with instruction flags IF
- All arithmetic instructions can optionally set flags register FL
- Writable program counter register (PC) and flags register FL

## ISA Description

### Opcodes

```
0x0: NOP         
0x1: MOV X Y     
0x2: LDR X Y     
0x3: STR X Y     
0x4: ADD X Y Z
0x5: SUB X Y Z
0x6: MUL X Y Z
0x7: DIV X Y Z
0x8: IOR X Y Z   
0x9: AND X Y Z
0xA: XOR X Y Z
0xB: SHR X Y Z
0xC: SHL X Y Z
0xD:          
0xE:          
0xF: HLT         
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
0xB: BP
0xC: SP
0xD: PC
0xE: LR
0xF: FL
```
 
### Instruction representation

#### Special instructions (NOP, HLT)

8 nibbles (0x0 - 0xF):

```MSB -> LSB
7654 3210
|||| ||||
ONNN NNNN
```

- 7: opcode
- 6: not set
- 5: not set
- 4: not set
- 3: not set
- 2: not set
- 1: not set
- 0: not set 

#### Transport instructions (LDR, STR)

8 nibbles (0x0 - 0xF):

- register to register mode (LDR, STR):

```MSB -> LSB
7654 3210
|||| ||||
OTNX NNNY
```

- immediate value or address to register mode (LDR, STR):

```MSB -> LSB
7654 3210
|||| ||||
OTNX VVVV
```

- register to immediate address mode (STR):

```MSB -> LSB
7654 3210
|||| ||||
OTNX AAAA
```

- immediate value to immediate address mode (STR):

```MSB -> LSB
7654 3210
|||| ||||
OTVV AAAA
```

- 7: opcode
- 6: transport flags
- 5: not set / immediate
- 4: destination register / immediate
- 3: not set / immediate
- 2: not set / immediate
- 1: not set / immediate
- 0: source register x / immediate

#### Transport flags TF

4 bits (0 or 1)

```MSB -> LSB
3210
||||
TFSN
```

- 3: 0 - to register, 1 - to immediate address
- 2: 0 - from register, 1 - from immediate value/address
- 1: value size: 0 - 16-bit WORD, 1 - 8-bit BYTE
- 0: not set

#### Move instruction (MOV)

8 nibbles (0x0 - 0xF):

- register to register mode

```MSB -> LSB
7654 3210
|||| ||||
OMMX NNNY
```

- immediate value to register mode

```MSB -> LSB
7654 3210
|||| ||||
OMMX VVVV
```

- 7: opcode
- 6: move flags
- 5: move flags
- 4: destination register x
- 3: not set / immediate
- 2: not set / immediate
- 1: not set / immediate
- 0: source register y / immediate

#### Move flags MF

8 bits (0 or 1)

```MSB -> LSB
7654 3210
|||| ||||
ICRN COSZ
```

- 7: 0 - move register, 1 - move immediate
- 6: 0 - execute regardless, 1 - execute based on the flag
- 5: 0 - execute if flag not is set, 1 - execute if flag is set
- 4: 0 - not set
- 3: 0 - carry flag CF is not set, 1 - is set
- 2: 0 - overflow flag OF is not set, 1 - is set
- 1: 0 - sign flag SF is not set, 1 - is set
- 0: 0 - zero flag ZF is not set, 1 - is set

#### Arithmetic instructions (ADD, SUB AND, IOR, XOR, SHR, SHL)

8 nibbles (0x0 - 0xF):

- register mode:

```MSB -> LSB
7654 3210
|||| ||||
OFXY NNNZ
```

- immediate value mode:

```MSB -> LSB
7654 3210
|||| ||||
OFXY VVVV
```

- 7: opcode
- 6: arithmetic flags
- 5: destination register x
- 4: source register y
- 3: not set / immediate
- 2: not set / immediate
- 1: not set / immediate
- 0: source register z / immediate

#### Arithmetic flags AF

```MSB -> LSB
3210
||||
IFNN
```

- 3: 0 - register mode, 1 - immediate value mode
- 2: 0 - don't update flags FL, 1 - update flags FL
- 1: not set
- 0: not set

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
