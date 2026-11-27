
#pragma once

#include <string>
#include <vector>
#include <tuple>

#include "sqlite3.h"

class DatabaseManager {
public:
    using UserRecord = std::tuple<int, std::string>;

    DatabaseManager();
    ~DatabaseManager();

    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

    bool open(const std::string& databasePath);
    void close();

    bool initializeDatabase();

    bool findUsersByName(
        const std::string& name,
        std::vector<UserRecord>& users
    );

private:
    sqlite3* db;

    bool executeStatement(const std::string& sql);
};
