#ifndef AUDITABLE_ENTITY_H
#define AUDITABLE_ENTITY_H

#include "entity.h"
#include "notifiable.h"
#include <sstream>
#include <string>

struct AuditLog {
    std::string summary;
};

class AuditableEntity : public Entity, public Notifiable {
protected:
    std::string createdBy;
    std::string updatedBy;
    int         version = 1;

    Observer* notifySink = nullptr;

public:
    AuditableEntity() = default;
    AuditableEntity(std::string entityId,
                    DateTime    created,
                    DateTime    updated      = "",
                    std::string createdByUser  = "",
                    std::string updatedByUser  = "")
        : Entity(entityId, created, updated),
          createdBy(createdByUser),
          updatedBy(updatedByUser),
          version(1) {}

    AuditLog getAuditLog() const {
        std::ostringstream oss;
        oss << "v" << version << " createdBy=" << createdBy
            << " updatedBy=" << updatedBy;
        return AuditLog{oss.str()};
    }

    bool validate() const override { return !getId().empty(); }

    void notify(const std::string& event) override {
        if (notifySink) notifySink->update(event);
    }
    void subscribe(Observer* observer) override { notifySink = observer; }
    void unsubscribe(Observer* observer) override {
        if (notifySink == observer) notifySink = nullptr;
    }

protected:
    const std::string& getCreatedBy() const { return createdBy; }
    const std::string& getUpdatedBy() const { return updatedBy; }
    int                getVersion() const { return version; }

    void setCreatedBy(std::string v) { createdBy.swap(v); }
    void setUpdatedBy(std::string v) { updatedBy.swap(v); }
    void setVersion(int v) { version = v; }
    void bumpVersion() { ++version; }
};

#endif
