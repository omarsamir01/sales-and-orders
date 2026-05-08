#ifndef ORDER_MANAGER_H
#define ORDER_MANAGER_H

#include "customer.h"
#include "inventory_service.h"
#include "order.h"
#include <deque>
#include <string>
#include <vector>

// Singleton: customers and orders, optional inventory, .dat record persistence.
class OrderManager {
private:
    std::deque<Order>    orders;
    std::deque<Customer> customers;
    IInventoryService*   inventory = nullptr;

    int nextOrderId      = 1;
    int nextOrderItemId  = 1;
    int nextCustomerId   = 1;
    int nextShipmentId   = 1;
    int nextInvoiceId    = 1;
    int nextTrackingNo   = 1;

    static OrderManager* instance;
    OrderManager() = default;

    std::string newOrderId();
    std::string newOrderItemId();
    std::string newCustomerId();
    std::string newShipmentId();
    std::string newInvoiceId();
    std::string newTrackingNo();

    void repairSalesArtifacts(Order& o);

public:
    OrderManager(const OrderManager&) = delete;
    OrderManager& operator=(const OrderManager&) = delete;

    static OrderManager* getInstance();
    static void          destroyInstance();

    void               setInventoryService(IInventoryService* svc) { inventory = svc; }
    IInventoryService* getInventoryService() const { return inventory; }

    Customer*       addCustomer(const std::string& email        = "",
                                CustomerTier       tier          = CustomerTier::STANDARD,
                                double             creditLimit  = 0.0,
                                int                loyaltyPoints = 0);
    Customer*       getCustomerById(const std::string& id);
    const Customer* getCustomerById(const std::string& id) const;
    const std::deque<Customer>& getAllCustomers() const { return customers; }

    Order* createOrder(const std::string& customerId);

    void allocateOrderIdsForNewOrder(std::string& orderId,
                                     std::string& shipmentId,
                                     std::string& invoiceId);

    bool addItemToOrder(const std::string& orderId,
                        const std::string& productId,
                        int qty);

    bool removeItemFromOrder(const std::string& orderId,
                             const std::string& orderItemId);

    bool confirmOrder(const std::string& orderId);
    bool advanceOrder(const std::string& orderId);
    bool cancelOrder(const std::string& orderId);

    Order*       getOrderById(const std::string& id);
    const Order* getOrderById(const std::string& id) const;

    std::vector<const Order*> getOrdersByCustomer(const std::string& customerId) const;
    std::vector<const Order*> getOrdersByStatus  (OrderStatus s) const;

    const std::deque<Order>& getAllOrders()  const { return orders; }
    std::size_t              getOrderCount() const { return orders.size(); }

    double getTotalRevenue() const;

    bool saveState(const std::string& dir = "data/") const;
    bool loadState(const std::string& dir = "data/");

    void listOrders()    const;
    void listCustomers() const;
};

#endif
