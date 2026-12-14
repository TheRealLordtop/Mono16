#define LOADER_SEC          0x0000
#define KERNEL_SEC          0x0001
#define MFS_SEC_START       0x0020
#define SEC_LINK_TAB        MFS_SEC_START
#define SEC_DATA            SEC_LINK_TAB + 0x0080
#define MFS_ROOT            MFS_DATA
#define TAB_ENTRY_SZ        4
#define TAB_SEC_NEXT_OFF    4
#define DIR_ENTRY_SZ       32
#define DIR_TYPE_OFF        0
#define DIR_NAME_OFF        1
#define DIR_SEC_START_OFF  28
#define DIR_SEC_COUNT_OFF  30

