#include "Date.h"
#include <iostream>

int main() {
    // 1) default constructor + first format
    Date d1;
    std::cout << "1) Default date (format1): ";
    d1.printFormat1();
    std::cout << "\n\n";

    // 2) parameter constructor + second format
    Date d2(4, 18, 2018);
    std::cout << "2) Param date (format2): ";
    d2.printFormat2();
    std::cout << "\n\n";

    // 3) setDate + third format
    std::cout << "3) setDate to 12/25/2014 then format3: ";
    if (!d1.setDate(12, 25, 2014)) std::cout << "(setDate failed) ";
    d1.printFormat3();
    std::cout << "\n\n";

    // 4) invalid 13/45/2018
    std::cout << "4) setDate(13,45,2018) should fail: ";
    std::cout << (d1.setDate(13,45,2018) ? "FAILED (accepted)\n" : "PASSED (rejected)\n");

    // 5) invalid 4/31/2000
    std::cout << "5) setDate(4,31,2000) should fail: ";
    std::cout << (d1.setDate(4,31,2000) ? "FAILED (accepted)\n" : "PASSED (rejected)\n");

    // 6) invalid 2/29/2009 (not leap year)
    std::cout << "6) setDate(2,29,2009) should fail: ";
    std::cout << (d1.setDate(2,29,2009) ? "FAILED (accepted)\n" : "PASSED (rejected)\n");
    std::cout << "\n";

    // 7) 4/10/2014 and 4/18/2014 difference should be 8
    d1.setDate(4,10,2014);
    d2.setDate(4,18,2014);
    std::cout << "7) Days between 4/10/2014 and 4/18/2014: " << (d1 - d2) << " (expected 8)\n";

    // 8) 2/2/2006 and 11/10/2003 difference should be 815
    d1.setDate(2,2,2006);
    d2.setDate(11,10,2003);
    std::cout << "8) Days between 2/2/2006 and 11/10/2003: " << (d1 - d2) << " (expected 815)\n\n";

    // 9) leap day increment/decrement (prefix)
    d1.setDate(2,29,2008);
    std::cout << "9) Start: " << d1.printFormat1, std::cout;
    std::cout << "9) Start: "; d1.printFormat1(); std::cout << "\n";
    ++d1;
    std::cout << "   After ++ (expected 3/1/2008): "; d1.printFormat1(); std::cout << "\n";
    --d1;
    std::cout << "   After -- (expected 2/29/2008): "; d1.printFormat1(); std::cout << "\n\n";

    // 10) leap day increment/decrement (postfix)
    d1.setDate(2,29,2008);
    Date before = d1++;
    std::cout << "10) Post ++ returned: "; before.printFormat1(); std::cout << " (expected 2/29/2008)\n";
    std::cout << "    Now date is:      "; d1.printFormat1(); std::cout << " (expected 3/1/2008)\n";
    before = d1--;
    std::cout << "    Post -- returned: "; before.printFormat1(); std::cout << " (expected 3/1/2008)\n";
    std::cout << "    Now date is:      "; d1.printFormat1(); std::cout << " (expected 2/29/2008)\n\n";

    // 11) year rollover (postfix)
    d1.setDate(12,31,2024);
    d1++;
    std::cout << "11) After post ++ from 12/31/2024 (expected 1/1/2025): ";
    d1.printFormat1(); std::cout << "\n";
    d1--;
    std::cout << "    After post -- (expected 12/31/2024): ";
    d1.printFormat1(); std::cout << "\n\n";

    // 12) year rollover (prefix)
    d1.setDate(12,31,2024);
    ++d1;
    std::cout << "12) After pre ++ from 12/31/2024 (expected 1/1/2025): ";
    d1.printFormat1(); std::cout << "\n";
    --d1;
    std::cout << "    After pre -- (expected 12/31/2024): ";
    d1.printFormat1(); std::cout << "\n\n";

    // 13-14) >> input and << output
    Date userDate;
    std::cin >> userDate;
    if (std::cin) {
        std::cout << "You entered (using <<): " << userDate << "\n";
    } else {
        std::cout << "Input failed.\n";
    }

    return 0;
}
