#include "parking_manager.h"
#include "cmd_dispatcher.h"
#include "bluetooth.h"
#include "ultrasonic.h"
#include "servo.h"
#include "parking_ui.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct {
    uint8_t  occupied;     // 是否有车
    uint32_t enter_tick;   // 入库时的 HAL_GetTick() 值
} ParkingSlot;

static ParkingSlot slots[12];
static float unit_price = 0.1f;

// Handler 前置声明
static void Handle_IN(const char *args);
static void Handle_Out(const char *args);
static void Handle_Query(const char *args);
static void Handle_SetPrice(const char *args);
static void Handle_Help(const char *args);
static void Handle_Status(const char *args);
static void Handle_QueryAll(const char *args);

void ParkingMgr_Init(void) {
    ParkingMgr_Reset();
    
    CmdDispatcher_Init();
    CmdDispatcher_Register("IN",                       1, Handle_IN);
    CmdDispatcher_Register("Out: ",                    0, Handle_Out);
    CmdDispatcher_Register("Query: ",                  0, Handle_Query);
    CmdDispatcher_Register("Set parking unit price:",  0, Handle_SetPrice);
    CmdDispatcher_Register("Help",                     1, Handle_Help);
    CmdDispatcher_Register("Status",                   1, Handle_Status);
    CmdDispatcher_Register("Query: All",               1, Handle_QueryAll);
}

void ParkingMgr_Reset(void) {
    memset(slots, 0, sizeof(slots));
    unit_price = 0.1f;
    ParkingUI_Init();
    for (uint8_t i = 1; i <= 12; i++) {
        ParkingUI_UpdateSlot(i, 0, 0, 0);
    }
    ParkingUI_Refresh();
}

void ParkingMgr_UpdateTimers(void) {
    static uint32_t last_update = 0;
    uint32_t now = HAL_GetTick();
    
    // 每秒更新一次 UI
    if (now - last_update >= 1000) {
        last_update = now;
        uint8_t changed = 0;
        for (uint8_t i = 0; i < 12; i++) {
            if (slots[i].occupied) {
                uint32_t elapsed_s = (now - slots[i].enter_tick) / 1000;
                ParkingUI_UpdateSlot(i + 1, 1, elapsed_s / 60, elapsed_s % 60);
                changed = 1;
            }
        }
        if (changed) {
            ParkingUI_Refresh();
        }
    }
}

uint8_t ParkingMgr_IsFull(void) {
    for (uint8_t i = 0; i < 12; i++) {
        if (!slots[i].occupied) return 0;
    }
    return 1;
}

float ParkingMgr_GetUnitPrice(void) {
    return unit_price;
}

// ---- Handler 实现 ----

static void Handle_IN(const char *args) {
    // 1. 检查传感器
    if (!Ultrasonic_IsCarDetected()) {
        Bluetooth_SendString("Error\r\n");
        return;
    }
    
    // 2. 检查是否已满
    int free_slot = -1;
    for (int i = 0; i < 12; i++) {
        if (!slots[i].occupied) {
            free_slot = i;
            break;
        }
    }
    
    if (free_slot == -1) {
        Bluetooth_SendString("Error,Parking lot is full\r\n");
        return;
    }
    
    // 3. 分配车位
    slots[free_slot].occupied = 1;
    slots[free_slot].enter_tick = HAL_GetTick();
    
    Bluetooth_SendFormat("OK,Your parking number is %02d\r\n", free_slot + 1);
    
    // 4. 开闸 (阻塞式延时在 Servo_Open 中，简单处理)
    Servo_Open();
    
    // 5. 更新 UI
    ParkingUI_UpdateSlot(free_slot + 1, 1, 0, 0);
    ParkingUI_Refresh();
}

static void Handle_Out(const char *args) {
    int slot_num = atoi(args);
    if (slot_num < 1 || slot_num > 12 || !slots[slot_num - 1].occupied) {
        Bluetooth_SendString("Error\r\n");
        return;
    }
    
    uint32_t elapsed_s = (HAL_GetTick() - slots[slot_num - 1].enter_tick) / 1000;
    float fee = elapsed_s * unit_price;
    
    Bluetooth_SendFormat("Parking time is %d:%02d,parking fee is %.1f yuan!\r\n", 
                         (int)(elapsed_s / 60), (int)(elapsed_s % 60), fee);
    
    slots[slot_num - 1].occupied = 0;
    ParkingUI_ClearSlot(slot_num);
    ParkingUI_Refresh();
}

static void Handle_Query(const char *args) {
    int slot_num = atoi(args);
    if (slot_num < 1 || slot_num > 12 || !slots[slot_num - 1].occupied) {
        Bluetooth_SendString("Error\r\n");
        return;
    }
    
    uint32_t elapsed_s = (HAL_GetTick() - slots[slot_num - 1].enter_tick) / 1000;
    Bluetooth_SendFormat("Parking time is %d:%02d\r\n", (int)(elapsed_s / 60), (int)(elapsed_s % 60));
}

static void Handle_SetPrice(const char *args) {
    float new_price = atof(args);
    if (new_price > 0) {
        unit_price = new_price;
        Bluetooth_SendFormat("OK,Unit price set to %.2f yuan/s\r\n", unit_price);
    } else {
        Bluetooth_SendString("Error,Invalid price\r\n");
    }
}

static void Handle_Help(const char *args) {
    Bluetooth_SendString("Available commands:\r\n");
    Bluetooth_SendString("- IN: Car enter\r\n");
    Bluetooth_SendString("- Out: XX: Car exit (1-12)\r\n");
    Bluetooth_SendString("- Query: XX: Query slot (1-12)\r\n");
    Bluetooth_SendString("- Status: Current lot status\r\n");
    Bluetooth_SendString("- Query: All: List all occupied slots\r\n");
    Bluetooth_SendString("- Set parking unit price:XX: Set fee\r\n");
}

static void Handle_Status(const char *args) {
    uint8_t count = 0;
    for (int i = 0; i < 12; i++) {
        if (slots[i].occupied) count++;
    }
    Bluetooth_SendFormat("Occupied: %d/12, Unit Price: %.2f yuan/s\r\n", count, unit_price);
}

static void Handle_QueryAll(const char *args) {
    Bluetooth_SendString("Occupied slots:\r\n");
    uint8_t found = 0;
    for (int i = 0; i < 12; i++) {
        if (slots[i].occupied) {
            uint32_t elapsed_s = (HAL_GetTick() - slots[i].enter_tick) / 1000;
            Bluetooth_SendFormat("- Slot %02d: %d:%02d\r\n", i + 1, (int)(elapsed_s / 60), (int)(elapsed_s % 60));
            found = 1;
        }
    }
    if (!found) {
        Bluetooth_SendString("(None)\r\n");
    }
}
