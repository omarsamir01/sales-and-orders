#ifndef ENTITY_FACTORY_H
#define ENTITY_FACTORY_H

#include <string>

class Account;
class Item;
class Order;
class User;

class EntityFactory {
public:
    EntityFactory() = delete;

    static User*    createUser(const std::string& type, const std::string& data);
    static Item*    createItem(const std::string& type, const std::string& data);
    static Account* createAccount(const std::string& type, const std::string& data);
    static Order    createOrder(const std::string& customerId);
};

#endif
