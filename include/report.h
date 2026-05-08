#ifndef REPORT_H
#define REPORT_H

#include "report_types.h"
#include <ostream>
#include <string>

class Report {
protected:
    std::string reportId;
    DateTime    generatedAt;
    std::string generatedBy;

    void stampGeneratedAt();

public:
    Report(std::string reportId, std::string generatedBy);

    virtual ~Report() = default;

    const std::string& getReportId() const { return reportId; }
    const DateTime&    getGeneratedAt() const { return generatedAt; }
    const std::string& getGeneratedBy() const { return generatedBy; }

    virtual void generate()                        = 0;
    virtual std::string exportFormat(ExportFormat format) = 0;

    virtual void streamTo(std::ostream& os) const = 0;
};

std::ostream& operator<<(std::ostream& os, const Report& r);

#endif
