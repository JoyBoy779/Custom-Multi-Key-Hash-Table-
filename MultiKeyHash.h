#pragma once
#include "AccountHash.h"
#include "EmailHash.h"
#include "PhoneHash.h"
#include <memory> // NEW: Include for std::shared_ptr

class MultiKeyHash {
    AccountHash accountHash;
    EmailHash emailHash;
    PhoneHash phoneHash;

public:
    // CHANGE: Accept a shared_ptr to participate in ownership
    void insert(std::shared_ptr<BankRecord> record) {
        accountHash.insert(record);
        emailHash.insert(record);
        phoneHash.insert(record);
    }

    // Keep search methods returning a raw pointer for simplicity
    BankRecord* searchByAccount(const std::string& acc) {
        return accountHash.search(acc);
    }
    BankRecord* searchByEmail(const std::string& email) {
        return emailHash.search(email);
    }
    BankRecord* searchByPhone(const std::string& phone) {
        return phoneHash.search(phone);
    }
    void remove(BankRecord* record) {
        // Must remove by all three keys to keep tables synchronized
        accountHash.remove(record->account_no);
        emailHash.remove(record->email);
        phoneHash.remove(record->phone);
        
        // Note: The BankRecord object itself will be deleted when the last 
        // std::shared_ptr (likely held by the caller, if any) goes out of scope.
    }
};