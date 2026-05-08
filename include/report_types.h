#ifndef REPORT_TYPES_H
#define REPORT_TYPES_H

#include "domain_types.h"
#include <string>

struct DateRange {
    std::string start;
    std::string end;
};

enum class ExportFormat {
    CONSOLE,
    CSV,
    RECORD
};

inline std::string exportFormatToString(ExportFormat f) {
    switch (f) {
        case ExportFormat::CONSOLE: return "CONSOLE";
        case ExportFormat::CSV:     return "CSV";
        case ExportFormat::RECORD:  return "RECORD";
    }
    return "CONSOLE";
}

inline ExportFormat exportFormatFromString(const std::string& s) {
    if (s == "CONSOLE") return ExportFormat::CONSOLE;
    if (s == "CSV")     return ExportFormat::CSV;
    if (s == "RECORD")  return ExportFormat::RECORD;
    return ExportFormat::CONSOLE;
}

#endif
