#include "../include/item.h"

Item::Item(std::string itemId,
           DateTime    created,
           std::string name_,
           std::string sku_,
           double      unitPrice_,
           int         stockQty_)
    : AuditableEntity(itemId, created, "", "system", "system"),
      name(name_),
      sku(sku_),
      unitPrice(unitPrice_),
      stockQty(stockQty_) {}

Cart Item::operator+(const Cart& cart) const {
    Cart out     = cart;
    CartLine line;
    line.itemId  = getId();
    line.qty     = 1;
    out.lines.push_back(line);
    return out;
}

std::ostream& operator<<(std::ostream& os, const Item& item) {
    os << item.displayDetails();
    return os;
}

SimpleItem::SimpleItem(std::string itemId,
                       DateTime    created,
                       std::string name_,
                       std::string sku_,
                       double      unitPrice_,
                       int         stockQty_)
    : Item(itemId, created, name_, sku_, unitPrice_, stockQty_) {}

std::string SimpleItem::displayDetails() const {
    return getItemId() + (name.empty() ? std::string() : std::string(" - ") + name);
}

bool SimpleItem::isAvailable() const {
    return stockQty > 0;
}

std::string SimpleItem::toJSON() const {
    return std::string("ITEMMETA|") + getItemId();
}
