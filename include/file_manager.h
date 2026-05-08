#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include "entity.h"
#include <string>

class Report;

class FileManager {
private:
    static FileManager* instance;
    FileManager() = default;

public:
    FileManager(const FileManager&) = delete;
    FileManager& operator=(const FileManager&) = delete;

    static FileManager* getInstance();
    static void         destroyInstance();

    bool        saveToFile(const Entity& entity, const std::string& path);
    Entity*     loadFromFile(const std::string& path);

    bool exportCSV(Report& report);
    bool exportPDF(Report& report);
    bool exportBinary(const std::string& data, const std::string& path);

    bool writeText(const std::string& path, const std::string& content);
    bool readText(const std::string& path, std::string& out);
};

#endif
