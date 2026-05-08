#ifndef ITEM_H
#define ITEM_H

#include "auditable_entity.h"
#include "cart.h"
#include "domain_types.h"
#include <ostream>
#include <string>

class Item : public AuditableEntity {
protected:
    std::string name;
    std::string sku;
    double      unitPrice = 0.0;
    int         stockQty  = 0;

public:
    virtual ~Item() = default;

    const std::string& getItemId() const { return getId(); }
    const std::string& getName() const { return name; }
    const std::string& getSku() const { return sku; }
    double             getUnitPrice() const { return unitPrice; }
    int                getStockQty() const { return stockQty; }

    virtual std::string displayDetails() const = 0;
    virtual bool        isAvailable() const    = 0;

    Cart operator+(const Cart& cart) const;

    bool validate() const override { return !getId().empty(); }

protected:
    Item(std::string itemId,
         DateTime    created,
         std::string name_,
         std::string sku_,
         double      unitPrice_,
         int         stockQty_);
};

std::ostream& operator<<(std::ostream& os, const Item& item);

class SimpleItem : public Item {
public:
    SimpleItem(std::string itemId,
               DateTime    created,
               std::string name     = "",
               std::string sku      = "",
               double      unitPrice = 0.0,
               int         stockQty  = 0);

    std::string displayDetails() const override;
    bool        isAvailable() const override;
    std::string toJSON() const override;
};

#endif
