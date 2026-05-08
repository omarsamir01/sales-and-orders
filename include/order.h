#ifndef ORDER_H
#define ORDER_H

#include "auditable_entity.h"
#include "invoice.h"
#include "order_item.h"
#include "order_status.h"
#include "payment_status.h"
#include "shipment.h"
#include <ostream>
#include <string>
#include <vector>

class OrderManager;

class Order : public AuditableEntity {
private:
    std::string             customerId;
    std::vector<OrderItem>  items;
    OrderStatus             status        = OrderStatus::PENDING;
    PaymentStatus           paymentStatus = PaymentStatus::UNPAID;
    double                  total         = 0.0;
    Shipment                shipment;
    Invoice                 invoice;

    void syncTotal();
    void touchModified();

public:
    Order(std::string orderId,
          std::string customerId,
          Shipment    shipment,
          Invoice     invoice,
          std::string createdByUser  = "system",
          std::string updatedByUser  = "system");

    const std::string& getOrderId() const { return getId(); }

    void addItem(std::string item, int qty);

    Order operator+(const OrderItem& item) const;

    bool removeItem(const std::string& itemId);

    double calculateTotal() const;
    double getTotal()       const { return total; }

    void confirm();
    void cancel(const std::string& reason);

    bool validate() const override;

    const std::string&            getCustomerId()   const { return customerId; }
    OrderStatus                   getStatus()       const { return status; }
    PaymentStatus                 getPaymentStatus() const { return paymentStatus; }
    const std::vector<OrderItem>& getItems()        const { return items; }

    Shipment&       getShipment()       { return shipment; }
    const Shipment& getShipment() const { return shipment; }
    Invoice&        getInvoice()        { return invoice; }
    const Invoice&  getInvoice()  const { return invoice; }

    std::string toJSON() const override;
    static Order fromJSON(const std::string& recordBlock);

private:
    friend class OrderManager;

    void setStatus        (OrderStatus s)    { status = s; touchModified(); bumpVersion(); }
    void setPaymentStatus (PaymentStatus p)  { paymentStatus = p; touchModified(); bumpVersion(); }

    void addItemLine(std::string orderItemId,
                     std::string itemId,
                     int         qty,
                     double      unitPrice,
                     double      discount = 0.0);
};

std::ostream& operator<<(std::ostream& os, const Order& o);

#endif
