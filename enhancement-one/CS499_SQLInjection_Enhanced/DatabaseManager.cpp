#include "DatabaseManager.h"

#include <iostream>
#include <memory>

DatabaseManager::DatabaseManager() : db(nullptr) {
}

DatabaseManager::~DatabaseManager() {
    close();
}

bool DatabaseManager::open(const std::string& databasePath) {
    close();

    if (db != nullptr) {
        std::cerr << "Cannot open another database while "
            << "the current connection is active."
            << std::endl;
        return false;
    }

    int result = sqlite3_open(databasePath.c_str(), &db);

    if (result != SQLITE_OK) {
        std::cerr << "Database connection failed: "
            << sqlite3_errmsg(db) << std::endl;
        close();
        return false;
    }

    return true;
}

void DatabaseManager::close() {
    if (db != nullptr) {
        int result = sqlite3_close(db);

        if (result == SQLITE_OK) {
            db = nullptr;
        }
        else {
            std::cerr << "Database close failed: "
                << sqlite3_errmsg(db) << std::endl;
        }
    }
}

bool DatabaseManager::executeStatement(const std::string& sql) {
    if (db == nullptr) {
        std::cerr << "Database is not open." << std::endl;
        return false;
    }

    char* errorMessage = nullptr;

    int result = sqlite3_exec(
        db, sql.c_str(), nullptr, nullptr, &errorMessage
    );

    if (result != SQLITE_OK) {
        std::cerr << "SQL execution failed: "
            << (errorMessage ? errorMessage : "Unknown error")
            << std::endl;

        sqlite3_free(errorMessage);
        return false;
    }

    return true;
}

bool DatabaseManager::initializeDatabase() {
    if (!executeStatement(
        "CREATE TABLE USERS ("
        "ID INTEGER PRIMARY KEY NOT NULL,"
        "NAME TEXT NOT NULL,"
        "PASSWORD TEXT NOT NULL);"
    )) {
        return false;
    }

    return executeStatement(
        "INSERT INTO USERS (ID, NAME, PASSWORD) VALUES "
        "(1, 'Fred', 'Flinstone'),"
        "(2, 'Barney', 'Rubble'),"
        "(3, 'Wilma', 'Flinstone'),"
        "(4, 'Betty', 'Rubble'),"
        "(5, 'O''Brien', 'TestPassword');"
    );
}


bool DatabaseManager::findUsersByName(
    const std::string& name,
    std::vector<UserRecord>& users)
{
    users.clear();

    if (db == nullptr) {
        std::cerr << "Database is not open." << std::endl;
        return false;
    }

    const char* sql =
        "SELECT ID, NAME FROM USERS WHERE NAME = ?;";

    sqlite3_stmt* rawStatement = nullptr;

    int result = sqlite3_prepare_v2(
        db, sql, -1, &rawStatement, nullptr
    );

    // Automatically finalize the prepared statement
    std::unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)>
        statement(rawStatement, sqlite3_finalize);

    if (result != SQLITE_OK) {
        std::cerr << "Statement preparation failed: "
            << sqlite3_errmsg(db) << std::endl;
        return false;
    }

    // Bind user input safely as data
    result = sqlite3_bind_text(
        statement.get(),
        1,
        name.c_str(),
        -1,
        SQLITE_TRANSIENT
    );

    if (result != SQLITE_OK) {
        std::cerr << "Parameter binding failed: "
            << sqlite3_errmsg(db) << std::endl;
        return false;
    }

    // Retrieve matching users
    while ((result = sqlite3_step(statement.get())) == SQLITE_ROW) {
        int id = sqlite3_column_int(statement.get(), 0);

        const unsigned char* nameValue =
            sqlite3_column_text(statement.get(), 1);

        std::string userName = nameValue
            ? reinterpret_cast<const char*>(nameValue)
            : "";

        users.emplace_back(id, userName);
    }

    if (result != SQLITE_DONE) {
        std::cerr << "Query execution failed: "
            << sqlite3_errmsg(db) << std::endl;
        users.clear();
        return false;
    }

    return true;
}
