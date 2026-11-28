 #include <iostream>
#include <string>
#include "MaintenanceStack.h"
using namespace std;

// =====================================================================
// MaintenanceSystem (نسخة تجريبية بسيطة)
// الغرض: نوضح إزاي الـ Stack بيتستخدم جوه السيستم فعلياً.
// في المشروع الحقيقي، الـ Class ده هو الـ System Class بتاع الفريق،
// وكل اللي يخصني منه: العضو completedLog + الدوال اللي بتستخدمه.
// =====================================================================
class MaintenanceSystem {
private:
    MaintenanceStack completedLog;   // سجل الصيانات المنتهية (الـ Stack بتاعي)

public:
    // بتتندهي لما طلب صيانة يخلص.
    // نقطة الربط: لو MaintenanceRequest بتاع زميلك فيه الحقول دي
    // (id, room, type, description...) هنا بس هنغيّر أسماء الحقول.
    bool completeRequest(int id, int room, const string& type, const string& desc,
        const string& tech, const string& date) {
        MaintenanceRecord rec(id, room, type, desc, tech, date);
        return completedLog.push(rec);   // تسجيل العملية فوق الـ Stack
    }

    // عرض آخر عملية صيانة (peek)
    void showLastRepair() const {
        MaintenanceRecord r;
        if (completedLog.peek(r)) {
            cout << "Last repair: ";
            r.print();
        }
    }

    // إلغاء آخر عملية من السجل (pop)
    void undoLastRepair() {
        MaintenanceRecord r;
        if (completedLog.pop(r)) {
            cout << "Removed from log: ";
            r.print();
        }
    }

    void showLog() const { completedLog.display(); }
    int  completedCount() const { return completedLog.size(); }
};

// ------------------- أدوات الاختبار -------------------
int passed = 0, failed = 0;
void check(const string& name, bool condition) {
    if (condition) { passed++; cout << "  [PASS] " << name << endl; }
    else { failed++; cout << "  [FAIL] " << name << endl; }
}

void runTests() {
    MaintenanceRecord r;

    cout << "\n=== Test 1: Empty stack ===\n";
    MaintenanceStack s1;
    check("isEmpty true", s1.isEmpty());
    check("size is 0", s1.size() == 0);
    check("pop on empty returns false", !s1.pop(r));
    check("peek on empty returns false", !s1.peek(r));

    cout << "\n=== Test 2: Push 3 records + peek ===\n";
    MaintenanceStack s2;
    s2.push(MaintenanceRecord(1, 101, "AC", "AC not cooling", "Ahmed", "2026-11-01"));
    s2.push(MaintenanceRecord(2, 205, "Lighting", "Lamp broken", "Omar", "2026-11-02"));
    s2.push(MaintenanceRecord(3, 302, "Plumbing", "Water leak", "Ali", "2026-11-03"));
    check("size is 3", s2.size() == 3);
    check("peek returns room 302", s2.peek(r) && r.roomNumber == 302);
    check("peek does not remove", s2.size() == 3);

    cout << "\n=== Test 3: LIFO order ===\n";
    check("1st pop = room 302", s2.pop(r) && r.roomNumber == 302);
    check("2nd pop = room 205", s2.pop(r) && r.roomNumber == 205);
    check("3rd pop = room 101", s2.pop(r) && r.roomNumber == 101);
    check("stack empty after 3 pops", s2.isEmpty());
    check("4th pop fails", !s2.pop(r));

    cout << "\n=== Test 4: Single element ===\n";
    MaintenanceStack s3;
    s3.push(MaintenanceRecord(10, 111, "Door", "Lock stuck", "Sami", "2026-11-10"));
    check("size 1", s3.size() == 1);
    check("pop gives request 10", s3.pop(r) && r.requestId == 10);
    check("empty again", s3.isEmpty());

    cout << "\n=== Test 5: Push after pop ===\n";
    s3.push(MaintenanceRecord(11, 112, "AC", "Noisy AC", "Sami", "2026-11-11"));
    check("peek = request 11", s3.peek(r) && r.requestId == 11);
    check("size 1", s3.size() == 1);

    cout << "\n=== Test 6: Full capacity (100) ===\n";
    MaintenanceStack s4;
    bool allOk = true;
    for (int i = 1; i <= 100; i++)
        if (!s4.push(MaintenanceRecord(i, 100 + i, "Misc", "x", "T", "2026-11-20"))) allOk = false;
    check("100 pushes succeeded", allOk);
    check("isFull true", s4.isFull());
    check("size is 100", s4.size() == 100);
    check("101st push rejected", !s4.push(MaintenanceRecord(101, 1, "Misc", "x", "T", "d")));
    check("size still 100", s4.size() == 100);
    check("top is request 100", s4.peek(r) && r.requestId == 100);
    s4.pop(r);
    check("push works again after pop", s4.push(MaintenanceRecord(999, 1, "Misc", "x", "T", "d")));

    cout << "\n=== Test 7: Many push/pop ===\n";
    MaintenanceStack s5;
    for (int i = 1; i <= 5; i++) s5.push(MaintenanceRecord(i, i, "Misc", "x", "T", "d"));
    s5.pop(r); s5.pop(r);
    s5.push(MaintenanceRecord(50, 50, "Misc", "x", "T", "d"));
    check("size is 4", s5.size() == 4);
    check("pop = 50", s5.pop(r) && r.requestId == 50);
    check("pop = 3", s5.pop(r) && r.requestId == 3);

    cout << "\nResult: " << passed << " passed, " << failed << " failed.\n";
}

