#include "../include/sales_report.h"

#include <algorithm>
#include <iomanip>
#include <sstream>

using namespace std;

SalesReport::SalesReport(string reportId,
                         DateRange  period_,
                         vector<const Order*> orders,
                         string     generatedBy)
    : Report(reportId, generatedBy),
      period(period_),
      sourceOrders(orders) {}

bool SalesReport::dateInPeriod(const string& date) const {
    if (!period.start.empty() && date < period.start) return false;
    if (!period.end.empty() && date > period.end) return false;
    return true;
}

void SalesReport::generate() {
    totalRevenue        = 0.0;
    totalOrders         = 0;
    averageOrderValue   = 0.0;
    salesByProduct.clear();
    quantityByProduct.clear();

    for (const Order* o : sourceOrders) {
        if (!o) continue;
        if (o->getStatus() != OrderStatus::COMPLETED) continue;
        if (!dateInPeriod(o->getCreatedAt())) continue;

        ++totalOrders;
        totalRevenue += o->calculateTotal();

        for (const OrderItem& item : o->getItems()) {
            salesByProduct[item.getItemId()] += item.getSubtotal();
            quantityByProduct[item.getItemId()] += item.getQty();
        }
    }

    averageOrderValue = (totalOrders > 0) ? (totalRevenue / totalOrders) : 0.0;
    generated         = true;
    stampGeneratedAt();
}

vector<SimpleItem> SalesReport::getTopProducts() const {
    vector<string> keys;
    keys.reserve(salesByProduct.size());
    for (const auto& kv : salesByProduct) keys.push_back(kv.first);
    sort(keys.begin(), keys.end(), [&](const string& a, const string& b) {
        return salesByProduct.at(a) > salesByProduct.at(b);
    });

    vector<SimpleItem> out;
    for (const string& k : keys) {
        out.push_back(SimpleItem(k, "", "", k, 0.0, 1));
    }
    return out;
}

string SalesReport::exportFormat(ExportFormat format) {
    if (!generated) generate();
    switch (format) {
        case ExportFormat::CONSOLE: return renderConsole();
        case ExportFormat::CSV:     return renderCsv();
        case ExportFormat::RECORD:  return renderRecord();
    }
    return renderConsole();
}

void SalesReport::streamTo(ostream& os) const {
    if (!generated) {
        os << "[SalesReport] (not generated yet -- call generate() first)\n";
        return;
    }
    os << renderConsole();
}

string SalesReport::renderConsole() const {
    ostringstream oss;
    oss << fixed << setprecision(2);
    oss << "\n+============================================================+\n";
    oss << "  SalesReport\n";
    oss << "+============================================================+\n";
    oss << "  Report ID    : " << reportId << '\n';
    oss << "  Generated    : " << generatedAt << " by " << generatedBy << '\n';
    oss << "  Period       : "
        << (period.start.empty() ? "ALL" : period.start) << " .. "
        << (period.end.empty() ? "ALL" : period.end) << '\n';
    oss << "------------------------------------------------------------\n";
    oss << "  Total revenue         : $" << totalRevenue << '\n';
    oss << "  Total orders          : " << totalOrders << '\n';
    oss << "  Average order value   : $" << averageOrderValue << '\n';
    oss << "------------------------------------------------------------\n";
    oss << "  Sales by product:\n";
    if (salesByProduct.empty()) {
        oss << "    (no completed sales in this period)\n";
    } else {
        oss << "    " << left
            << setw(24) << "Product"
            << setw(8) << "Qty"
            << setw(12) << "Revenue" << '\n';
        for (const auto& kv : salesByProduct) {
            int qty = 0;
            auto qIt = quantityByProduct.find(kv.first);
            if (qIt != quantityByProduct.end()) qty = qIt->second;
            oss << "    " << left
                << setw(24) << kv.first
                << setw(8) << qty
                << "$" << setw(11) << fixed << setprecision(2) << kv.second
                << '\n';
        }
    }
    oss << "------------------------------------------------------------\n";
    oss << "  Top products (by revenue):\n";
    auto top = getTopProducts();
    if (top.empty()) {
        oss << "    (none)\n";
    } else {
        const int cap = min<size_t>(top.size(), 3);
        for (int i = 0; i < cap; ++i)
            oss << "    " << (i + 1) << ". " << top[static_cast<size_t>(i)].displayDetails() << '\n';
    }
    oss << "+============================================================+\n";
    return oss.str();
}

string SalesReport::renderCsv() const {
    ostringstream oss;
    oss << fixed << setprecision(2);
    oss << "ReportId," << reportId << '\n';
    oss << "GeneratedAt," << generatedAt << '\n';
    oss << "GeneratedBy," << generatedBy << '\n';
    oss << "PeriodStart," << period.start << '\n';
    oss << "PeriodEnd," << period.end << '\n';
    oss << '\n';
    oss << "TotalRevenue," << totalRevenue << '\n';
    oss << "TotalOrders," << totalOrders << '\n';
    oss << "AverageOrderValue," << averageOrderValue << '\n';
    oss << '\n';
    oss << "Product,Quantity,Revenue\n";
    for (const auto& kv : salesByProduct) {
        int qty = 0;
        auto qIt = quantityByProduct.find(kv.first);
        if (qIt != quantityByProduct.end()) qty = qIt->second;
        oss << kv.first << ',' << qty << ',' << kv.second << '\n';
    }
    return oss.str();
}

string SalesReport::renderRecord() const {
    ostringstream oss;
    oss << fixed << setprecision(2);
    oss << "HDR|" << reportId << '|' << generatedAt << '|' << generatedBy << '|'
        << period.start << '|' << period.end << '\n';
    oss << "METRICS|" << totalRevenue << '|' << totalOrders << '|'
        << averageOrderValue << '\n';
    for (const auto& kv : salesByProduct) {
        int qty = 0;
        auto qIt = quantityByProduct.find(kv.first);
        if (qIt != quantityByProduct.end()) qty = qIt->second;
        oss << "LINE|" << kv.first << '|' << qty << '|' << kv.second << '\n';
    }
    for (const auto& it : getTopProducts())
        oss << "TOP|" << it.getItemId() << '\n';
    return oss.str();
}
