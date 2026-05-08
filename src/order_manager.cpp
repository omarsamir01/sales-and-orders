#include "../include/order_manager.h"

// Central place for ids, stock integration, and record snapshot of customers/orders.

#include "../include/entity_factory.h"
#include "../include/file_manager.h"
#include "../include/record_format.h"
#include "../include/order_status.h"
#include "../include/payment_status.h"

#include <algorithm>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
using namespace std;

OrderManager* OrderManager::instance = nullptr;

OrderManager* OrderManager::getInstance() {
    if (!instance) instance = new OrderManager();
    return instance;
}

void OrderManager::destroyInstance() {
    delete instance;
    instance = nullptr;
}

static string nowIso() {
    time_t t = time(nullptr);
    tm tmv{};
#if defined(_WIN32)
    localtime_s(&tmv, &t);
#else
    localtime_r(&t, &tmv);
#endif
    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tmv);
    return buf;
}

static string calendarDaysFromToday(int days) {
    time_t t = time(nullptr);
    t += static_cast<time_t>(static_cast<long long>(days) * 86400LL);
    tm tmv{};
#if defined(_WIN32)
    localtime_s(&tmv, &t);
#else
    localtime_r(&t, &tmv);
#endif
    ostringstream oss;
    oss << setfill('0') << setw(4) << (tmv.tm_year + 1900) << '-'
        << setw(2) << (tmv.tm_mon + 1) << '-'
        << setw(2) << tmv.tm_mday;
    return oss.str();
}

static string formatId(const string& prefix, int n) {
    ostringstream oss;
    oss << prefix << setw(4) << setfill('0') << n;
    return oss.str();
}

string OrderManager::newOrderId()     { return formatId("ORD-", nextOrderId++);     }
string OrderManager::newOrderItemId() { return formatId("ITM-", nextOrderItemId++); }
string OrderManager::newCustomerId()  { return formatId("CUS-", nextCustomerId++);  }
string OrderManager::newShipmentId()  { return formatId("SHP-", nextShipmentId++);  }
string OrderManager::newInvoiceId()   { return formatId("INV-", nextInvoiceId++);   }
string OrderManager::newTrackingNo() {
    ostringstream oss;
    oss << "TRK-" << setw(8) << setfill('0') << (nextTrackingNo++);
    return oss.str();
}

void OrderManager::allocateOrderIdsForNewOrder(
    string& orderId, string& shipmentId, string& invoiceId) {
    orderId    = newOrderId();
    shipmentId = newShipmentId();
    invoiceId  = newInvoiceId();
}

void OrderManager::repairSalesArtifacts(Order& o) {
    if (!o.getShipment().getShipmentId().empty())
        return;
    Shipment sh(newShipmentId(), o.getOrderId());
    o.getShipment() = sh;

    if (o.getInvoice().getInvoiceId().empty()) {
        Invoice inv(newInvoiceId(), o.getOrderId());
        const OrderStatus st = o.getStatus();
        if (st != OrderStatus::PENDING && st != OrderStatus::CANCELLED) {
            inv.bindGenerateOrder(&o);
            inv.generate();
            inv.unbindGenerateOrder();
            if (st == OrderStatus::COMPLETED) {
                inv.markPaid();
                o.setPaymentStatus(PaymentStatus::PAID);
            }
        }
        o.getInvoice() = inv;
    }
}

Customer* OrderManager::addCustomer(const string& email,
                                    CustomerTier  tier,
                                    double        creditLimit,
                                    int           loyaltyPoints) {
    customers.emplace_back(newCustomerId(), email, nowIso(), tier, creditLimit, loyaltyPoints);
    return &customers.back();
}

Customer* OrderManager::getCustomerById(const string& id) {
    auto it = find_if(customers.begin(), customers.end(),
        [&](const Customer& c){ return c.getCustomerId() == id; });
    return it == customers.end() ? nullptr : &*it;
}

const Customer* OrderManager::getCustomerById(const string& id) const {
    auto it = find_if(customers.begin(), customers.end(),
        [&](const Customer& c){ return c.getCustomerId() == id; });
    return it == customers.end() ? nullptr : &*it;
}

Order* OrderManager::createOrder(const string& customerId) {
    if (!getCustomerById(customerId)) {
        cerr << "[OrderManager] createOrder: unknown customer '"
             << customerId << "'\n";
        return nullptr;
    }
    orders.push_back(EntityFactory::createOrder(customerId));
    return &orders.back();
}

