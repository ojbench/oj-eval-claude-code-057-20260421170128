#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>

using namespace std;

struct Student {
    string id;
    string name;
    int grade;
    int order;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    vector<Student> students;
    unordered_map<string, int> idToIndex;
    unordered_map<string, int> nameToIndex;
    int currentOrder = 0;

    int command;
    while (cin >> command && command != 7) {
        if (command == 1) {
            string id, name;
            int grade;
            cin >> id >> name >> grade;
            if (idToIndex.count(id)) {
                cout << "FAILED\n";
            } else {
                int index = (int)students.size();
                students.push_back({id, name, grade, currentOrder++});
                idToIndex[id] = index;
                nameToIndex[name] = index;
                cout << "SUCCESS\n";
            }
        } else if (command == 2) {
            for (const auto& s : students) {
                cout << s.id << " " << s.name << " " << s.grade << "\n";
            }
        } else if (command == 3) {
            string id;
            cin >> id;
            auto it = idToIndex.find(id);
            if (it != idToIndex.end()) {
                const auto& s = students[it->second];
                cout << s.id << " " << s.name << " " << s.grade << "\n";
            }
        } else if (command == 4) {
            string name;
            cin >> name;
            auto it = nameToIndex.find(name);
            if (it != nameToIndex.end()) {
                const auto& s = students[it->second];
                cout << s.id << " " << s.name << " " << s.grade << "\n";
            }
        } else if (command == 5) {
            vector<Student> sorted = students;
            sort(sorted.begin(), sorted.end(), [](const Student& a, const Student& b) {
                return a.id < b.id;
            });
            for (const auto& s : sorted) {
                cout << s.id << " " << s.name << " " << s.grade << "\n";
            }
        } else if (command == 6) {
            vector<Student> sorted = students;
            stable_sort(sorted.begin(), sorted.end(), [](const Student& a, const Student& b) {
                return a.grade > b.grade;
            });
            for (const auto& s : sorted) {
                cout << s.id << " " << s.name << " " << s.grade << "\n";
            }
        }
    }

    if (command == 7) {
        cout << "END" << endl;
    }

    return 0;
}
