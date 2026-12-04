#include "TestSupport.h"
using namespace repair;
using namespace repair::test;

TEST(Stock, SupplierAndPurchases) {
    Supplier vendor("Детали", contact(), address(), 2);
    EXPECT_THROW(vendor.expectedDay(1), InvalidStateException);
    vendor.approve();
    EXPECT_EQ(vendor.expectedDay(1), 3);
    EXPECT_TRUE(vendor.servesArea(address()));
    EXPECT_EQ(vendor.name(), "Детали");
    const Part part("P1", "Модуль", "phone", 50, true);
    EXPECT_TRUE(part.fits(device()));
    EXPECT_FALSE(part.fits(device("laptop")));
    EXPECT_EQ(part.cost(2), 100);
    EXPECT_EQ(part.sku(), "P1");
    EXPECT_EQ(part.name(), "Модуль");
    EXPECT_TRUE(part.isSafetyCritical());
    PurchaseOrder purchase(vendor, part, 10, 1);
    EXPECT_EQ(purchase.expectedDay(), 3);
    EXPECT_EQ(purchase.remainingCost(), 500);
    auto delivered = purchase.receive(3, 3);
    EXPECT_EQ(delivered->receivedDay(), 3);
    EXPECT_EQ(delivered->supplier().name(), vendor.name());
    EXPECT_EQ(purchase.remaining(), 7);
    EXPECT_THROW(purchase.receive(8, 4), InvalidStateException);
    purchase.cancel();
    EXPECT_EQ(purchase.remaining(), 0);
    EXPECT_THROW(purchase.cancel(), InvalidStateException);
}
TEST(Stock, ReserveCancelConsumeAndDestructor) {
    auto stock = batch();
    EXPECT_EQ(stock->stockValue(), 500);
    EXPECT_THROW(stock->reserve(11), InsufficientStockException);
    EXPECT_THROW(stock->consumeReserved(1), InvalidStateException);
    EXPECT_THROW(StockReservation(nullptr, 1), InvalidDataException);
    {
        StockReservation reservation(stock, 3);
        EXPECT_EQ(stock->available(), 7);
        EXPECT_EQ(reservation.quantity(), 3);
        EXPECT_EQ(reservation.value(), 150);
        EXPECT_EQ(reservation.part().sku(), "P1");
        EXPECT_TRUE(reservation.isActive());
    }
    EXPECT_EQ(stock->available(), 10);
    StockReservation cancelled(stock, 2);
    cancelled.cancel();
    EXPECT_THROW(cancelled.cancel(), InvalidStateException);
    EXPECT_THROW(cancelled.consume(), InvalidStateException);
    StockReservation used(stock, 4);
    used.consume();
    EXPECT_FALSE(used.isActive());
    EXPECT_EQ(stock->stockValue(), 300);
    EXPECT_EQ(stock->available(), 6);
}
TEST(Stock, WarehouseCompatibilityAndLowStock) {
    Warehouse warehouse("Склад", address(), 2);
    auto first = batch(5);
    auto second = batch(2);
    warehouse.addBatch(first);
    warehouse.addBatch(second);
    EXPECT_THROW(warehouse.addBatch(first), InvalidDataException);
    EXPECT_THROW(warehouse.addBatch(nullptr), InvalidDataException);
    EXPECT_EQ(warehouse.availableQuantity("P1"), 7);
    EXPECT_EQ(warehouse.stockValue(), 350);
    EXPECT_TRUE(warehouse.address().sameArea(address()));
    EXPECT_EQ(warehouse.batches().size(), 2u);
    EXPECT_THROW(warehouse.reserve("P1", 1, device("laptop")), IncompatiblePartException);
    EXPECT_THROW(warehouse.reserve("P1", 6, device()), InsufficientStockException);
    EXPECT_THROW(warehouse.reserve("missing", 1, device()), InsufficientStockException);
    auto reserved = warehouse.reserve("P1", 5, device());
    EXPECT_EQ(reserved->quantity(), 5);
    EXPECT_TRUE(warehouse.needsReorder("P1"));
    auto reserveSecond = warehouse.reserve("P1", 1, device());
    EXPECT_EQ(second->available(), 1);
    reserved->cancel();
    EXPECT_FALSE(warehouse.needsReorder("P1"));
}
TEST(Stock, ToolResourceAndService) {
    Tool tool("Измеритель", "phone", 1);
    EXPECT_EQ(tool.name(), "Измеритель");
    EXPECT_TRUE(tool.suitable(device()));
    EXPECT_THROW(tool.use(device("laptop")), ToolUnavailableException);
    tool.use(device());
    EXPECT_FALSE(tool.ready());
    EXPECT_THROW(tool.use(device()), ToolUnavailableException);
    tool.service();
    EXPECT_TRUE(tool.ready());
    ToolKit tools("Набор");
    EXPECT_FALSE(tools.canUse(device()));
    EXPECT_THROW(tools.useFor(device()), ToolUnavailableException);
    tools.addTool(tool);
    EXPECT_THROW(tools.addTool(tool), InvalidDataException);
    tools.useFor(device());
    EXPECT_EQ(tools.applications(), 1);
    EXPECT_FALSE(tools.canUse(device()));
    tools.serviceAll();
    EXPECT_TRUE(tools.canUse(device()));
}
TEST(Repair, TaskAndPlanValidation) {
    RepairTask task("Ремонт", "phone", 20, true);
    EXPECT_TRUE(task.matches(device()));
    EXPECT_EQ(task.description(), "Ремонт");
    EXPECT_EQ(task.remaining(), 20);
    EXPECT_TRUE(task.needsPart());
    EXPECT_THROW(task.record(21), InvalidDataException);
    task.record(10);
    EXPECT_FALSE(task.isComplete());
    task.record(10);
    EXPECT_TRUE(task.isComplete());
    EXPECT_THROW((void)RepairPlan(DiagnosticReport(device())), DiagnosisIncompleteException);
    EXPECT_THROW(RepairPlan(diagnosis(device(), false, false)), UnrepairableDeviceException);
    RepairPlan repair(diagnosis(device()));
    EXPECT_THROW(repair.approve(), InvalidStateException);
    EXPECT_THROW(repair.addTask(task), InvalidStateException);
    repair.addTask(RepairTask("A", "phone", 15, false));
    EXPECT_THROW(repair.approve(), InvalidStateException);
    repair.addTask(RepairTask("B", "phone", 20, true));
    repair.approve();
    EXPECT_EQ(repair.tasks().size(), 2u);
    EXPECT_EQ(repair.plannedDuration(), 35);
    EXPECT_THROW(repair.addTask(RepairTask("C", "phone", 10, false)), InvalidStateException);
    EXPECT_THROW(repair.performNext(16), InvalidStateException);
    repair.performNext(15);
    EXPECT_EQ(repair.nextRemaining(), 20);
    repair.performNext(20);
    EXPECT_TRUE(repair.isComplete());
}
TEST(Repair, JobValidatesAndReleasesResources) {
    auto technician = master();
    const auto repair = plan(diagnosis(device()), 20);
    auto assignment = std::make_shared<WorkAssignment>(technician, device(), 20, 1);
    EXPECT_THROW(RepairJob(repair, assignment, {}), InsufficientStockException);
    EXPECT_THROW(RepairJob(repair, nullptr, {}), InvalidStateException);
    auto stock = batch();
    auto reserved = std::make_shared<StockReservation>(stock, 2);
    RepairJob job(repair, assignment, {reserved});
    EXPECT_EQ(technician->availableMinutes(), 100);
    ToolKit tools("Комплект");
    EXPECT_THROW(job.performNext(20, tools), ToolUnavailableException);
    EXPECT_THROW(job.finish(), InvalidStateException);
    EXPECT_THROW(job.performNext(21, tools), InvalidStateException);
    tools.addTool(Tool("Инструмент", "phone", 10));
    job.performNext(10, tools);
    job.performNext(10, tools);
    EXPECT_TRUE(job.plan().isComplete());
    EXPECT_EQ(job.actualCost(), 110);
    job.finish();
    EXPECT_TRUE(job.isFinished());
    EXPECT_EQ(job.assignment().spentMinutes(), 20);
    EXPECT_EQ(stock->available(), 8);
    EXPECT_EQ(technician->availableMinutes(), 120);
    EXPECT_THROW(job.cancel(), InvalidStateException);
    auto other = std::make_shared<StockReservation>(stock, 1);
    auto next = std::make_shared<WorkAssignment>(technician, device(), 20, 1);
    RepairJob cancelled(repair, next, {other});
    cancelled.cancel();
    EXPECT_EQ(stock->available(), 8);
    EXPECT_FALSE(other->isActive());
    EXPECT_THROW(RepairJob(repair, next, {other}), IncompatiblePartException);
}
TEST(Pricing, EstimateDiscountAndTariff) {
    ServicePolicy policy(20, 25, 90, 14);
    EXPECT_EQ(policy.dueDay(1, false), 15);
    EXPECT_EQ(policy.dueDay(1, true), 8);
    EXPECT_EQ(policy.warrantyDays(device()), 90);
    EXPECT_EQ(policy.warrantyDays(device("phone", 6)), 45);
    EXPECT_EQ(policy.urgentPercent(), 25);
    EXPECT_EQ(policy.diagnosticFee(), 20);
    ServicePrice tariff("phone", 60, 20, 30);
    EXPECT_EQ(tariff.quoteLabor(1), 30);
    EXPECT_EQ(tariff.quoteLabor(60), 60);
    EXPECT_TRUE(tariff.supports(device()));
    EXPECT_EQ(tariff.category(), "phone");
    StockReservation reservation(batch(), 2);
    EXPECT_EQ(tariff.quoteParts(reservation), 120);
    EstimateLine line("Работа", 2, 40, true);
    EXPECT_EQ(line.total(), 80);
    EXPECT_EQ(line.discountAmount(10), 8);
    EXPECT_NE(line.summary().find("40"), std::string::npos);
    Estimate quote(10, 25);
    EXPECT_THROW(quote.approve(), InvalidStateException);
    quote.addLine(line);
    quote.addLine(EstimateLine("Диагностика", 1, 20, false));
    EXPECT_EQ(quote.subtotal(), 100);
    EXPECT_EQ(quote.discountAmount(), 8);
    EXPECT_EQ(quote.total(), 115);
    quote.approve();
    EXPECT_TRUE(quote.isApproved());
    EXPECT_THROW(quote.addLine(line), InvalidStateException);
    PricingService pricing(policy);
    EXPECT_THROW(pricing.priceFor(device()), InvalidDataException);
    pricing.registerPrice(tariff);
    EXPECT_THROW(pricing.registerPrice(tariff), InvalidDataException);
    auto part = std::make_shared<StockReservation>(batch(), 1);
    EXPECT_EQ(pricing.quote(*customer(true), plan(diagnosis(device())), {part}, false).total(), 134);
    EXPECT_EQ(pricing.quotesIssued(), 1);
    EXPECT_THROW(pricing.quote(*customer(), RepairPlan(diagnosis(device())), {}, false), InvalidStateException);
    EXPECT_THROW(pricing.quote(*customer(), plan(diagnosis(device())), {nullptr}, false), IncompatiblePartException);
}

TEST(Repair, PreventDuplicateAndLostReservation) {
    auto technician = master();
    auto repair = plan(diagnosis(device()), 20);
    auto assignment = std::make_shared<WorkAssignment>(technician, device(), 20, 1);
    auto part = std::make_shared<StockReservation>(batch(), 1);
    EXPECT_THROW(RepairJob(repair, assignment, {part, part}), InvalidDataException);
    auto startedPlan = repair;
    startedPlan.performNext(1);
    EXPECT_THROW(RepairJob(startedPlan, assignment, {part}), InvalidStateException);
    RepairJob job(repair, assignment, {part});
    ToolKit tools("Комплект");
    tools.addTool(Tool("Инструмент", "phone", 2));
    job.performNext(20, tools);
    part->cancel();
    EXPECT_THROW(job.finish(), InvalidStateException);
    job.cancel();
    EXPECT_EQ(technician->availableMinutes(), 120);
}