bool OrderManager::addItemToOrder(const string& orderId,
                                  const string& productId,
                                  int qty) {
    if (qty <= 0) {
        cerr << "[OrderManager] addItemToOrder: qty must be > 0\n";
        return false;
    }
    Order* o = getOrderById(orderId);
    if (!o) {
        cerr << "[OrderManager] addItemToOrder: unknown order '"
             << orderId << "'\n";
        return false;
    }
    if (o->getStatus() != OrderStatus::PENDING) {
        cerr << "[OrderManager] addItemToOrder: order " << orderId
             << " is not PENDING (current: "
             << orderStatusToString(o->getStatus()) << ")\n";
        return false;
    }
    if (!inventory) {
        cerr << "[OrderManager] addItemToOrder: no inventory service wired\n";
        return false;
    }
    const ProductInfo* pi = inventory->getProduct(productId);
    if (!pi) {
        cerr << "[OrderManager] addItemToOrder: unknown product '"
             << productId << "'\n";
        return false;
    }
    if (pi->quantity < qty) {
        cerr << "[OrderManager] addItemToOrder: insufficient stock for '"
             << productId << "' (have " << pi->quantity
             << ", need " << qty << ")\n";
        return false;
    }
    o->addItemLine(newOrderItemId(), pi->productId, qty, pi->price, 0.0);
    return true;
}

bool OrderManager::removeItemFromOrder(const string& orderId,
                                       const string& orderItemId) {
    Order* o = getOrderById(orderId);
    if (!o) return false;
    if (o->getStatus() != OrderStatus::PENDING) {
        cerr << "[OrderManager] removeItemFromOrder: order is "
             << orderStatusToString(o->getStatus()) << ", cannot edit items\n";
        return false;
    }
    return o->removeItem(orderItemId);
}

bool OrderManager::confirmOrder(const string& orderId) {
    Order* o = getOrderById(orderId);
    if (!o) return false;
    if (o->getStatus() != OrderStatus::PENDING) {
        cerr << "[OrderManager] confirmOrder: order " << orderId
             << " is not PENDING\n";
        return false;
    }
    if (o->getItems().empty()) {
        cerr << "[OrderManager] confirmOrder: order " << orderId
             << " has no items\n";
        return false;
    }
    if (!inventory) {
        cerr << "[OrderManager] confirmOrder: no inventory service wired\n";
        return false;
    }

    for (const auto& it : o->getItems()) {
        const ProductInfo* pi = inventory->getProduct(it.getItemId());
        if (!pi || pi->quantity < it.getQty()) {
            cerr << "[OrderManager] confirmOrder: insufficient stock for "
                 << it.getItemId() << '\n';
            return false;
        }
    }
    for (const auto& it : o->getItems())
        inventory->reduceStock(it.getItemId(), it.getQty());

    o->confirm();
    Invoice& inv = o->getInvoice();
    inv.bindGenerateOrder(o);
    inv.generate();
    inv.unbindGenerateOrder();
    o->setPaymentStatus(PaymentStatus::UNPAID);
    return true;
}

bool OrderManager::advanceOrder(const string& orderId) {
    Order* o = getOrderById(orderId);
    if (!o) return false;
    switch (o->getStatus()) {
        case OrderStatus::CONFIRMED:
            o->setStatus(OrderStatus::PROCESSING);
            return true;
        case OrderStatus::PROCESSING: {
            o->setStatus(OrderStatus::SHIPPED);
            Shipment& sh = o->getShipment();
            sh.setCarrier("Standard Post");
            sh.setTrackingNo(newTrackingNo());
            sh.setEstimatedDelivery(calendarDaysFromToday(7));
            sh.updateStatus(ShipmentStatus::IN_TRANSIT);
            return true;
        }
        case OrderStatus::SHIPPED:
            o->setStatus(OrderStatus::COMPLETED);
            o->getShipment().updateStatus(ShipmentStatus::DELIVERED);
            o->getInvoice().markPaid();
            o->setPaymentStatus(PaymentStatus::PAID);
            return true;
        default:
            cerr << "[OrderManager] advanceOrder: cannot advance from "
                 << orderStatusToString(o->getStatus()) << '\n';
            return false;
    }
}

bool OrderManager::cancelOrder(const string& orderId) {
    Order* o = getOrderById(orderId);
    if (!o) return false;

    OrderStatus s = o->getStatus();
    if (s == OrderStatus::COMPLETED || s == OrderStatus::CANCELLED) {
        cerr << "[OrderManager] cancelOrder: order is already "
             << orderStatusToString(s) << '\n';
        return false;
    }

    if (s != OrderStatus::PENDING && inventory) {
        for (const auto& it : o->getItems())
            inventory->restoreStock(it.getItemId(), it.getQty());
    }
    o->getShipment().updateStatus(ShipmentStatus::CANCELLED);
    if (o->getPaymentStatus() == PaymentStatus::PAID)
        o->setPaymentStatus(PaymentStatus::REFUNDED);
    o->cancel("");
    return true;
}

Order* OrderManager::getOrderById(const string& id) {
    auto it = find_if(orders.begin(), orders.end(),
        [&](const Order& o){ return o.getOrderId() == id; });
    return it == orders.end() ? nullptr : &*it;
}

const Order* OrderManager::getOrderById(const string& id) const {
    auto it = find_if(orders.begin(), orders.end(),
        [&](const Order& o){ return o.getOrderId() == id; });
    return it == orders.end() ? nullptr : &*it;
}

