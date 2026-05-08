// Demo driver for Sales & Orders — other ERP modules stay out of this tree on purpose.
#include "../include/file_manager.h"
#include "../include/inventory_service.h"
#include "../include/order_manager.h"
#include "../include/sales_report.h"

#include <iomanip>
#include <iostream>
using namespace std;

static void section(const string& title) {
    cout << "\n##### " << title << " #####\n";
}

static void seedInventory(InMemoryInventoryService& inv) {
    inv.addProduct({"P-001", "Wireless Mouse",   25.00, 50});
    inv.addProduct({"P-002", "Mechanical KB",    89.50, 20});
    inv.addProduct({"P-003", "27\" Monitor",    220.00, 12});
    inv.addProduct({"P-004", "USB-C Hub",        35.75, 30});
}

static void dumpInventory(const InMemoryInventoryService& inv) {
    cout << "  Current stock:\n";
    for (const auto& kv : inv.getAll()) {
        const auto& p = kv.second;
        cout << "    " << p.productId
             << "  " << left << setw(18) << p.name
             << "  $" << fixed << setprecision(2) << p.price
             << "   qty=" << p.quantity << '\n';
    }
}

int main() {
    cout << "ERP System -- Sales & Orders module demo\n";
    cout << "========================================\n";

    InMemoryInventoryService inventory;
    seedInventory(inventory);

    OrderManager* om = OrderManager::getInstance();
    om->setInventoryService(&inventory);

    section("Register customers");
    Customer* alice = om->addCustomer("alice@example.com", CustomerTier::STANDARD, 0.0, 0);
    Customer* bob   = om->addCustomer("bob@example.com", CustomerTier::STANDARD, 0.0, 0);
    om->listCustomers();

    section("Create order for Alice and add items");
    Order* o1 = om->createOrder(alice->getCustomerId());
    om->addItemToOrder(o1->getOrderId(), "P-001", 2);
    om->addItemToOrder(o1->getOrderId(), "P-003", 1);
    om->addItemToOrder(o1->getOrderId(), "P-004", 3);

    cout << *o1 << '\n';
    cout << "  >> Calculated total: $"
         << fixed << setprecision(2)
         << o1->calculateTotal() << '\n';

    section("Confirm order -- stock decreases automatically");
    cout << "Before confirm:\n"; dumpInventory(inventory);
    om->confirmOrder(o1->getOrderId());
    cout << "After  confirm:\n"; dumpInventory(inventory);

    section("Bob's order -- will be cancelled to show stock restore");
    Order* o2 = om->createOrder(bob->getCustomerId());
    om->addItemToOrder(o2->getOrderId(), "P-002", 5);
    om->confirmOrder  (o2->getOrderId());
    cout << "After Bob's confirm:\n"; dumpInventory(inventory);

    om->cancelOrder(o2->getOrderId());
    cout << "After Bob's cancel (stock restored):\n";
    dumpInventory(inventory);

    section("Advance Alice's order through the lifecycle");
    om->advanceOrder(o1->getOrderId());
    om->advanceOrder(o1->getOrderId());
    om->advanceOrder(o1->getOrderId());

    section("Second completed order for Alice (gives the report variety)");
    Order* o3 = om->createOrder(alice->getCustomerId());
    om->addItemToOrder(o3->getOrderId(), "P-001", 4);
    om->addItemToOrder(o3->getOrderId(), "P-004", 2);
    om->confirmOrder (o3->getOrderId());
    om->advanceOrder (o3->getOrderId());
    om->advanceOrder (o3->getOrderId());
    om->advanceOrder (o3->getOrderId());

    om->listOrders();

    section("Generate Sales Report");
    vector<const Order*> completed = om->getOrdersByStatus(OrderStatus::COMPLETED);

    SalesReport report{
        "RPT-S-0001",
        DateRange{"", ""},
        completed,
        "alice@example.com"};

    report.generate();
    cout << report << '\n';

    section("Export Sales Report to exports/");
    FileManager* fmreport = FileManager::getInstance();
    if (!fmreport->exportCSV(report))
        cerr << "  CSV  export failed\n";
    if (!fmreport->writeText("exports/sales_report.dat",
                             report.exportFormat(ExportFormat::RECORD)))
        cerr << "  record export failed\n";
    cout << "Wrote exports/sales_report.csv and exports/sales_report.dat\n";

    section("Persist to data/*.dat");
    if (!om->saveState("data/")) {
        cerr << "save failed\n";
        return 1;
    }
    cout << "Saved customers.dat, orders.dat, counters.dat into data/\n";

    section("Reload into a fresh OrderManager instance");
    OrderManager::destroyInstance();
    OrderManager* om2 = OrderManager::getInstance();
    om2->setInventoryService(&inventory);
    om2->loadState("data/");

    om2->listCustomers();
    om2->listOrders();

    OrderManager::destroyInstance();
    return 0;
}
