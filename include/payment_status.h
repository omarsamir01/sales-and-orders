#ifndef PAYMENT_STATUS_H
#define PAYMENT_STATUS_H

#include <string>

enum class PaymentStatus {
    UNPAID,
    PENDING,
    PAID,
    REFUNDED
};

inline std::string paymentStatusToString(PaymentStatus s) {
    switch (s) {
        case PaymentStatus::UNPAID:   return "UNPAID";
        case PaymentStatus::PENDING:  return "PENDING";
        case PaymentStatus::PAID:     return "PAID";
        case PaymentStatus::REFUNDED: return "REFUNDED";
    }
    return "UNPAID";
}

inline PaymentStatus paymentStatusFromString(const std::string& s) {
    if (s == "UNPAID")   return PaymentStatus::UNPAID;
    if (s == "PENDING")  return PaymentStatus::PENDING;
    if (s == "PAID")     return PaymentStatus::PAID;
    if (s == "REFUNDED") return PaymentStatus::REFUNDED;
    return PaymentStatus::UNPAID;
}

#endif
