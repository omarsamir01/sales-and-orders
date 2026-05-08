#include "../include/entity_factory.h"
#include "../include/invoice.h"
#include "../include/item.h"
#include "../include/order_manager.h"
#include "../include/shipment.h"
#include "../include/user.h"

using namespace std;

User* EntityFactory::createUser(const string& type, const string& data) {
    (void)type;
    (void)data;
    return nullptr;
}

Item* EntityFactory::createItem(const string& type, const string& data) {
    (void)type;
    (void)data;
    return nullptr;
}

Account* EntityFactory::createAccount(const string& type, const string& data) {
    (void)type;
    (void)data;
    return nullptr;
}

Order EntityFactory::createOrder(const string& customerId) {
    auto* om = OrderManager::getInstance();
    string oid, sid, iid;
    om->allocateOrderIdsForNewOrder(oid, sid, iid);
    const string orderIdForChildren = oid;
    return Order(
        oid,
        customerId,
        Shipment(sid, orderIdForChildren),
        Invoice(iid, orderIdForChildren));
}
