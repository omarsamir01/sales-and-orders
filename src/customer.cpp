#include "../include/customer.h"
#include "../include/order_manager.h"
#include "../include/record_format.h"

#include <ctime>
#include <iostream>
#include <sstream>
#include <stdexcept>

using namespace std;

static string nowIso() {
    time_t t = time(nullptr);
    tm     tmv{};
#if defined(_WIN32)
    localtime_s(&tmv, &t);
#else
    localtime_r(&t, &tmv);
#endif
    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tmv);
    return buf;
}

static string customerTierToString(CustomerTier t) {
    switch (t) {
        case CustomerTier::STANDARD: return "STANDARD";
        case CustomerTier::SILVER:   return "SILVER";
        case CustomerTier::GOLD:     return "GOLD";
        case CustomerTier::PLATINUM: return "PLATINUM";
    }
    return "STANDARD";
}

static CustomerTier customerTierFromString(const string& s) {
    if (s == "SILVER") return CustomerTier::SILVER;
    if (s == "GOLD") return CustomerTier::GOLD;
    if (s == "PLATINUM") return CustomerTier::PLATINUM;
    return CustomerTier::STANDARD;
}

Customer::Customer(string customerId,
                   string email,
                   DateTime created,
                   CustomerTier ti,
                   double cr,
                   int lo)
    : User(customerId, email, created, UserRole::CUSTOMER),
      tier(ti),
      creditLimit(cr),
      loyaltyPoints(lo) {}

string Customer::displayRole() const {
    return "Customer";
}

vector<Permission> Customer::getPermissions() const {
    return {Permission{"PLACE_ORDER"}, Permission{"VIEW_OWN_ORDERS"}};
}

Order& Customer::placeOrder(const Cart& cart) {
    (void)cart;
    Order* p = OrderManager::getInstance()->createOrder(getCustomerId());
    return *p;
}

vector<const Order*> Customer::viewOrderHistory() const {
    return OrderManager::getInstance()->getOrdersByCustomer(getCustomerId());
}

string Customer::toJSON() const {
    ostringstream oss;
    oss << "CUSTOMER|" << getCustomerId() << '|' << getEmail() << '|' << getCreatedAt() << '|'
        << getUpdatedAt() << '|' << (getIsDeleted() ? "1" : "0") << '|' << getCreatedBy() << '|'
        << getUpdatedBy() << '|' << getVersion() << '|' << customerTierToString(tier) << '|'
        << creditLimit << '|' << loyaltyPoints;
    return oss.str();
}

Customer Customer::fromJSON(const string& line) {
    vector<string> p = splitPipe(line);
    if (p.size() < 12 || p[0] != "CUSTOMER")
        throw runtime_error("Customer record: bad line");
    string cre = p[3];
    if (cre.empty()) cre = nowIso();
    Customer       c(
        p[1],
        p[2],
        cre,
        customerTierFromString(p[9]),
        stod(p[10]),
        stoi(p[11]));
    c.setUpdatedAt(p[4]);
    c.setIsDeleted(p[5] == "1");
    c.setCreatedBy(p[6]);
    c.setUpdatedBy(p[7]);
    c.setVersion(stoi(p[8]));
    return c;
}

ostream& operator<<(ostream& os, const Customer& c) {
    os << "Customer[" << c.getCustomerId() << "] email=" << c.getEmail()
       << " tier=" << customerTierToString(c.getTier())
       << " credit=" << c.getCreditLimit()
       << " loyalty=" << c.getLoyaltyPoints();
    return os;
}
