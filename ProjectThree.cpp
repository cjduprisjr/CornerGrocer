#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <limits>
#include <cctype>

class GroceryTracker {
private:
    std::map<std::string, int> freq_; // item -> count

    // Normalize an item name to "Titlecase" to match provided file format
    static std::string Normalize(const std::string& s) {
        if (s.empty()) return s;
        std::string out = s;
        for (char& ch : out) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        out[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(out[0])));
        return out;
    }

public:
    // Load items and build frequency map
    bool LoadFile(const std::string& inputFile) {
        std::ifstream in(inputFile);
        if (!in) return false;

        std::string item;
        while (std::getline(in, item)) {
            if (!item.empty() && item.back() == '\r') item.pop_back(); // handle CRLF on some systems
            item = Normalize(item);
            if (!item.empty()) {
                ++freq_[item];
            }
        }
        return true;
    }

    // Write backup data file
    bool WriteFrequencyDat(const std::string& outFile = "frequency.dat") const {
        std::ofstream out(outFile);
        if (!out) return false;
        for (const auto& kv : freq_) {
            out << kv.first << ' ' << kv.second << '\n';
        }
        return true;
    }

    // Return count for a single item (0 if not in file)
    int GetCount(const std::string& itemQuery) const {
        std::string key = Normalize(itemQuery);
        auto it = freq_.find(key);
        return (it == freq_.end()) ? 0 : it->second;
    }

    // Print item count for all items
    void PrintAll() const {
        for (const auto& kv : freq_) {
            std::cout << kv.first << ' ' << kv.second << '\n';
        }
    }

    // Print histogram using asterisks
    void PrintHistogram() const {
        for (const auto& kv : freq_) {
            std::cout << kv.first << ' ';
            for (int i = 0; i < kv.second; ++i) std::cout << '*';
            std::cout << '\n';
        }
    }
};

// Read an integer menu choice with validation (1-4)
int ReadMenuChoice() {
    int choice;
    while (true) {
        std::cout << "\nMenu\n"
                  << "1. Look up a single item’s frequency\n"
                  << "2. Print all item frequencies\n"
                  << "3. Print histogram\n"
                  << "4. Exit\n"
                  << "Enter choice (1-4): ";
        if (std::cin >> choice && choice >= 1 && choice <= 4) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return choice;
        }
        std::cout << "Invalid input. Enter a number 1-4.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// Read a line for item query
std::string ReadItemQuery() {
    std::string q;
    while (true) {
        std::cout << "Enter item name: ";
        if (std::getline(std::cin, q) && !q.empty()) return q;
        std::cout << "Input cannot be empty.\n";
    }
}

int main() {
    const std::string kInputFile = "CS210_Project_Three_Input_File.txt";

    GroceryTracker tracker;
    if (!tracker.LoadFile(kInputFile)) {
        std::cout << "Error: could not open " << kInputFile << ". Ensure the file is next to the executable.\n";
        return 1;
    }

    // Create backup data file at program start
    if (!tracker.WriteFrequencyDat("frequency.dat")) {
        std::cout << "Warning: could not write frequency.dat\n";
    }

    while (true) {
        int choice = ReadMenuChoice();
        if (choice == 1) {
            std::string query = ReadItemQuery();
            int count = tracker.GetCount(query);
            std::cout << query << " " << count << '\n';
        } else if (choice == 2) {
            tracker.PrintAll();
        } else if (choice == 3) {
            tracker.PrintHistogram();
        } else if (choice == 4) {
            std::cout << "Exiting.\n";
            break;
        }
    }
    return 0;
}
