#ifndef RECORD_FORMAT_H
#define RECORD_FORMAT_H

#include <string>
#include <vector>

inline std::vector<std::string> splitPipe(const std::string& line) {
    std::vector<std::string> p;
    std::size_t                  start = 0;
    for (;;) {
        std::size_t d = line.find('|', start);
        if (d == std::string::npos) {
            p.push_back(line.substr(start));
            break;
        }
        p.push_back(line.substr(start, d - start));
        start = d + 1;
    }
    return p;
}

#endif
