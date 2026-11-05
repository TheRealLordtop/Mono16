#ifndef KBD_H
#define KBD_H

#define REG_KBD_CTL  0xE020
#define REG_KBD_STA  0xE021
#define REG_KBD_CODE 0xE022

#define KBD_STA_PRESSED 0x01

void kbd_run();

#endif