vector<const Order*> OrderManager::getOrdersByCustomer(const string& cid) const {
    vector<const Order*> out;
    for (const auto& o : orders)
        if (o.getCustomerId() == cid) out.push_back(&o);
    return out;
}

vector<const Order*> OrderManager::getOrdersByStatus(OrderStatus s) const {
    vector<const Order*> out;
    for (const auto& o : orders)
        if (o.getStatus() == s) out.push_back(&o);
    return out;
}

double OrderManager::getTotalRevenue() const {
    double total = 0.0;
    for (const auto& o : orders)
        if (o.getStatus() == OrderStatus::COMPLETED)
            total += o.calculateTotal();
    return total;
}

bool OrderManager::saveState(const string& dir) const {
    ostringstream customersBuf;
    for (const auto& c : customers)
        customersBuf << c.toJSON() << '\n';

    ostringstream ordersBuf;
    for (const auto& o : orders) {
        ordersBuf << "BEGIN\n"
                  << o.toJSON() << "\nEND\n";
    }

    ostringstream ctr;
    ctr << "COUNTERS|" << nextOrderId << '|' << nextOrderItemId << '|' << nextCustomerId << '|'
        << nextShipmentId << '|' << nextInvoiceId << '|' << nextTrackingNo;

    auto* fm = FileManager::getInstance();
    bool ok  = true;
    ok &= fm->writeText(dir + "customers.dat", customersBuf.str());
    ok &= fm->writeText(dir + "orders.dat", ordersBuf.str());
    ok &= fm->writeText(dir + "counters.dat", ctr.str());
    return ok;
}

bool OrderManager::loadState(const string& dir) {
    customers.clear();
    orders.clear();

    try {
        ifstream cf(dir + "customers.dat");
        if (cf) {
            string line;
            while (getline(cf, line)) {
                if (!line.empty() && line.back() == '\r') line.pop_back();
                if (line.empty()) continue;
                customers.push_back(Customer::fromJSON(line));
            }
        }

        ifstream of(dir + "orders.dat");
        if (of) {
            string line;
            enum { Scan, InBlock } mode = Scan;
            ostringstream block;
            while (getline(of, line)) {
                if (!line.empty() && line.back() == '\r') line.pop_back();
                if (mode == Scan) {
                    if (line == "BEGIN")
                        mode = InBlock;
                    continue;
                }
                if (line == "END") {
                    Order loaded = Order::fromJSON(block.str());
                    repairSalesArtifacts(loaded);
                    orders.push_back(loaded);
                    block.str(string{});
                    block.clear();
                    mode = Scan;
                } else {
                    if (!block.str().empty()) block << '\n';
                    block << line;
                }
            }
        }

        ifstream kf(dir + "counters.dat");
        if (kf) {
            string s;
            getline(kf, s);
            if (!s.empty() && s.back() == '\r') s.pop_back();
            auto p = splitPipe(s);
            if (p.size() >= 7 && p[0] == "COUNTERS") {
                nextOrderId     = stoi(p[1]);
                nextOrderItemId = stoi(p[2]);
                nextCustomerId  = stoi(p[3]);
                nextShipmentId  = stoi(p[4]);
                nextInvoiceId   = stoi(p[5]);
                nextTrackingNo  = stoi(p[6]);
            }
        }
    } catch (const exception& e) {
        cerr << "[OrderManager] loadState failed: " << e.what() << '\n';
        return false;
    }
    return true;
}

void OrderManager::listOrders() const {
    cout << "\n============================ ORDERS ============================\n";
    cout << left
         << setw(10) << "OrderID"
         << setw(10) << "CustID"
         << setw(12) << "Status"
         << setw(10) << "Payment"
         << setw(8)  << "Items"
         << setw(12) << "Total"
         << "Date\n";
    cout << "-----------------------------------------------------------------\n";
    for (const auto& o : orders) {
        int qtySum = 0;
        for (const auto& it : o.getItems()) qtySum += it.getQty();
        cout << left
             << setw(10) << o.getOrderId()
             << setw(10) << o.getCustomerId()
             << setw(12) << orderStatusToString(o.getStatus())
             << setw(10) << paymentStatusToString(o.getPaymentStatus())
             << setw(8)  << qtySum
             << "$" << setw(11) << fixed << setprecision(2) << o.calculateTotal()
             << o.getCreatedAt() << '\n';
    }
    cout << "-----------------------------------------------------------------\n";
    cout << "Total: " << orders.size() << " orders   "
         << "Revenue (completed): $"
         << fixed << setprecision(2) << getTotalRevenue() << '\n';
}

void OrderManager::listCustomers() const {
    cout << "\n=========================== CUSTOMERS ==========================\n";
    for (const auto& c : customers) cout << "  " << c << '\n';
    cout << "Total: " << customers.size() << " customers\n";
}
