#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <fstream>
#include <limits>
#include <cctype>

using namespace std;

// Encapsulates a single coursework record
class Assignment {
private:
    string title;
    double pointsEarned;
    double pointsPossible;

public:
    Assignment(string t = "", double earned = 0.0, double possible = 1.0)
        : title(t), pointsEarned(earned), pointsPossible(possible) {}

    string getTitle() const { return title; }
    double getPointsEarned() const { return pointsEarned; }
    double getPointsPossible() const { return pointsPossible; }

    double getPercentage() const {
        if (pointsPossible <= 0.0) return 0.0;
        return (pointsEarned / pointsPossible) * 100.0;
    }

    // Comparator for alphabetical sorting (required for binary search)
    bool operator<(const Assignment& other) const {
        return toLower(title) < toLower(other.title);
    }

    static string toLower(const string& str) {
        string lowerStr = str;
        for (char& c : lowerStr) {
            c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
        }
        return lowerStr;
    }
};

// Manages the collection of assignments, grade math, search, and file storage
class GradeTracker {
private:
    vector<Assignment> records;
    const string filename = "grades_data.txt";

    char calculateLetterGrade(double pct) const {
        if (pct >= 90.0) return 'A';
        if (pct >= 80.0) return 'B';
        if (pct >= 70.0) return 'C';
        if (pct >= 60.0) return 'D';
        return 'F';
    }

public:
    GradeTracker() {
        loadFromFile();
    }

    void addAssignment(const string& title, double earned, double possible) {
        records.emplace_back(title, earned, possible);
        sort(records.begin(), records.end());
        cout << "\n[SUCCESS] Logged \"" << title << "\" ("
             << fixed << setprecision(1) << records.back().getPercentage() << "%)\n";
    }

    void displaySummary() const {
        if (records.empty()) {
            cout << "\n[INFO] No assignments logged yet. Select Option 1 to add one.\n";
            return;
        }

        double totalEarned = 0.0;
        double totalPossible = 0.0;

        cout << "\n--- CURRENT COURSE SUMMARY ---\n";
        cout << left << setw(24) << "Assignment"
             << right << setw(10) << "Earned"
             << setw(11) << "Possible"
             << setw(9) << "Pct" << "\n";
        cout << string(54, '-') << "\n";

        cout << fixed << setprecision(1);
        for (const auto& item : records) {
            totalEarned += item.getPointsEarned();
            totalPossible += item.getPointsPossible();

            string displayTitle = item.getTitle();
            if (displayTitle.length() > 22) {
                displayTitle = displayTitle.substr(0, 19) + "...";
            }

            cout << left << setw(24) << displayTitle
                 << right << setw(10) << item.getPointsEarned()
                 << setw(11) << item.getPointsPossible()
                 << setw(8) << item.getPercentage() << "%\n";
        }

        double overallPct = (totalPossible > 0.0) ? (totalEarned / totalPossible) * 100.0 : 0.0;
        char letter = calculateLetterGrade(overallPct);

        cout << string(54, '-') << "\n";
        cout << left << setw(24) << "TOTAL POINTS:"
             << right << setprecision(1) << totalEarned << " / " << totalPossible << "\n";
        cout << left << setw(24) << "OVERALL PERCENTAGE:"
             << right << setprecision(2) << overallPct << "%\n";
        cout << left << setw(24) << "CURRENT LETTER GRADE:"
             << right << letter << "\n";
    }

    // Binary search on alphabetically sorted assignment titles
    int binarySearchByTitle(const string& targetTitle) const {
        string targetLower = Assignment::toLower(targetTitle);
        int left = 0;
        int right = static_cast<int>(records.size()) - 1;

        while (left <= right) {
            int mid = left + (right - left) / 2;
            string midTitle = Assignment::toLower(records[mid].getTitle());

            if (midTitle == targetLower) {
                return mid;
            } else if (midTitle < targetLower) {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        return -1;
    }

    void searchPrompt() const {
        if (records.empty()) {
            cout << "\n[INFO] No records available to search.\n";
            return;
        }

        cout << "\nEnter exact assignment title to search: ";
        string query;
        getline(cin, query);

        int idx = binarySearchByTitle(query);
        if (idx != -1) {
            const Assignment& found = records[idx];
            cout << fixed << setprecision(1);
            cout << "\n[FOUND] " << found.getTitle()
                 << " | Score: " << found.getPointsEarned() << " / " << found.getPointsPossible()
                 << " (" << found.getPercentage() << "%)\n";
        } else {
            cout << "\n[NOT FOUND] No assignment matching \"" << query << "\".\n";
        }
    }

    void saveToFile() const {
        ofstream outFile(filename);
        if (!outFile) {
            cout << "\n[ERROR] Could not save data to " << filename << ".\n";
            return;
        }
        for (const auto& item : records) {
            outFile << item.getTitle() << "|"
                    << item.getPointsEarned() << "|"
                    << item.getPointsPossible() << "\n";
        }
        cout << "\n[SAVED] All records saved to " << filename << ". Goodbye!\n";
    }

    void loadFromFile() {
        ifstream inFile(filename);
        if (!inFile) return;

        string line;
        while (getline(inFile, line)) {
            size_t firstDelim = line.find('|');
            size_t secondDelim = line.rfind('|');
            if (firstDelim != string::npos && secondDelim != string::npos && firstDelim != secondDelim) {
                string t = line.substr(0, firstDelim);
                double earned = stod(line.substr(firstDelim + 1, secondDelim - firstDelim - 1));
                double possible = stod(line.substr(secondDelim + 1));
                records.emplace_back(t, earned, possible);
            }
        }
        sort(records.begin(), records.end());
    }
};

// Defensive input helpers
int getValidatedMenuChoice(int minOpt, int maxOpt) {
    int choice;
    while (true) {
        cout << "Enter choice [" << minOpt << "-" << maxOpt << "]: ";
        if (cin >> choice && choice >= minOpt && choice <= maxOpt) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return choice;
        }
        cout << "[INVALID INPUT] Please enter a number between " << minOpt << " and " << maxOpt << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double getValidatedDouble(const string& prompt, double minVal) {
    double val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= minVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
        cout << "[INVALID INPUT] Enter a valid number (>= " << minVal << ").\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string getNonEmptyLine(const string& prompt) {
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);
        if (!input.empty() && input.find('|') == string::npos) {
            return input;
        }
        cout << "[INVALID INPUT] Title cannot be empty or contain '|'.\n";
    }
}

void showMenu() {
    cout << "\n========================================\n";
    cout << "   STUDENT GRADE TRACKER (CIS 25)\n";
    cout << "========================================\n";
    cout << "1. Add New Assignment\n";
    cout << "2. View All Assignments & Current Grade\n";
    cout << "3. Search Assignment (Binary Search)\n";
    cout << "4. Save & Exit\n";
    cout << "----------------------------------------\n";
}

int main() {
    GradeTracker tracker;
    bool running = true;

    while (running) {
        showMenu();
        int choice = getValidatedMenuChoice(1, 4);

        switch (choice) {
            case 1: {
                string name = getNonEmptyLine("\nAssignment Name: ");
                double possible = getValidatedDouble("Points Possible: ", 0.1);
                double earned = getValidatedDouble("Points Earned:   ", 0.0);
                tracker.addAssignment(name, earned, possible);
                break;
            }
            case 2:
                tracker.displaySummary();
                break;
            case 3:
                tracker.searchPrompt();
                break;
            case 4:
                tracker.saveToFile();
                running = false;
                break;
        }
    }

    return 0;
}