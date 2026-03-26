#include "cmd_dispatcher.h"
#include "bluetooth.h"
#include <string.h>

static CmdEntry cmd_table[CMD_MAX_ENTRIES];
static uint8_t  cmd_count = 0;

void CmdDispatcher_Init(void) {
    cmd_count = 0;
    memset(cmd_table, 0, sizeof(cmd_table));
}

void CmdDispatcher_Register(const char *prefix, uint8_t exact, CmdHandler handler) {
    if (cmd_count < CMD_MAX_ENTRIES) {
        cmd_table[cmd_count].prefix  = prefix;
        cmd_table[cmd_count].exact   = exact;
        cmd_table[cmd_count].handler = handler;
        cmd_count++;
    }
}

void CmdDispatcher_Dispatch(const char *line) {
    if (line == NULL || strlen(line) == 0) return;

    for (uint8_t i = 0; i < cmd_count; i++) {
        if (cmd_table[i].exact) {
            if (strcmp(line, cmd_table[i].prefix) == 0) {
                cmd_table[i].handler("");
                return;
            }
        } else {
            size_t len = strlen(cmd_table[i].prefix);
            if (strncmp(line, cmd_table[i].prefix, len) == 0) {
                cmd_table[i].handler(line + len);
                return;
            }
        }
    }
    Bluetooth_SendString("Error,Unknown command\r\n");
}
