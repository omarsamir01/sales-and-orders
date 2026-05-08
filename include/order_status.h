#ifndef ORDER_STATUS_H
#define ORDER_STATUS_H

#include <string>

enum class OrderStatus {
    PENDING,
    CONFIRMED,
    PROCESSING,
    SHIPPED,
    COMPLETED,
    CANCELLED
};

inline std::string orderStatusToString(OrderStatus s) {
    switch (s) {
        case OrderStatus::PENDING:    return "PENDING";
        case OrderStatus::CONFIRMED:  return "CONFIRMED";
        case OrderStatus::PROCESSING: return "PROCESSING";
        case OrderStatus::SHIPPED:    return "SHIPPED";
        case OrderStatus::COMPLETED:  return "COMPLETED";
        case OrderStatus::CANCELLED:  return "CANCELLED";
    }
    return "PENDING";
}

inline OrderStatus orderStatusFromString(const std::string& s) {
    if (s == "PENDING")    return OrderStatus::PENDING;
    if (s == "CONFIRMED")  return OrderStatus::CONFIRMED;
    if (s == "PROCESSING") return OrderStatus::PROCESSING;
    if (s == "SHIPPED")    return OrderStatus::SHIPPED;
    if (s == "COMPLETED")  return OrderStatus::COMPLETED;
    if (s == "CANCELLED")  return OrderStatus::CANCELLED;
    return OrderStatus::PENDING;
}

#endif
