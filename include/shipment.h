#ifndef SHIPMENT_H
#define SHIPMENT_H

#include "domain_types.h"
#include <ostream>
#include <string>

enum class ShipmentStatus {
    PENDING,
    IN_TRANSIT,
    DELIVERED,
    CANCELLED
};

inline std::string shipmentStatusToString(ShipmentStatus s) {
    switch (s) {
        case ShipmentStatus::PENDING:    return "PENDING";
        case ShipmentStatus::IN_TRANSIT: return "IN_TRANSIT";
        case ShipmentStatus::DELIVERED:  return "DELIVERED";
        case ShipmentStatus::CANCELLED:  return "CANCELLED";
    }
    return "PENDING";
}

inline ShipmentStatus shipmentStatusFromString(const std::string& s) {
    if (s == "IN_TRANSIT") return ShipmentStatus::IN_TRANSIT;
    if (s == "DELIVERED")  return ShipmentStatus::DELIVERED;
    if (s == "CANCELLED")  return ShipmentStatus::CANCELLED;
    if (s == "PREPARING" || s == "AWAITING_FULFILLMENT")
        return ShipmentStatus::PENDING;
    return ShipmentStatus::PENDING;
}

struct TrackingInfo {
    std::string carrier;
    std::string trackingNo;
    std::string status;
    Date        estimatedDelivery;
};

class Shipment {
private:
    std::string     shipmentId;
    std::string     orderId;
    std::string     carrier;
    std::string     trackingNo;
    ShipmentStatus  status          = ShipmentStatus::PENDING;
    Date            estimatedDelivery;

public:
    Shipment() = default;
    Shipment(std::string shipmentId, std::string orderId);

    void updateStatus(ShipmentStatus s);
    TrackingInfo track() const;

    const std::string& getShipmentId()        const { return shipmentId; }
    const std::string& getOrderId()           const { return orderId; }
    const std::string& getCarrier()           const { return carrier; }
    const std::string& getTrackingNo()        const { return trackingNo; }
    ShipmentStatus     getStatus()            const { return status; }
    const Date&        getEstimatedDelivery() const { return estimatedDelivery; }

    void setCarrier           (const std::string& c) { carrier = c; }
    void setTrackingNo        (const std::string& t) { trackingNo = t; }
    void setEstimatedDelivery (const Date& d) { estimatedDelivery = d; }

    std::string toJSON() const;
    static Shipment fromJSON(const std::string& jsonText);
};

std::ostream& operator<<(std::ostream& os, const Shipment& s);

#endif
