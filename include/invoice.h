#ifndef INVOICE_H
#define INVOICE_H

#include "domain_types.h"
#include <ostream>
#include <string>

class Order;
class OrderManager;

class Invoice {
    friend class OrderManager;

    const Order* generateOrderRef_ = nullptr;

    void bindGenerateOrder(const Order* o) { generateOrderRef_ = o; }
    void unbindGenerateOrder() { generateOrderRef_ = nullptr; }

    std::string invoiceId;
    std::string orderId;
    Date        issuedDate;
    Date        dueDate;
    double      amount = 0.0;
    double      tax    = 0.0;
    bool        isPaid = false;

public:
    Invoice() = default;
    Invoice(std::string invoiceId, std::string orderId);

    void generate();
    void markPaid();

    const std::string& getInvoiceId() const { return invoiceId; }
    const std::string& getOrderId()   const { return orderId; }
    const Date& getIssuedDate() const { return issuedDate; }
    const Date& getDueDate()    const { return dueDate; }
    double             getAmount()    const { return amount; }
    double             getTax()       const { return tax; }
    bool               getIsPaid()    const { return isPaid; }

    std::string toJSON() const;
    static Invoice fromJSON(const std::string& jsonText);
};

std::ostream& operator<<(std::ostream& os, const Invoice& inv);

#endif
