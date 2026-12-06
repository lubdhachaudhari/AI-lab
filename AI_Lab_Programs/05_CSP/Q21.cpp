/*
 * Problem 21: Student Project Group Allocation using CSP
 * Description:
 *   Variables: University projects.
 *   Domains: Eligible student groups whose combined skills match project needs.
 *   Constraints:
 *     1) Every project receives all required skills.
 *     2) No student is assigned to more than one project.
 */

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Project {
    string name;
    vector<string> requiredSkills;
};

struct StudentGroup {
    string groupName;
    vector<string> members;
    vector<string> skills;
};

bool hasAllSkills(const vector<string>& groupSkills, const vector<string>& req) {
    for (size_t i = 0; i < req.size(); i++) {
        if (find(groupSkills.begin(), groupSkills.end(), req[i]) == groupSkills.end()) {
            return false;
        }
    }
    return true;
}

bool sharesStudent(const StudentGroup& a, const StudentGroup& b) {
    for (size_t i = 0; i < a.members.size(); i++) {
        if (find(b.members.begin(), b.members.end(), a.members[i]) != b.members.end()) {
            return true;
        }
    }
    return false;
}

bool solveProjectCSP(int pIdx, const vector<Project>& projects, const vector<StudentGroup>& groups,
                     const vector<vector<int>>& domains, vector<int>& assign) {
    if (pIdx == (int)projects.size()) return true;

    for (size_t d = 0; d < domains[pIdx].size(); d++) {
        int gIdx = domains[pIdx][d];
        bool conflict = false;
        for (int prev = 0; prev < pIdx; prev++) {
            if (sharesStudent(groups[assign[prev]], groups[gIdx])) {
                conflict = true;
                break;
            }
        }
        if (conflict) continue;

        assign[pIdx] = gIdx;
        if (solveProjectCSP(pIdx + 1, projects, groups, domains, assign)) return true;
        assign[pIdx] = -1;
    }
    return false;
}

int main() {
    cout << "====================================================\n";
    cout << " Q21: Student Project Group Allocation (CSP)\n";
    cout << "====================================================\n";
    cout << "1. Run built-in project & student group allocation\n";
    cout << "2. Add an extra project to test constraint solver\n";
    cout << "Enter choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    vector<Project> projects = {
        {"AI_Chatbot",      {"Python", "NLP"}},
        {"Cloud_Scheduler", {"Cpp", "Cloud"}},
        {"IoT_SmartGrid",   {"Embedded", "Networking"}}
    };

    vector<StudentGroup> groups = {
        {"Group_Alpha", {"Amit", "Bina"},       {"Python", "NLP", "Cpp"}},
        {"Group_Beta",  {"Amit", "Chetan"},     {"Cpp", "Cloud"}},
        {"Group_Gamma", {"Deepa", "Eshan"},     {"Cpp", "Cloud"}},
        {"Group_Delta", {"Farah", "Gaurav"},    {"Embedded", "Networking"}},
        {"Group_Omega", {"Bina", "Harsh"},      {"Embedded", "Networking"}}
    };

    if (choice == 2) {
        string pname, s1;
        cout << "Enter extra project name and 1 required skill (e.g., WebApp React): ";
        cin >> pname >> s1;
        projects.push_back({pname, {s1}});
    }

    int P = (int)projects.size();
    vector<vector<int>> domains(P);
    for (int p = 0; p < P; p++) {
        for (size_t g = 0; g < groups.size(); g++) {
            if (hasAllSkills(groups[g].skills, projects[p].requiredSkills)) {
                domains[p].push_back((int)g);
            }
        }
    }

    vector<int> assign(P, -1);
    bool solved = solveProjectCSP(0, projects, groups, domains, assign);

    cout << "\n--- CSP Project Allocation Result ---\n";
    cout << "Valid Solution Found: " << (solved ? "YES" : "NO") << "\n";
    if (solved) {
        for (int p = 0; p < P; p++) {
            const StudentGroup& g = groups[assign[p]];
            cout << "  Project [" << projects[p].name << "] -> " << g.groupName << " (Members: ";
            for (size_t m = 0; m < g.members.size(); m++) {
                cout << g.members[m] << (m + 1 < g.members.size() ? ", " : "");
            }
            cout << ")\n";
        }
    } else {
        cout << "No valid allocation satisfies both skill requirements and disjoint student membership.\n";
    }

    return 0;
}
