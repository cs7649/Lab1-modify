#pragma once
#include <sqlite3.h>

void OpenDatabase(const char* database_name, sqlite3* & db);

void DropTable(sqlite3 * db, const char* sql_stmt);

void ExecuteSQL(sqlite3* db, const char* sql_stmt);

void ShowTable(sqlite3* db, const char* sql_stmt);

void CloseDatabase(sqlite3* db);