#include "TestSupport.h"
using namespace repair;
using namespace repair::test;

TEST(Validation, BoundariesAndArithmetic) {
    EXPECT_THROW(requireText("   ", "text"), InvalidDataException);
    EXPECT_THROW(requireRange(4, 0, 3, "range"), InvalidDataException);
    EXPECT_THROW(requireMoney(-1), InvalidDataException);
    EXPECT_THROW(addMoney(maxMoney, 1), InvalidDataException);
    EXPECT_THROW(multiplyMoney(maxMoney, 2), InvalidDataException);
    EXPECT_EQ(multiplyMoney(100, 0), 0);
    EXPECT_EQ(percentOf(101, 25), 25);
    EXPECT_THROW(percentOf(10, 101), InvalidDataException);
    EXPECT_THROW(addQuantity(maxQuantity, 1), InvalidDataException);
}
TEST(Customer, ContactFallbackAndDiscount) {
    EXPECT_TRUE(contact().canCall());
    EXPECT_TRUE(contact().canEmail());
    EXPECT_EQ(contact().destination(), contact().phone());
    EXPECT_EQ(ContactInfo("", "a@b.c", true).destination(), "a@b.c");
    EXPECT_EQ(ContactInfo("123", "bad", false).destination(), "123");
    EXPECT_THROW(ContactInfo("bad", "bad", false).destination(), ContactUnavailableException);
    EXPECT_FALSE(ContactInfo("", "@bad", false).canEmail());
    EXPECT_EQ(contact().email(), "a@example.org");
    auto client = customer();
    EXPECT_EQ(client->discountPercent(), 0);
    EXPECT_EQ(customer(true)->discountPercent(), Customer::businessDiscount);
    for (int i = 0; i < Customer::loyaltyThreshold; ++i) { client->recordCompletedRepair(); }
    EXPECT_EQ(client->completedRepairs(), 3);
    EXPECT_EQ(client->discountPercent(), Customer::loyaltyDiscount);
    EXPECT_TRUE(client->address().sameArea(address()));
    EXPECT_FALSE(client->address().sameArea(Address("Гродно", "Улица", "1", "220000")));
    EXPECT_NE(client->address().format().find("220000"), std::string::npos);
    EXPECT_EQ(client->name(), "Иван");
    EXPECT_TRUE(client->canBeNotified());
}
TEST(Device, IdentityCategoryAndStatus) {
    auto target = device();
    EXPECT_TRUE(target.sameDevice(device()));
    EXPECT_FALSE(target.sameDevice(Device("SN2", "Brand", "Model", "phone", 2)));
    EXPECT_TRUE(target.matchesCategory("phone"));
    EXPECT_EQ(target.category(), "phone");
    EXPECT_EQ(target.serial(), "SN1");
    EXPECT_NE(target.description().find("Model"), std::string::npos);
    EXPECT_FALSE(target.requiresExtraInspection());
    EXPECT_TRUE(device("phone", 8).requiresExtraInspection());
    EXPECT_FALSE(target.isWorking());
    target.markRestored();
    EXPECT_TRUE(target.isWorking());
    EXPECT_THROW(Device("", "A", "B", "phone", 1), InvalidDataException);
}
TEST(Intake, ReceiptAndCapacity) {
    ReceptionDesk desk(1);
    IntakeRequest request(customer(), device(), "Дефект", true);
    EXPECT_EQ(request.priority(), IntakeRequest::urgentPriority);
    EXPECT_EQ(request.complaint(), "Дефект");
    EXPECT_TRUE(request.isUrgent());
    EXPECT_FALSE(request.isAccepted());
    IntakeChecklist checklist("царапина", true);
    EXPECT_TRUE(checklist.addAccessory("кабель"));
    EXPECT_FALSE(checklist.addAccessory("кабель"));
    EXPECT_THROW(IntakeReceipt(1, request, checklist, 1), InvalidStateException);
    auto receipt = desk.accept(request, checklist);
    EXPECT_TRUE(receipt.canProcess());
    EXPECT_EQ(receipt.number(), 1);
    EXPECT_EQ(receipt.day(), 1);
    EXPECT_TRUE(receipt.request().device().sameDevice(device()));
    EXPECT_NE(receipt.summary().find("1"), std::string::npos);
    EXPECT_THROW(desk.accept(request, checklist), CapacityExceededException);
    desk.advanceDay();
    EXPECT_EQ(desk.day(), 2);
    EXPECT_EQ(desk.accept(request, checklist).number(), 2);
    request.accept();
    EXPECT_THROW(request.accept(), InvalidStateException);
    checklist.verify(device());
    EXPECT_TRUE(checklist.isVerified());
    EXPECT_THROW(checklist.addAccessory("чехол"), InvalidStateException);
    IntakeChecklist refused("без повреждений", false);
    EXPECT_THROW(refused.verify(device()), InvalidStateException);
}
TEST(Intake, UnavailableCustomerAndAppointments) {
    auto invalid = std::make_shared<Customer>("Иван", ContactInfo("", "", false), address(), false);
    IntakeRequest request(invalid, device(), "дефект", false);
    EXPECT_EQ(request.priority(), IntakeRequest::normalPriority);
    EXPECT_THROW(request.accept(), ContactUnavailableException);
    Appointment unavailable(invalid, 1, 0, 10);
    EXPECT_THROW(unavailable.confirm(), ContactUnavailableException);
    Appointment first(customer(), 1, 60, 30);
    Appointment second(customer(), 1, 89, 10);
    EXPECT_FALSE(first.overlaps(second));
    first.confirm();
    second.confirm();
    EXPECT_TRUE(first.overlaps(second));
    first.cancel();
    EXPECT_FALSE(first.isConfirmed());
    EXPECT_THROW(first.cancel(), InvalidStateException);
    EXPECT_THROW(Appointment(customer(), 1, 1430, 20), InvalidDataException);
    ReceptionDesk desk(5);
    desk.schedule(first);
    EXPECT_THROW(desk.schedule(second), ScheduleConflictException);
    desk.schedule(Appointment(customer(), 1, 90, 30));
    EXPECT_EQ(desk.scheduledToday(), 2);
    desk.advanceDay();
    EXPECT_EQ(desk.scheduledToday(), 0);
    EXPECT_THROW(desk.schedule(first), ScheduleConflictException);
}
TEST(Diagnosis, MeasurementsAndSymptoms) {
    Symptom symptom("дым", 1, true, true);
    EXPECT_EQ(symptom.priority(), 3);
    EXPECT_TRUE(symptom.requiresLongObservation());
    EXPECT_TRUE(symptom.requiresIsolation());
    EXPECT_EQ(symptom.description(), "дым");
    EXPECT_FALSE(Symptom("звук", 1, false, false).requiresLongObservation());
    DiagnosticCheck check("напряжение", 10, 2);
    EXPECT_THROW(check.deviation(), DiagnosisIncompleteException);
    EXPECT_FALSE(check.isPerformed());
    check.perform(12);
    EXPECT_EQ(check.deviation(), 2);
    EXPECT_TRUE(check.passed());
    check.perform(7);
    EXPECT_EQ(check.deviation(), 3);
    EXPECT_FALSE(check.passed());
    EXPECT_EQ(check.name(), "напряжение");
    EXPECT_THROW(check.perform(-1), InvalidDataException);
    EXPECT_EQ(fault(true, true, true).priority(), 3);
    EXPECT_EQ(fault().description(), "Не включается");
    EXPECT_FALSE(fault(true, false).requiresReplacement());
}
TEST(Diagnosis, CompletenessAndUniqueEvidence) {
    DiagnosticReport report(device());
    EXPECT_FALSE(report.repairable());
    EXPECT_THROW(report.finalize(), DiagnosisIncompleteException);
    Symptom symptom("звук", 2, false, false);
    report.addSymptom(symptom);
    EXPECT_THROW(report.addSymptom(symptom), InvalidDataException);
    DiagnosticCheck check("мерка", 100, 2);
    EXPECT_THROW(report.addCheck(check), DiagnosisIncompleteException);
    check.perform(9);
    report.addCheck(check);
    EXPECT_THROW(report.addCheck(check), InvalidDataException);
    report.recordFault(fault());
    EXPECT_THROW(report.recordFault(fault()), InvalidDataException);
    report.finalize();
    EXPECT_THROW(report.finalize(), InvalidStateException);
    EXPECT_TRUE(report.isFinalized());
    EXPECT_TRUE(report.repairable());
    EXPECT_TRUE(report.requiresPart());
    EXPECT_FALSE(report.requiresSafetyTest());
    EXPECT_EQ(report.priority(), 2);
    EXPECT_EQ(report.failedChecks(), 1);
    EXPECT_EQ(report.faults().front().code(), "F1");
    EXPECT_TRUE(diagnosis(device("phone", 8)).requiresSafetyTest());
    EXPECT_TRUE(diagnosis(device(), false, true, true).requiresSafetyTest());
    EXPECT_FALSE(diagnosis(device(), false, false).repairable());
}
TEST(Staff, EmployeeAndTraining) {
    auto worker = employee();
    EXPECT_EQ(worker.laborCost(61), 31);
    EXPECT_TRUE(worker.canContact());
    EXPECT_EQ(worker.position(), "Мастер");
    worker.deactivate();
    EXPECT_FALSE(worker.isActive());
    EXPECT_FALSE(worker.canContact());
    EXPECT_THROW(worker.deactivate(), InvalidStateException);
    Skill skill("phone", 1, true);
    EXPECT_FALSE(skill.qualifies(device(), 2));
    EXPECT_THROW(skill.promote(), InvalidStateException);
    skill.train(20);
    skill.promote();
    EXPECT_EQ(skill.level(), 2);
    EXPECT_TRUE(skill.qualifies(device(), 2));
    EXPECT_FALSE(skill.qualifies(device("laptop"), 1));
    EXPECT_FALSE(Skill("phone", 3, false).qualifies(device(), 1));
    EXPECT_EQ(skill.category(), "phone");
}
TEST(Staff, ReservationsAndAssignmentLifecycle) {
    auto technician = master();
    EXPECT_THROW(technician->addSkill(Skill("phone", 1, true)), InvalidDataException);
    EXPECT_TRUE(technician->qualifies(device(), 3));
    EXPECT_FALSE(technician->qualifies(device("laptop"), 1));
    EXPECT_EQ(technician->availableMinutes(), 120);
    EXPECT_THROW(technician->reserve(121), TechnicianUnavailableException);
    EXPECT_FALSE(technician->release(1));
    technician->changeDuty(false);
    EXPECT_EQ(technician->availableMinutes(), 0);
    technician->changeDuty(true);
    WorkAssignment assignment(technician, device(), 60, 3);
    EXPECT_THROW(assignment.record(1), CapacityExceededException);
    assignment.start();
    EXPECT_THROW(assignment.start(), InvalidStateException);
    EXPECT_EQ(technician->availableMinutes(), 60);
    EXPECT_THROW(technician->changeDuty(false), InvalidStateException);
    EXPECT_THROW(assignment.complete(), InvalidStateException);
    assignment.record(10);
    EXPECT_EQ(assignment.remaining(), 50);
    EXPECT_EQ(assignment.spentMinutes(), 10);
    EXPECT_EQ(assignment.actualCost(), 5);
    EXPECT_EQ(assignment.technician().employee().id(), "E1");
    EXPECT_TRUE(assignment.device().sameDevice(device()));
    EXPECT_THROW(assignment.complete(), InvalidStateException);
    assignment.record(50);
    assignment.complete();
    EXPECT_FALSE(assignment.isActive());
    EXPECT_EQ(technician->availableMinutes(), 120);
    EXPECT_THROW(assignment.cancel(), InvalidStateException);
    { WorkAssignment pending(technician, device(), 60, 1); pending.start(); }
    EXPECT_EQ(technician->availableMinutes(), 120);
    WorkAssignment cancelled(technician, device(), 60, 1);
    cancelled.start();
    cancelled.cancel();
    EXPECT_EQ(technician->availableMinutes(), 120);
    WorkAssignment wrong(technician, device("laptop"), 60, 1);
    EXPECT_THROW(wrong.start(), TechnicianUnavailableException);
}
TEST(Staff, TeamSelectsAvailableMaster) {
    RepairTeam team("бригада");
    EXPECT_THROW(team.select(device(), 10, 1), TechnicianUnavailableException);
    EXPECT_THROW(team.addTechnician(nullptr), InvalidDataException);
    auto first = master(60);
    auto second = master(120, "E2");
    team.addTechnician(first);
    team.addTechnician(second);
    EXPECT_THROW(team.addTechnician(first), InvalidDataException);
    EXPECT_EQ(team.technicians().size(), 2u);
    EXPECT_EQ(team.availableCount(device(), 3), 2);
    EXPECT_EQ(team.select(device(), 30, 1), second);
    auto assignment = team.createAssignment(device(), 90, 3);
    assignment->start();
    EXPECT_EQ(team.select(device(), 30, 1), first);
}