int main() {
    cout << "########## Student Housing Maintenance - Stack Demo ##########\n";

    MaintenanceSystem sys;
    cout << "\n-- Scenario: empty log --\n";
    sys.showLastRepair();
    sys.undoLastRepair();

    cout << "\n-- Scenario: completing 3 requests --\n";
    sys.completeRequest(1, 101, "AC", "AC not cooling", "Ahmed", "2026-11-25");
    sys.completeRequest(2, 205, "Lighting", "Lamp broken", "Omar", "2026-11-26");
    sys.completeRequest(3, 302, "Plumbing", "Water leak", "Ali", "2026-11-27");
    sys.showLog();
    sys.showLastRepair();

    cout << "\n-- Scenario: undo last repair --\n";
    sys.undoLastRepair();
    sys.showLog();
    cout << "Completed count = " << sys.completedCount() << endl;

    cout << "\n########## Automated Tests ##########";
    runTests();
    return 0;
}
 #include <iostream>
#include <string>
#include "MaintenanceStack.h"
using namespace std;

// =====================================================================
// MaintenanceSystem (نسخة تجريبية بسيطة)
// الغرض: نوضح إزاي الـ Stack بيتستخدم جوه السيستم فعلياً.
// في المشروع الحقيقي، الـ Class ده هو الـ System Class بتاع الفريق،
// وكل اللي يخصني منه: العضو completedLog + الدوال اللي بتستخدمه.
// =====================================================================
class MaintenanceSystem {
private:
    MaintenanceStack completedLog;   // سجل الصيانات المنتهية (الـ Stack بتاعي)

public:
    // بتتندهي لما طلب صيانة يخلص.
    // نقطة الربط: لو MaintenanceRequest بتاع زميلك فيه الحقول دي
    // (id, room, type, description...) هنا بس هنغيّر أسماء الحقول.
    bool completeRequest(int id, int room, const string& type, const string& desc,
        const string& tech, const string& date) {
        MaintenanceRecord rec(id, room, type, desc, tech, date);
        return completedLog.push(rec);   // تسجيل العملية فوق الـ Stack
    }

    // عرض آخر عملية صيانة (peek)
    void showLastRepair() const {
        MaintenanceRecord r;
        if (completedLog.peek(r)) {
            cout << "Last repair: ";
            r.print();
        }
    }

    // إلغاء آخر عملية من السجل (pop)
    void undoLastRepair() {
        MaintenanceRecord r;
        if (completedLog.pop(r)) {
            cout << "Removed from log: ";
            r.print();
        }
    }

    void showLog() const { completedLog.display(); }
    int  completedCount() const { return completedLog.size(); }
};

// ------------------- أدوات الاختبار -------------------
int passed = 0, failed = 0;
void check(const string& name, bool condition) {
    if (condition) { passed++; cout << "  [PASS] " << name << endl; }
    else { failed++; cout << "  [FAIL] " << name << endl; }
}

