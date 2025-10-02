#include <iostream>
#include <memory>
#include <vector>
#include <chrono> // For timing
#include <sstream>
#include <iomanip> // For setprecision
#include "BankRecord.h"
#include "MultiKeyHash.h"

// Function to generate a unique key string
std::string generate_key(int i, const std::string& prefix) {
    std::stringstream ss;
    // Pad the index 'i' with leading zeros to ensure uniform key length (e.g., ACC00001, ACC10000)
    ss << prefix << std::setw(5) << std::setfill('0') << i; 
    return ss.str();
}

// Function to run the bulk test and measure performance
void run_stress_test(MultiKeyHash& db, int num_records) {
    std::cout << "\n--- Stress Test: Inserting " << num_records << " Unique Records ---\n";

    // Vector to hold a small subset of records for query testing
    std::vector<std::shared_ptr<BankRecord>> test_records;

    // 1. Insertion Test
    auto start_insert = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < num_records; ++i) {
        // Generate unique keys based on the loop index 'i'
        auto acc = generate_key(i, "ACC");
        auto em = generate_key(i, "user") + "@bank.com";
        auto ph = "555" + generate_key(i, ""); // Phone numbers are 10-digits long
        double bal = 100.0 + (i % 5000) * 10.0; // Simulated balance data
        
        // Use std::shared_ptr for ownership
        auto record = std::make_shared<BankRecord>(acc, em, ph, bal);
        db.insert(record);

        // Store every 100th record to guarantee we have records to query later
        if (i % 100 == 0) test_records.push_back(record); 
    }
    auto end_insert = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> insert_duration = end_insert - start_insert;
    std::cout << "Total Insertion Time: " << insert_duration.count() << " ms\n";
    std::cout << "Average Insertion Time: " << (insert_duration.count() / num_records) 
              << " ms/record (Demonstrates **O(1) Insertion**)\n";

    // 2. Query Test (Testing the saved subset of records)
    std::cout << "\n--- Stress Test: Querying " << test_records.size() << " Records via Email Key ---\n";
    
    int successful_queries = 0;
    auto start_query = std::chrono::high_resolution_clock::now();
    
    for (const auto& record : test_records) {
        // Query using a secondary key (Email) to test all hash tables
        auto found = db.searchByEmail(record->email);
        if (found) successful_queries++;
    }
    
    auto end_query = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> query_duration = end_query - start_query;
    
    std::cout << "Successful Queries: " << successful_queries << " out of " << test_records.size() << "\n";
    std::cout << "Total Query Time: " << query_duration.count() << " ms\n";
    std::cout << "Average Query Time: " << (query_duration.count() / test_records.size()) 
              << " ms/query (Demonstrates **O(1) Lookup**)\n";
}

