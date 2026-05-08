#include "../include/report.h"

#include <ctime>
#include <ostream>

void Report::stampGeneratedAt() {
    time_t t = time(nullptr);
    tm     tmv{};
#if defined(_WIN32)
    localtime_s(&tmv, &t);
#else
    localtime_r(&t, &tmv);
#endif
    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tmv);
    generatedAt = buf;
}

Report::Report(std::string reportId, std::string generatedBy)
    : reportId(reportId),
      generatedBy(generatedBy) {
    stampGeneratedAt();
}

std::ostream& operator<<(std::ostream& os, const Report& r) {
    r.streamTo(os);
    return os;
}
