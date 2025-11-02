#include "Database.h"
#include <iostream>
#include <stdexcept>

// Opens a SQLite3 database. Throws std::runtime_error on failure.
void OpenDatabase(const char* database_name, sqlite3*& db)
{
    int rc = sqlite3_open(database_name, &db);
    if (rc) {
        std::string error_msg = std::string("Error opening SQLite3 database: ") + sqlite3_errmsg(db);
        sqlite3_close(db);
        throw std::runtime_error(error_msg);
    }
    std::cout << "Opened " << database_name << std::endl;
}

// Drops a table. Throws std::runtime_error on failure.
void DropTable(sqlite3* db, const char* sql_stmt)
{
    if (sqlite3_exec(db, sql_stmt, nullptr, nullptr, nullptr) != SQLITE_OK) {
        throw std::runtime_error(std::string("SQLite cannot drop table: ") + sqlite3_errmsg(db));
    }
}

// Executes a SQL statement. Throws std::runtime_error on failure.
void ExecuteSQL(sqlite3* db, const char* sql_stmt)
{
    char* error = nullptr;
    int rc = sqlite3_exec(db, sql_stmt, nullptr, nullptr, &error);
    if (rc) {
        std::string error_msg = std::string("Error executing SQLite3 statement: ") + (error ? error : sqlite3_errmsg(db));
        sqlite3_free(error);
        throw std::runtime_error(error_msg);
    }
}

// Shows the result of a SQL SELECT statement. Throws std::runtime_error on failure.
void ShowTable(sqlite3* db, const char* sql_stmt)
{
    char* error = nullptr;
    char** results = nullptr;
    int rows = 0, columns = 0;
    int rc = sqlite3_get_table(db, sql_stmt, &results, &rows, &columns, &error);
    if (rc) {
        std::string error_msg = std::string("Error executing SQLite3 query: ") + (error ? error : sqlite3_errmsg(db));
        sqlite3_free(error);
        throw std::runtime_error(error_msg);
    }
    // Display Table
    for (int rowCtr = 0; rowCtr <= rows; ++rowCtr) {
        for (int colCtr = 0; colCtr < columns; ++colCtr) {
            int cellPosition = (rowCtr * columns) + colCtr;
            std::cout.width(12);
            std::cout.setf(std::ios::left);
            std::cout << results[cellPosition] << " ";
        }
        std::cout << std::endl;
        if (rowCtr == 0) {
            for (int colCtr = 0; colCtr < columns; ++colCtr) {
                std::cout.width(12);
                std::cout.setf(std::ios::left);
                std::cout << "~~~~~~~~~~~~ ";
            }
            std::cout << std::endl;
        }
    }
    sqlite3_free_table(results);
}

// Closes the SQLite3 database.
void CloseDatabase(sqlite3* db)
{
    sqlite3_close(db);
}
