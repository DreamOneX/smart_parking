#ifndef __CMD_DISPATCHER_H
#define __CMD_DISPATCHER_H

#include <stdint.h>

// handler 回调签名：接收前缀之后的参数字符串
typedef void (*CmdHandler)(const char *args);

typedef struct {
    const char *prefix;     // 命令前缀，如 "IN", "Out: ", "Query: "
    uint8_t     exact;      // 1=精确匹配（如 "IN"），0=前缀匹配（如 "Out: "）
    CmdHandler  handler;    // 回调函数
} CmdEntry;

#define CMD_MAX_ENTRIES 16

void CmdDispatcher_Init(void);
void CmdDispatcher_Register(const char *prefix, uint8_t exact, CmdHandler handler);
void CmdDispatcher_Dispatch(const char *line);  // 匹配并调用 handler

#endif
