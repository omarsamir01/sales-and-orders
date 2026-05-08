#include "../include/order.h"

#include "../include/record_format.h"

#include <algorithm>
#include <ctime>
#include <iomanip>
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

static string syntheticOrderItemId(const string& itemId, size_t index) {
    return string("OL-") + itemId + "-" + to_string(index);
}

Order::Order(string oid,
             string cid,
             Shipment s,
             Invoice inv,
             string createdByUser,
             string updatedByUser)
    : AuditableEntity(oid, nowIso(), "", createdByUser, updatedByUser),
      customerId(cid),
      status(OrderStatus::PENDING),
      paymentStatus(PaymentStatus::UNPAID),
      shipment(s),
      invoice(inv) {
    syncTotal();
}

void Order::touchModified() {
    setUpdatedAt(nowIso());
}

void Order::syncTotal() {
    total = 0.0;
    for (const auto& i : items) total += i.getSubtotal();
}

void Order::addItem(string item, int qty) {
    const size_t idx = items.size();
    string       lineId = syntheticOrderItemId(item, idx);
    addItemLine(lineId, item, qty, 0.0, 0.0);
}

void Order::addItemLine(string orderItemId, string itemId, int qty, double unitPrice, double discount) {
    items.emplace_back(orderItemId, itemId, qty, unitPrice, discount);
    syncTotal();
    touchModified();
}

Order Order::operator+(const OrderItem& item) const {
    Order copy = *this;
    copy.addItemLine(
        item.getOrderItemId(),
        item.getItemId(),
        item.getQty(),
        item.getUnitPrice(),
        item.getDiscount());
    return copy;
}

bool Order::removeItem(const string& itemId) {
    auto it = find_if(items.begin(), items.end(),
        [&](const OrderItem& i) { return i.getOrderItemId() == itemId; });
    if (it == items.end())
        it = find_if(items.begin(), items.end(),
            [&](const OrderItem& i) { return i.getItemId() == itemId; });
    if (it == items.end()) return false;
    items.erase(it);
    syncTotal();
    touchModified();
    return true;
}

double Order::calculateTotal() const {
    double s = 0.0;
    for (const auto& i : items) s += i.getSubtotal();
    return s;
}

void Order::confirm() {
    status = OrderStatus::CONFIRMED;
    touchModified();
    bumpVersion();
}

void Order::cancel(const string& /*reason*/) {
    status = OrderStatus::CANCELLED;
    touchModified();
    bumpVersion();
}

bool Order::validate() const {
    return !getOrderId().empty() && !customerId.empty();
}

Order Order::fromJSON(const string& block) {
    istringstream       iss(block);
    string               line;
    vector<string>       lines;
    while (getline(iss, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!line.empty()) lines.push_back(line);
    }
    if (lines.empty())
        throw runtime_error("Order record: empty block");
    vector<string> h = splitPipe(lines[0]);
    if (h.size() < 12 || h[0] != "ORDER")
        throw runtime_error("Order record: bad header");

    Shipment              sh;
    Invoice               inv;
    vector<OrderItem>     its;
    for (size_t i = 1; i < lines.size(); ++i) {
        const string& L = lines[i];
        if (L.rfind("ITM|", 0) == 0)
            its.push_back(OrderItem::fromJSON(L));
        else if (L.rfind("SHIP|", 0) == 0)
            sh = Shipment::fromJSON(L);
        else if (L.rfind("INV|", 0) == 0)
            inv = Invoice::fromJSON(L);
    }

    Order o(h[1], h[2], sh, inv);
    o.status        = orderStatusFromString(h[3]);
    o.paymentStatus = paymentStatusFromString(h[4]);
    o.total         = stod(h[5]);
    o.setCreatedAt(h[6]);
    o.setUpdatedAt(h[7]);
    o.setIsDeleted(h[8] == "1");
    o.setCreatedBy(h[9]);
    o.setUpdatedBy(h[10]);
    o.setVersion(stoi(h[11]));
    o.items = std::move(its);
    o.syncTotal();
    return o;
}

string Order::toJSON() const {
    ostringstream oss;
    oss << "ORDER|" << getId() << '|' << customerId << '|'
        << orderStatusToString(status) << '|'
        << paymentStatusToString(paymentStatus) << '|'
        << total << '|'
        << getCreatedAt() << '|' << getUpdatedAt() << '|'
        << (getIsDeleted() ? "1" : "0") << '|'
        << getCreatedBy() << '|' << getUpdatedBy() << '|'
        << getVersion() << '\n';
    for (const auto& i : items)
        oss << i.toJSON() << '\n';
    oss << shipment.toJSON() << '\n';
    oss << invoice.toJSON();
    return oss.str();
}

ostream& operator<<(ostream& os, const Order& o) {
    os << "Order[" << o.getOrderId() << "] customer=" << o.getCustomerId()
       << " status=" << orderStatusToString(o.getStatus())
       << " pay=" << paymentStatusToString(o.getPaymentStatus())
       << " total=" << fixed << setprecision(2) << o.getTotal()
       << " created=" << o.getCreatedAt()
       << " updated=" << o.getUpdatedAt()
       << "\n  " << o.getShipment()
       << "\n  " << o.getInvoice();
    for (const auto& line : o.getItems()) {
        os << "\n  line " << line.getOrderItemId() << " item=" << line.getItemId()
           << " qty=" << line.getQty() << " sub=" << fixed << setprecision(2)
           << line.getSubtotal();
    }
    return os;
}
