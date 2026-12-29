#define  _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/db.h"
#include "../include/ui.h"
// 讀取字串，避免 scanf 遇到空白就停止
void read_line(char* buffer, int size) {

    if (fgets(buffer, size, stdin) != NULL) {

        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

// 讀取正整數
int read_int(void) {

    char buffer[50];
    char* end;
    long value;

    read_line(buffer, sizeof(buffer));

    value = strtol(buffer, &end, 10);

    if (end == buffer || *end != '\0'
        || value < 0 || value > 2147483647)
        return -1;

    return (int)value;
}

// 讀取金額
double read_amount(void) {

    char buffer[50];
    char* end;
    double value;

    read_line(buffer, sizeof(buffer));

    value = strtod(buffer, &end);

    if (end == buffer || *end != '\0'
        || value <= 0)
        return -1;

    return value;
}

// 新增紀錄
void add_record(sqlite3* db) {

    char date[20];
    char type[10];
    char category[40];
    char note[100];

    double amount;
    int choice;

    printf("\n選擇類型：1.收入  2.支出\n");
    printf("請輸入：");

    choice = read_int();

    if (choice != 1 && choice != 2) {
        ui_error("輸入錯誤！");
        return;
    }

    strcpy(type, choice == 1 ? "收入" : "支出");

    printf("日期 (YYYY-MM-DD)：");
    read_line(date, sizeof(date));

    printf("分類：");
    read_line(category, sizeof(category));

    printf("金額：");
    amount = read_amount();

    if (amount <= 0) {
        ui_error("金額必須大於 0！");
        return;
    }

    printf("備註：");
    read_line(note, sizeof(note));

    if (db_add(db, date, type, category, amount, note)) {
        ui_success("新增成功！");
    }
    else {
        ui_error("新增失敗！");
    }
}

// 主程式
int main(void) {

    sqlite3* db = NULL;

    if (!db_open(&db)) {
        printf("無法初始化資料庫！\n");

        if (db != NULL)
            sqlite3_close(db);

        return 1;
    }

    int choice;

    // 使用 do-while 持續顯示選單
    do {

        ui_menu();

        choice = read_int();

        // 使用 switch 控制功能
        switch (choice) {

        case 1:
            add_record(db);
            break;

        case 2:
            db_list(db);
            break;

        case 3: {
            int id;

            printf("請輸入要刪除的 ID：");
            id = read_int();

            ui_warning("刪除後不能復原！");
            printf("確定刪除？ 1.確定  0.取消：");

            if (read_int() != 1) {
                printf("已取消刪除\n");
                break;
            }

            if (id > 0 && db_delete(db, id))
                ui_success("刪除成功！");
            else
                ui_error("找不到紀錄或刪除失敗！");
            break;
        }

        case 4:
            db_summary(db);
            break;

        case 0:
            printf(GREEN "\n感謝使用！\n" RESET);
            break;

        default:
            ui_error("請輸入有效選項！");
        }

    } while (choice != 0);

    // 關閉資料庫
    sqlite3_close(db);

    return 0;
}
