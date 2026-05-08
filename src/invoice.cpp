#include "../include/invoice.h"
#include "../include/order.h"
#include "../include/record_format.h"

#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

using namespace std;

static string todayYmd() {
    time_t t = time(nullptr);
    tm     tmv{};
#if defined(_WIN32)
    localtime_s(&tmv, &t);
#else
    localtime_r(&t, &tmv);
#endif
    ostringstream oss;
    oss << setfill('0') << setw(4) << (tmv.tm_year + 1900) << '-'
        << setw(2) << (tmv.tm_mon + 1) << '-'
        << setw(2) << tmv.tm_mday;
    return oss.str();
}

static string addDaysYmd(const string& ymd, int days) {
    int         y = 0, m = 0, d = 0;
    char        dash = 0;
    istringstream iss(ymd);
    if (!(iss >> y >> dash >> m >> dash >> d) || dash != '-')
        return ymd;
    tm tmv{};
    tmv.tm_year = y - 1900;
    tmv.tm_mon  = m - 1;
    tmv.tm_mday = d;
    tmv.tm_hour = 12;
    time_t t = mktime(&tmv);
    if (t == static_cast<time_t>(-1)) return ymd;
    t += static_cast<time_t>(static_cast<long long>(days) * 86400LL);
#if defined(_WIN32)
    localtime_s(&tmv, &t);
#else
    localtime_r(&t, &tmv);
#endif
    ostringstream oss;
    oss << setfill('0') << setw(4) << (tmv.tm_year + 1900) << '-'
        << setw(2) << (tmv.tm_mon + 1) << '-'
        << setw(2) << tmv.tm_mday;
    return oss.str();
}

Invoice::Invoice(string iid, string oid)
    : invoiceId(iid),
      orderId(oid) {}

void Invoice::generate() {
    static constexpr double kTaxRate = 0.08;
    if (!generateOrderRef_) return;
    orderId    = generateOrderRef_->getOrderId();
    issuedDate = todayYmd();
    dueDate    = addDaysYmd(issuedDate, 30);
    amount     = generateOrderRef_->calculateTotal();
    tax        = amount * kTaxRate;
    isPaid     = false;
}

void Invoice::markPaid() {
    isPaid = true;
}

string Invoice::toJSON() const {
    ostringstream oss;
    oss << "INV|" << invoiceId << '|' << orderId << '|' << issuedDate << '|' << dueDate << '|'
        << amount << '|' << tax << '|' << (isPaid ? "1" : "0");
    return oss.str();
}

Invoice Invoice::fromJSON(const string& line) {
    auto p = splitPipe(line);
    if (p.size() < 8 || p[0] != "INV")
        throw runtime_error("Invoice record: bad line");
    Invoice inv;
    inv.invoiceId  = p[1];
    inv.orderId    = p[2];
    inv.issuedDate = p[3];
    inv.dueDate    = p[4];
    inv.amount     = stod(p[5]);
    inv.tax        = stod(p[6]);
    inv.isPaid     = (p[7] == "1");
    return inv;
}

ostream& operator<<(ostream& os, const Invoice& inv) {
    os << "Invoice[" << inv.getInvoiceId() << "] order=" << inv.getOrderId()
       << " amt=" << fixed << setprecision(2) << inv.getAmount()
       << " tax=" << inv.getTax()
       << " total=" << (inv.getAmount() + inv.getTax())
       << " paid=" << (inv.getIsPaid() ? "yes" : "no");
    return os;
}
