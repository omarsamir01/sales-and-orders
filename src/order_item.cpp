#include "../include/order_item.h"
#include "../include/record_format.h"

#include <sstream>
#include <stdexcept>

using namespace std;

OrderItem::OrderItem(string id, string iid, int q, double price, double disc)
    : orderItemId(id),
      itemId(iid),
      qty(q),
      unitPrice(price),
      discount(disc) {}

string OrderItem::toJSON() const {
    ostringstream oss;
    oss << "ITM|" << orderItemId << '|' << itemId << '|' << qty << '|' << unitPrice << '|'
        << discount;
    return oss.str();
}

OrderItem OrderItem::fromJSON(const string& line) {
    auto p = splitPipe(line);
    if (p.size() < 6 || p[0] != "ITM")
        throw runtime_error("OrderItem record: bad line");
    return OrderItem(p[1], p[2], stoi(p[3]), stod(p[4]), stod(p[5]));
}