void runTests() {
    MaintenanceRecord r;

    cout << "\n=== Test 1: Empty stack ===\n";
    MaintenanceStack s1;
    check("isEmpty true", s1.isEmpty());
    check("size is 0", s1.size() == 0);
    check("pop on empty returns false", !s1.pop(r));
    check("peek on empty returns false", !s1.peek(r));

    cout << "\n=== Test 2: Push 3 records + peek ===\n";
    MaintenanceStack s2;
    s2.push(MaintenanceRecord(1, 101, "AC", "AC not cooling", "Ahmed", "2026-11-01"));
    s2.push(MaintenanceRecord(2, 205, "Lighting", "Lamp broken", "Omar", "2026-11-02"));
    s2.push(MaintenanceRecord(3, 302, "Plumbing", "Water leak", "Ali", "2026-11-03"));
    check("size is 3", s2.size() == 3);
    check("peek returns room 302", s2.peek(r) && r.roomNumber == 302);
    check("peek does not remove", s2.size() == 3);

    cout << "\n=== Test 3: LIFO order ===\n";
    check("1st pop = room 302", s2.pop(r) && r.roomNumber == 302);
    check("2nd pop = room 205", s2.pop(r) && r.roomNumber == 205);
    check("3rd pop = room 101", s2.pop(r) && r.roomNumber == 101);
    check("stack empty after 3 pops", s2.isEmpty());
    check("4th pop fails", !s2.pop(r));

    cout << "\n=== Test 4: Single element ===\n";
    MaintenanceStack s3;
    s3.push(MaintenanceRecord(10, 111, "Door", "Lock stuck", "Sami", "2026-11-10"));
    check("size 1", s3.size() == 1);
    check("pop gives request 10", s3.pop(r) && r.requestId == 10);
    check("empty again", s3.isEmpty());

    cout << "\n=== Test 5: Push after pop ===\n";
    s3.push(MaintenanceRecord(11, 112, "AC", "Noisy AC", "Sami", "2026-11-11"));
    check("peek = request 11", s3.peek(r) && r.requestId == 11);
    check("size 1", s3.size() == 1);

    cout << "\n=== Test 6: Full capacity (100) ===\n";
    MaintenanceStack s4;
    bool allOk = true;
    for (int i = 1; i <= 100; i++)
        if (!s4.push(MaintenanceRecord(i, 100 + i, "Misc", "x", "T", "2026-11-20"))) allOk = false;
    check("100 pushes succeeded", allOk);
    check("isFull true", s4.isFull());
    check("size is 100", s4.size() == 100);
    check("101st push rejected", !s4.push(MaintenanceRecord(101, 1, "Misc", "x", "T", "d")));
    check("size still 100", s4.size() == 100);
    check("top is request 100", s4.peek(r) && r.requestId == 100);
    s4.pop(r);
    check("push works again after pop", s4.push(MaintenanceRecord(999, 1, "Misc", "x", "T", "d")));

    cout << "\n=== Test 7: Many push/pop ===\n";
    MaintenanceStack s5;
    for (int i = 1; i <= 5; i++) s5.push(MaintenanceRecord(i, i, "Misc", "x", "T", "d"));
    s5.pop(r); s5.pop(r);
    s5.push(MaintenanceRecord(50, 50, "Misc", "x", "T", "d"));
    check("size is 4", s5.size() == 4);
    check("pop = 50", s5.pop(r) && r.requestId == 50);
    check("pop = 3", s5.pop(r) && r.requestId == 3);

    cout << "\nResult: " << passed << " passed, " << failed << " failed.\n";
}

int main() {
    cout << "########## Student Housing Maintenance - Stack Demo ##########\n";

    MaintenanceSystem sys;
    cout << "\n-- Scenario: empty log --\n";
    sys.showLastRepair();
    sys.undoLastRepair();

    cout << "\n-- Scenario: completing 3 requests --\n";
    sys.completeRequest(1, 101, "AC", "AC not cooling", "Ahmed", "2026-11-25");
    sys.completeRequest(2, 205, "Lighting", "Lamp broken", "Omar", "2026-11-26");
    sys.completeRequest(3, 302, "Plumbing", "Water leak", "Ali", "2026-11-27");
    sys.showLog();
    sys.showLastRepair();

    cout << "\n-- Scenario: undo last repair --\n";
    sys.undoLastRepair();
    sys.showLog();
    cout << "Completed count = " << sys.completedCount() << endl;

    cout << "\n########## Automated Tests ##########";
    runTests();
    return 0;
}
 
