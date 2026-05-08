#ifndef SALES_REPORT_H
#define SALES_REPORT_H

#include "item.h"
#include "order.h"
#include "report.h"
#include <map>
#include <string>
#include <vector>

class SalesReport : public Report {
private:
    DateRange                 period;
    std::vector<const Order*> sourceOrders;
    double                    totalRevenue = 0.0;

    int                           totalOrders       = 0;
    double                        averageOrderValue = 0.0;
    std::map<std::string, double> salesByProduct;
    std::map<std::string, int>    quantityByProduct;
    bool                          generated = false;

    bool dateInPeriod(const std::string& date) const;

public:
    SalesReport(std::string              reportId,
                DateRange                period,
                std::vector<const Order*> orders,
                std::string              generatedBy = "system");

    void generate() override;

    std::vector<SimpleItem> getTopProducts() const;

    std::string exportFormat(ExportFormat format) override;
    void        streamTo(std::ostream& os) const override;

private:
    std::string renderConsole() const;
    std::string renderCsv() const;
    std::string renderRecord() const;
};

#endif
