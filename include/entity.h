#ifndef ENTITY_H
#define ENTITY_H

#include "domain_types.h"
#include <string>

class Entity {
protected:
    std::string id;
    DateTime    createdAt;
    DateTime    updatedAt;
    bool        isDeleted = false;

public:
    Entity() = default;
    Entity(std::string entityId, DateTime created, DateTime updated = "")
        : id(entityId),
          createdAt(created),
          updatedAt(updated.empty() ? createdAt : updated) {}

    virtual ~Entity() = default;

    virtual bool        validate() const = 0;
    virtual std::string toJSON() const     = 0;

    const std::string& getId()        const { return id; }
    const DateTime&    getCreatedAt() const { return createdAt; }
    const DateTime&    getUpdatedAt() const { return updatedAt; }
    bool               getIsDeleted() const { return isDeleted; }

protected:
    void setId(std::string v) { id.swap(v); }
    void setCreatedAt(std::string v) { createdAt.swap(v); }
    void setUpdatedAt(std::string v) { updatedAt.swap(v); }
    void setIsDeleted(bool v) { isDeleted = v; }

    friend bool operator==(const Entity& a, const Entity& b) { return a.id == b.id; }
};

#endif
