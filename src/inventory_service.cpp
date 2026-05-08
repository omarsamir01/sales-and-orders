#include "../include/inventory_service.h"
using namespace std;

void InMemoryInventoryService::addProduct(const ProductInfo& p) {
    products[p.productId] = p;
}

const ProductInfo* InMemoryInventoryService::getProduct(const string& id) const {
    auto it = products.find(id);
    return it == products.end() ? nullptr : &it->second;
}

bool InMemoryInventoryService::reduceStock(const string& id, int qty) {
    auto it = products.find(id);
    if (it == products.end())     return false;
    if (qty <= 0)                 return false;
    if (it->second.quantity < qty) return false;
    it->second.quantity -= qty;
    return true;
}

bool InMemoryInventoryService::restoreStock(const string& id, int qty) {
    auto it = products.find(id);
    if (it == products.end()) return false;
    if (qty <= 0)             return false;
    it->second.quantity += qty;
    return true;
}
