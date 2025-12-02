#include <iostream>
#include <vector>
#include <string>

/*
    Lab 13 – Debugging and Testing
*/
bool fail_lecture_buggy(const std::vector<int>& attendance_records) {
    int absent_count = 0;
    //fault loop starts at i = 1 (first lecture is ignored)
    for (int i = 1; i < static_cast<int>(attendance_records.size()); ++i) {
        absent_count += (attendance_records[i] == 0);
    }
    return absent_count >= 3;
}

bool fail_lecture_correct(const std::vector<int>& attendance_records) {
    int absent_count = 0;
    //Correct
    for (int i = 0; i < static_cast<int>(attendance_records.size()); ++i) {
        absent_count += (attendance_records[i] == 0);
    }
    return absent_count >= 3;
}

void print_record(const std::vector<int>& rec) {
    std::cout << "[";
    for (size_t i = 0; i < rec.size(); ++i) {
        std::cout << rec[i];
        if (i + 1 < rec.size()) std::cout << ", ";
    }
    std::cout << "]";
}

void run_test(const std::string& name, const std::vector<int>& rec) {
    bool expected = fail_lecture_correct(rec); // what the spec says
    bool actual   = fail_lecture_buggy(rec);   // what the buggy code does

    std::cout << name << "  attendance = ";
    print_record(rec);
    std::cout << "\n  expected (correct/spec): "
              << (expected ? "true (fail)" : "false (pass)");
    std::cout << "\n  actual   (buggy code) : "
              << (actual ? "true (fail)" : "false (pass)");
    std::cout << "\n  ";

    if (expected == actual) {
        std::cout << "=> No FAILURE (outputs match)";
    } else {
        std::cout << "=> FAILURE (outputs differ!)";
    }
    std::cout << "\n\n";
}

int main() {
    //q3
    //first lecture is present, so skipping index 0 does not change the count
    std::vector<int> tc3 = {1, 1, 0, 1, 1, 0, 1, 1, 1, 1};

    //q4
    //first lecture is not there
    std::vector<int> tc4 = {0, 0, 0, 0, 1, 1, 1, 1, 1, 1};

    //q5
    //true absences = 3; buggy code sees only 2
    std::vector<int> tc5 = {0, 0, 0, 1, 1, 1, 1, 1, 1, 1};

    run_test("Q3 test", tc3);
    run_test("Q4 test", tc4);
    run_test("Q5 test", tc5);

    return 0;
}

/*
q1 (fault summary):
- Yes, there is a fault:
for-loop header in fail_lecture_buggy:
      for (int i = 1; i < attendance_records.size(); ++i)
Problem: starting at i = 1 ignores the first lecture.

q2:
- For any valid call to fail_lecture_buggy (with a 10-element vector),
  the faulty loop header is executed.
*/
