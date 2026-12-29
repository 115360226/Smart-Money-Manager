#include <stdio.h>
#include  "../include/ui.h"

// 顯示主選單
void ui_menu(void) {

    printf("\n");
    printf(CYAN "====================================\n" RESET);
    printf(YELLOW "       SMART MONEY MANAGER\n" RESET);
    printf(CYAN "====================================\n" RESET);

    printf(GREEN " [1] " RESET "新增收入 / 支出\n");
    printf(GREEN " [2] " RESET "查詢所有紀錄\n");
    printf(GREEN " [3] " RESET "刪除紀錄\n");
    printf(GREEN " [4] " RESET "收支統計\n");
    printf(RED   " [0] " RESET "離開系統\n");

    printf(CYAN "====================================\n" RESET);
    printf("請選擇功能：");
}

// 成功訊息
void ui_success(const char* message) {
    printf(GREEN "\n[SUCCESS] %s\n" RESET, message);
}

// 錯誤訊息
void ui_error(const char* message) {
    printf(RED "\n[ERROR] %s\n" RESET, message);
}

// 警告訊息
void ui_warning(const char* message) {
    printf(YELLOW "\n[WARNING] %s\n" RESET, message);
}
