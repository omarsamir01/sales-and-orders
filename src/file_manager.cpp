#include "../include/file_manager.h"
#include "../include/report.h"
#include "../include/report_types.h"

#include <fstream>
#include <sstream>

using namespace std;

FileManager* FileManager::instance = nullptr;

FileManager* FileManager::getInstance() {
    if (!instance) instance = new FileManager();
    return instance;
}

void FileManager::destroyInstance() {
    delete instance;
    instance = nullptr;
}

bool FileManager::writeText(const string& path, const string& content) {
    ofstream f(path);
    if (!f) return false;
    f << content;
    return f.good();
}

bool FileManager::readText(const string& path, string& out) {
    ifstream f(path);
    if (!f) return false;
    ostringstream oss;
    oss << f.rdbuf();
    out = oss.str();
    return true;
}

bool FileManager::saveToFile(const Entity& entity, const string& path) {
    return writeText(path, entity.toJSON());
}

Entity* FileManager::loadFromFile(const string& path) {
    (void)path;
    return nullptr;
}

bool FileManager::exportCSV(Report& report) {
    return writeText("exports/sales_report.csv", report.exportFormat(ExportFormat::CSV));
}

bool FileManager::exportPDF(Report& report) {
    (void)report;
    return writeText("exports/sales_report.pdf", "%PDF-1.4\n% stub\n");
}

bool FileManager::exportBinary(const string& data, const string& path) {
    ofstream f(path, ios::binary);
    if (!f) return false;
    f.write(data.data(), static_cast<streamsize>(data.size()));
    return f.good();
}
