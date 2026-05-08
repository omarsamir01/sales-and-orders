#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "cart.h"
#include "order.h"
#include "user.h"
#include <ostream>
#include <string>
#include <vector>

class OrderManager;

enum class CustomerTier {
    STANDARD,
    SILVER,
    GOLD,
    PLATINUM
};

class Customer : public User {
private:
    CustomerTier tier          = CustomerTier::STANDARD;
    double       creditLimit   = 0.0;
    int          loyaltyPoints = 0;

public:
    Customer(std::string customerId,
             std::string email,
             DateTime    created,
             CustomerTier tier,
             double       creditLimit,
             int          loyaltyPoints);

    CustomerTier getTier() const { return tier; }
    double       getCreditLimit() const { return creditLimit; }
    int          getLoyaltyPoints() const { return loyaltyPoints; }
    const std::string& getCustomerId() const { return getId(); }

    std::string             displayRole() const override;
    std::vector<Permission> getPermissions() const override;

    Order&                 placeOrder(const Cart& cart);
    std::vector<const Order*> viewOrderHistory() const;

    std::string toJSON() const override;

    static Customer fromJSON(const std::string& jsonText);

    friend std::ostream& operator<<(std::ostream& os, const Customer& c);
};

#endif
