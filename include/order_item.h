#ifndef ORDER_ITEM_H
#define ORDER_ITEM_H

#include <algorithm>
#include <string>

class OrderItem {
private:
    std::string orderItemId;
    std::string itemId;
    int         qty         = 0;
    double      unitPrice   = 0.0;
    double      discount    = 0.0;

public:
    OrderItem(std::string orderItemId,
              std::string itemId,
              int         qty,
              double      unitPrice,
              double      discount = 0.0);

    const std::string& getOrderItemId() const { return orderItemId; }
    const std::string& getItemId() const { return itemId; }
    int                getQty() const { return qty; }
    double             getUnitPrice() const { return unitPrice; }
    double             getDiscount() const { return discount; }

    double getSubtotal() const {
        double line = static_cast<double>(qty) * unitPrice - discount;
        return std::max(0.0, line);
    }

private:
    friend class Order;
    static OrderItem fromJSON(const std::string& jsonText);

    std::string toJSON() const;
};

#endif
