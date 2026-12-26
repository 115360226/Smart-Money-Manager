#ifndef DB_H
#define DB_H
#include <stdlib.h>
#include "sqlite3.h"

// 開啟資料庫
int db_open(sqlite3** db);

// 新增收支紀錄
int db_add(sqlite3* db, const char* date,
    const char* type, const char* category,
    double amount, const char* note);

// 顯示所有的紀錄
void db_list(sqlite3* db);

// 刪除指定的紀錄
int db_delete(sqlite3* db, int id);

// 收支統計
void db_summary(sqlite3* db);

#endif