int main() {
    MultiKeyHash db;

    // The constant below controls the size of the synthetic data set.
    const int NUM_RECORDS_TO_TEST = 5000; 

    // 1. Run the stress test
    run_stress_test(db, NUM_RECORDS_TO_TEST);

    std::cout << "\n--- Individual Key Lookup Test ---\n";

    // 2. Test specific keys from the generated set (e.g., the 1st record)
    auto specific_acc = generate_key(0, "ACC");
    auto specific_phone = "555" + generate_key(NUM_RECORDS_TO_TEST - 1, ""); // The last record generated

    // NEW: Timing for Account Lookup
    auto start_acc_lookup = std::chrono::high_resolution_clock::now();
    auto rec_acc = db.searchByAccount(specific_acc);
    auto end_acc_lookup = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::nano> acc_duration = end_acc_lookup - start_acc_lookup;

    if (rec_acc) {
        std::cout << "Lookup by Account (" << specific_acc << "): SUCCESS. Time: " 
                  << acc_duration.count() / 1000.0 << " $\\mu$s\n";
    }
    
    // NEW: Timing for Phone Lookup
    auto start_phone_lookup = std::chrono::high_resolution_clock::now();
    auto rec_phone = db.searchByPhone(specific_phone);
    auto end_phone_lookup = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::nano> phone_duration = end_phone_lookup - start_phone_lookup;

    if (rec_phone) {
        std::cout << "Lookup by Phone (" << specific_phone << "): SUCCESS. Time: " 
                  << phone_duration.count() / 1000.0 << " $\\mu$s\n";
    }

    // 3. Negative test case
    auto rec_fail = db.searchByAccount("NONEXISTENT");
    if (!rec_fail) std::cout << "Lookup by Account (NONEXISTENT): SUCCESS (Not Found)\n";

    
    // 4. CRUD Operations Test (Update and Delete)
    std::cout << "\n--- CRUD Operation Test (Update & Delete) ---\n";
    
    // We'll use the last record generated (index 4999) for this test
    const int TEST_INDEX = NUM_RECORDS_TO_TEST - 1; 
    auto acc_key_to_test = generate_key(TEST_INDEX, "ACC");
    auto email_key_to_test = generate_key(TEST_INDEX, "user") + "@bank.com";

    // A. TEST UPDATE (The lookup part of the update is already O(1))
    auto rec_to_update = db.searchByAccount(acc_key_to_test); // First declaration of rec_to_update
    if (rec_to_update) {
        double old_balance = rec_to_update->balance;
        rec_to_update->balance = 9999.99; // Update the data directly via the raw pointer
        
        // Verify the update via another key (Email)
        auto verification_rec = db.searchByEmail(email_key_to_test);
        if (verification_rec && verification_rec->balance == 9999.99) {
            std::cout << "Update Operation (Balance): SUCCESS (Old: $" 
                      << std::fixed << std::setprecision(2) << old_balance 
                      << " -> New: $" << verification_rec->balance << ")\n";
        }
    } else {
        std::cout << "Update Test Failed: Record not found.\n";
    }

    // B. TEST DELETE
    if (rec_to_update) {
        auto start_delete = std::chrono::high_resolution_clock::now();
        db.remove(rec_to_update); // Delete the record using its pointer
        auto end_delete = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::nano> delete_duration = end_delete - start_delete;

        std::cout << "Delete Operation: Record with Account " << acc_key_to_test 
                  << " removed. Time: " << delete_duration.count() / 1000.0 << " $\\mu$s\n";
    }

    // C. VERIFY DELETION (Lookup should now fail)
    auto rec_after_delete = db.searchByAccount(acc_key_to_test);
    auto email_after_delete = db.searchByEmail(email_key_to_test);
    
    if (!rec_after_delete && !email_after_delete) {
        std::cout << "Verification after Delete: SUCCESS (Lookup failed via both Account and Email keys).\n";
    } else {
        std::cout << "Verification after Delete: FAILURE (Record still found!).\n";
    }

    std::cout << "\n--- Edge Case Test: Cross-Key Update & Conflict ---\n";

    // 1. Create two users. User A will be updated, User B will remain unchanged.
    auto userA = std::make_shared<BankRecord>("ACC1000A", "user.a@bank.com", "9991112222", 100.00);
    auto userB = std::make_shared<BankRecord>("ACC1000B", "user.b@bank.com", "9993334444", 500.00);
    db.insert(userA);
    db.insert(userB);

    // Record the original keys for verification
    std::string old_email_A = userA->email;
    std::string new_email_A = "user.a.new@bank.com";

    // 2. Perform a complex update on User A's email (Requires manual DELETE + INSERT)
    // First, lookup User A by Account (to get the record pointer)
    
    // FIX APPLIED HERE: Reuse the existing variable 'rec_to_update'
    rec_to_update = db.searchByAccount(userA->account_no); 
    
    if (rec_to_update) {
        // A. DELETE the old entry in the EmailHash table (O(1) operation)
        db.searchByEmail(old_email_A); // (Optional: Just to force a lookup time measurement)
        db.remove(rec_to_update); // Removes by all 3 keys, including the old email

        // B. UPDATE the record's underlying data
        userA->email = new_email_A;

        // C. RE-INSERT the record (O(1) operation)
        db.insert(userA); 
        std::cout << "Update Conflict Test: User A Email changed from " << old_email_A << " to " << new_email_A << "\n";
    }

    // 3. VERIFY:
    // a) Old key fails
    if (!db.searchByEmail(old_email_A)) {
        std::cout << "  - Verification 1 (Old Key): SUCCESS (Old email failed lookup).\n";
    }
    // b) New key succeeds
    if (db.searchByEmail(new_email_A) == userA.get()) {
        std::cout << "  - Verification 2 (New Key): SUCCESS (New email found User A).\n";
    }
    // c) Unchanged record B is still accessible (Crucial for multi-key integrity)
    if (db.searchByPhone(userB->phone) == userB.get() && db.searchByAccount(userB->account_no) == userB.get()) {
        std::cout << "  - Verification 3 (Integrity): SUCCESS (Unchanged User B still found).\n";
    }
    
    return 0;
}