#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <random>
#include <ctime>

// Structure with 4 fields
struct Record {
    int id;           // integer identifier
    double value;     // floating point value
    int age;          // age field (integer)
    bool active;      // boolean field
};

// Function to generate a random record
Record generateRandomRecord(int id) {
    Record rec;
    rec.id = id;

    // Generate random double value (0.0 - 1000.0)
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_real_distribution<> disDouble(0.0, 1000.0);
    rec.value = disDouble(gen);

    // Generate random age (0 - 120 years)
    static std::uniform_int_distribution<> disAge(0, 120);
    rec.age = disAge(gen);

    // Generate random bool value
    static std::uniform_int_distribution<> disBool(0, 1);
    rec.active = (disBool(gen) == 1);

    return rec;
}

// Function to print a record in a nice format
void printRecord(const Record& rec) {
    std::cout << std::left
        << "| " << std::setw(6) << rec.id
        << "| " << std::setw(12) << std::fixed << std::setprecision(2) << rec.value
        << "| " << std::setw(6) << rec.age
        << "| " << std::setw(8) << (rec.active ? "Yes" : "No")
        << "|" << std::endl;
}

// Function to print separator line
void printSeparator() {
    std::cout << "|--------|--------------|--------|----------|" << std::endl;
}

// Function to print table header
void printHeader() {
    std::cout << "|--------|--------------|--------|----------|" << std::endl;
    std::cout << std::left
        << "| " << std::setw(6) << "ID"
        << "| " << std::setw(12) << "Value"
        << "| " << std::setw(6) << "Age"
        << "| " << std::setw(8) << "Active"
        << "|" << std::endl;
    printSeparator();
}

int main() {
    const std::string filename = "journal.bin";
    const int recordCount = 10;

    // ========== PART 1: WRITE TO BINARY FILE ==========
    std::cout << "Writing data to binary file..." << std::endl;

    // Open file for writing in binary mode
    std::ofstream outFile(filename, std::ios::binary);
    if (!outFile) {
        std::cerr << "Error opening file for writing!" << std::endl;
        return 1;
    }

    // Generate and write 10 records
    std::vector<Record> records;
    for (int i = 0; i < recordCount; ++i) {
        Record rec = generateRandomRecord(i + 1);  // IDs from 1 to 10
        records.push_back(rec);

        // Write the entire structure in binary format
        outFile.write(reinterpret_cast<const char*>(&rec), sizeof(Record));
        if (!outFile) {
            std::cerr << "Error writing to file!" << std::endl;
            return 1;
        }

        std::cout << "  Written record #" << (i + 1)
            << " (ID: " << rec.id << ", Age: " << rec.age << ")" << std::endl;
    }

    outFile.close();
    std::cout << "Writing completed!" << std::endl << std::endl;

    // ========== PART 2: READ FROM FILE ==========
    std::cout << "Reading data from binary file..." << std::endl;

    // Open file for reading in binary mode
    std::ifstream inFile(filename, std::ios::binary);
    if (!inFile) {
        std::cerr << "Error opening file for reading!" << std::endl;
        return 1;
    }

    // Read all records from the file
    std::vector<Record> readRecords;
    Record temp;
    while (inFile.read(reinterpret_cast<char*>(&temp), sizeof(Record))) {
        readRecords.push_back(temp);
    }

    inFile.close();

    // ========== PART 3: DISPLAY RESULTS ==========
    std::cout << "Successfully read records: " << readRecords.size() << std::endl << std::endl;

    // Display records in a nice format
    std::cout << "Journal contents:" << std::endl;
    printHeader();

    for (size_t i = 0; i < readRecords.size(); ++i) {
        printRecord(readRecords[i]);
        if (i < readRecords.size() - 1) {
            printSeparator();
        }
    }

    std::cout << "|--------|--------------|--------|----------|" << std::endl << std::endl;

    // ========== PART 4: FILE SIZE ==========
    // Determine file size
    inFile.open(filename, std::ios::binary | std::ios::ate);
    if (inFile) {
        std::streamsize fileSize = inFile.tellg();
        inFile.close();

        std::cout << "File size: " << fileSize << " bytes" << std::endl;
        std::cout << "Record size: " << sizeof(Record) << " bytes" << std::endl;
        std::cout << "Theoretical size (" << recordCount << " records): "
            << (sizeof(Record) * recordCount) << " bytes" << std::endl;
    }
    else {
        std::cerr << "Could not determine file size!" << std::endl;
    }

    return 0;
}