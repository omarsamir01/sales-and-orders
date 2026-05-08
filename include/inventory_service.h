#ifndef INVENTORY_SERVICE_H
#define INVENTORY_SERVICE_H

#include <string>
#include <unordered_map>

// Demo catalog for tests only — replace when the Inventory module lands.
struct ProductInfo {
    std::string productId;
    std::string name;
    double      price;
    int         quantity;
};

class IInventoryService {
public:
    virtual ~IInventoryService() = default;
    virtual const ProductInfo* getProduct(const std::string& productId) const = 0;
    virtual bool reduceStock(const std::string& productId, int qty) = 0;
    virtual bool restoreStock(const std::string& productId, int qty) = 0;
};

class InMemoryInventoryService : public IInventoryService {
    std::unordered_map<std::string, ProductInfo> products;

public:
    void addProduct(const ProductInfo& p);
    const ProductInfo* getProduct(const std::string& productId) const override;
    bool reduceStock(const std::string& productId, int qty) override;
    bool restoreStock(const std::string& productId, int qty) override;
    const std::unordered_map<std::string, ProductInfo>& getAll() const { return products; }
};

#endif
