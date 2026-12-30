
#include <stdio.h>
#include <string.h>
#include "../include/db.h"

// 開啟資料庫並建立資料表
int db_open(sqlite3** db) {

    if (sqlite3_open("money.db", db) != SQLITE_OK) {
        printf("Database open failed!\n");
        return 0;
    }

    const char* sql =
        "CREATE TABLE IF NOT EXISTS records ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "date TEXT NOT NULL,"
        "type TEXT NOT NULL,"
        "category TEXT NOT NULL,"
        "amount REAL NOT NULL,"
        "note TEXT"
        ");";

    char* error = NULL;

    if (sqlite3_exec(*db, sql, NULL, NULL, &error)
        != SQLITE_OK) {
        printf("SQL Error: %s\n", error);
        sqlite3_free(error);
        return 0;
    }

    return 1;
}

// 新增資料
int db_add(sqlite3* db, const char* date,
    const char* type, const char* category,
    double amount, const char* note) {

    const char* sql =
        "INSERT INTO records "
        "(date,type,category,amount,note) "
        "VALUES (?,?,?,?,?);";

    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL)
        != SQLITE_OK)
        return 0;

    sqlite3_bind_text(stmt, 1, date, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, type, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, category, -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 4, amount);
    sqlite3_bind_text(stmt, 5, note, -1, SQLITE_TRANSIENT);

    int result = sqlite3_step(stmt) == SQLITE_DONE;

    sqlite3_finalize(stmt);

    return result;
}

// 查詢所有資料
void db_list(sqlite3* db) {

    const char* sql =
        "SELECT * FROM records ORDER BY id DESC;";

    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL)
        != SQLITE_OK) {
        printf("Query failed!\n");
        return;
    }

    printf("\n%-5s %-12s %-8s %-12s %-12s %s\n",
        "ID", "Date", "Type", "Category", "Amount", "Note");

    printf("------------------------------------------------------------\n");

    while (sqlite3_step(stmt) == SQLITE_ROW) {

        printf("%-5d %-12s %-8s %-12s %-12.2f %s\n",
            sqlite3_column_int(stmt, 0),
            sqlite3_column_text(stmt, 1),
            sqlite3_column_text(stmt, 2),
            sqlite3_column_text(stmt, 3),
            sqlite3_column_double(stmt, 4),
            sqlite3_column_text(stmt, 5));
    }

    sqlite3_finalize(stmt);
}

// 刪除資料
int db_delete(sqlite3* db, int id) {

    const char* sql =
        "DELETE FROM records WHERE id = ?;";

    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL)
        != SQLITE_OK)
        return 0;

    sqlite3_bind_int(stmt, 1, id);

    int result = sqlite3_step(stmt) == SQLITE_DONE;

    // 確認是否真的有刪除資料
    if (result && sqlite3_changes(db) == 0)
        result = 0;

    sqlite3_finalize(stmt);

    return result;
}

// 統計資料使用的結構
typedef struct {
    char category[40];
    double amount;
} CategoryTotal;

// Array 統計資料
typedef struct {
    CategoryTotal items[20];
    int count;
} SummaryData;

// SQLite 查詢結果的回呼函式
static int summary_callback(void* data, int argc,
    char** argv, char** column) {

    SummaryData* summary = (SummaryData*)data;

    if (summary->count >= 20)
        return 0;

    int i = summary->count;

    snprintf(summary->items[i].category,
        sizeof(summary->items[i].category),
        "%s", argv[0] ? argv[0] : "");

    summary->items[i].amount =
        argv[1] ? atof(argv[1]) : 0;

    summary->count++;

    return 0;
}

// 收支統計
void db_summary(sqlite3* db) {

    const char* total_sql =
        "SELECT "
        "SUM(CASE WHEN type='收入' THEN amount ELSE 0 END),"
        "SUM(CASE WHEN type='支出' THEN amount ELSE 0 END) "
        "FROM records;";

    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, total_sql, -1, &stmt, NULL)
        != SQLITE_OK)
        return;

    double income = 0;
    double expense = 0;

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        income = sqlite3_column_double(stmt, 0);
        expense = sqlite3_column_double(stmt, 1);
    }

    sqlite3_finalize(stmt);

    printf("\n========== 收支統計 ==========\n");
    printf("總收入：%.2f\n", income);
    printf("總支出：%.2f\n", expense);
    printf("目前結餘：%.2f\n", income - expense);

    // 收入和支出分開統計
    const char* types[] = { "收入", "支出" };

    for (int t = 0; t < 2; t++) {

        // 使用 Array 儲存分類統計
        SummaryData summary = { 0 };
        char category_sql[200];
        char* error = NULL;

        snprintf(category_sql, sizeof(category_sql),
            "SELECT category, SUM(amount) "
            "FROM records WHERE type='%s' "
            "GROUP BY category ORDER BY SUM(amount) DESC;",
            types[t]);

        if (sqlite3_exec(db, category_sql,
            summary_callback, &summary, &error) == SQLITE_OK) {

            printf("\n========== %s分類統計 ==========\n", types[t]);

            for (int i = 0; i < summary.count; i++) {
                printf("%-15s %.2f\n",
                    summary.items[i].category,
                    summary.items[i].amount);
            }
        }
        else {
            printf("Statistics failed: %s\n", error);
            sqlite3_free(error);
        }
    }
}
