#include "../include/shipment.h"
#include "../include/record_format.h"

#include <iostream>
#include <stdexcept>

using namespace std;

Shipment::Shipment(string sid, string oid)
    : shipmentId(sid),
      orderId(oid),
      status(ShipmentStatus::PENDING) {}

void Shipment::updateStatus(ShipmentStatus s) {
    status = s;
}

TrackingInfo Shipment::track() const {
    return TrackingInfo{
        carrier,
        trackingNo,
        shipmentStatusToString(status),
        estimatedDelivery};
}

string Shipment::toJSON() const {
    return string("SHIP|") + shipmentId + '|' + orderId + '|' + carrier + '|' + trackingNo + '|' +
           shipmentStatusToString(status) + '|' + estimatedDelivery;
}

Shipment Shipment::fromJSON(const string& line) {
    auto p = splitPipe(line);
    if (p.size() < 7 || p[0] != "SHIP")
        throw runtime_error("Shipment record: bad line");
    Shipment s;
    s.shipmentId        = p[1];
    s.orderId           = p[2];
    s.carrier           = p[3];
    s.trackingNo        = p[4];
    s.status            = shipmentStatusFromString(p[5]);
    s.estimatedDelivery = p[6];
    return s;
}

ostream& operator<<(ostream& os, const Shipment& sh) {
    os << "Shipment[" << sh.getShipmentId() << "] order=" << sh.getOrderId()
       << " carrier=" << sh.getCarrier()
       << " track=" << sh.getTrackingNo()
       << " status=" << shipmentStatusToString(sh.getStatus());
    if (!sh.getEstimatedDelivery().empty())
        os << " eta=" << sh.getEstimatedDelivery();
    return os;
}
