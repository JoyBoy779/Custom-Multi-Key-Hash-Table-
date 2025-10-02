#pragma once
#include <string>

struct BankRecord {
    std::string account_no;
    std::string email;
    std::string phone;
    double balance;  // Example additional data

    BankRecord(std::string acc, std::string em, std::string ph, double bal)
    : account_no(acc), email(em), phone(ph), balance(bal) {}
};
