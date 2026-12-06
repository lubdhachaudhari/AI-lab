/*
 * Problem 18: Airline Crew Assignment using CSP
 * Description:
 *   Assigns eligible pilot + cabin crew combinations (domains) to flights (variables).
 *   Constraints:
 *     1) Crew members must be qualified for the flight type.
 *     2) Same crew member cannot be assigned to overlapping flights.
 *     3) Crew availability and maximum duty-hour restrictions are respected.
 */

#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct CrewMember {
    string name;
    string role; // "Pilot" or "Cabin"
    bool intlQualified;
    int maxDutyHours;
};

struct Flight {
    string code;
    int startHour;
    int endHour;
    bool isInternational;
};

struct CrewCombo {
    int pilotIdx;
    int cabinIdx;
};

bool flightsOverlap(const Flight& a, const Flight& b) {
    return !(a.endHour <= b.startHour || b.endHour <= a.startHour);
}

bool solveCrewCSP(int fIdx, const vector<Flight>& flights, const vector<CrewMember>& crew,
                  const vector<vector<CrewCombo>>& domains, vector<CrewCombo>& assign,
                  vector<int>& dutyHours) {
    if (fIdx == (int)flights.size()) return true;

    for (size_t d = 0; d < domains[fIdx].size(); d++) {
        CrewCombo cand = domains[fIdx][d];
        int dur = flights[fIdx].endHour - flights[fIdx].startHour;

        // Check duty-hour restrictions
        if (dutyHours[cand.pilotIdx] + dur > crew[cand.pilotIdx].maxDutyHours) continue;
        if (dutyHours[cand.cabinIdx] + dur > crew[cand.cabinIdx].maxDutyHours) continue;

        // Check overlap with previously assigned flights
        bool overlap = false;
        for (int prev = 0; prev < fIdx; prev++) {
            if (flightsOverlap(flights[fIdx], flights[prev])) {
                if (assign[prev].pilotIdx == cand.pilotIdx || assign[prev].cabinIdx == cand.cabinIdx) {
                    overlap = true;
                    break;
                }
            }
        }
        if (overlap) continue;

        assign[fIdx] = cand;
        dutyHours[cand.pilotIdx] += dur;
        dutyHours[cand.cabinIdx] += dur;

        if (solveCrewCSP(fIdx + 1, flights, crew, domains, assign, dutyHours)) return true;

        dutyHours[cand.pilotIdx] -= dur;
        dutyHours[cand.cabinIdx] -= dur;
    }
    return false;
}

int main() {
    cout << "====================================================\n";
    cout << " Q18: Airline Crew Assignment (CSP)\n";
    cout << "====================================================\n";
    cout << "1. Use built-in airline flights & crew data\n";
    cout << "2. Enter custom flight count (uses crew pool)\n";
    cout << "Enter choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    vector<CrewMember> crew = {
        {"Capt_Arjun",  "Pilot", true,  10},
        {"Capt_Meera",  "Pilot", false, 8},
        {"Capt_Rohan",  "Pilot", true,  9},
        {"Crew_Sana",   "Cabin", true,  10},
        {"Crew_Vikram", "Cabin", false, 8},
        {"Crew_Neha",   "Cabin", true,  9}
    };

    vector<Flight> flights;
    if (choice == 1) {
        flights = {
            {"AI-101", 8,  12, true},
            {"AI-202", 10, 13, false},
            {"AI-303", 14, 18, true},
            {"AI-404", 15, 18, false}
        };
    } else {
        int k;
        cout << "Enter number of flights: ";
        while (!(cin >> k) || k < 1) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input: ";
        }
        flights.resize(k);
        for (int i = 0; i < k; i++) {
            int intl;
            cout << "Flight " << i + 1 << " code, startHour, endHour, international(1/0): ";
            cin >> flights[i].code >> flights[i].startHour >> flights[i].endHour >> intl;
            flights[i].isInternational = (intl != 0);
        }
    }

    // Build eligible crew combination domains per flight based on qualification
    int F = (int)flights.size();
    vector<vector<CrewCombo>> domains(F);
    for (int f = 0; f < F; f++) {
        for (size_t p = 0; p < crew.size(); p++) {
            if (crew[p].role != "Pilot") continue;
            if (flights[f].isInternational && !crew[p].intlQualified) continue;
            for (size_t c = 0; c < crew.size(); c++) {
                if (crew[c].role != "Cabin") continue;
                if (flights[f].isInternational && !crew[c].intlQualified) continue;
                domains[f].push_back({(int)p, (int)c});
            }
        }
    }

    vector<CrewCombo> assign(F, {-1, -1});
    vector<int> dutyHours(crew.size(), 0);
    bool solved = solveCrewCSP(0, flights, crew, domains, assign, dutyHours);

    cout << "\n--- CSP Crew Assignment Result ---\n";
    cout << "Valid Solution Found: " << (solved ? "YES" : "NO") << "\n";
    if (solved) {
        for (int f = 0; f < F; f++) {
            cout << "  Flight " << flights[f].code << " [" << flights[f].startHour << ":00-"
                 << flights[f].endHour << ":00, " << (flights[f].isInternational ? "Intl" : "Domestic")
                 << "] -> Pilot: " << crew[assign[f].pilotIdx].name
                 << ", Cabin: " << crew[assign[f].cabinIdx].name << "\n";
        }
        cout << "\nDuty Hours Used:\n";
        for (size_t i = 0; i < crew.size(); i++) {
            cout << "  " << crew[i].name << ": " << dutyHours[i] << "/" << crew[i].maxDutyHours << " hrs\n";
        }
    } else {
        cout << "No valid crew assignment satisfies qualification, overlap, and duty-hour constraints.\n";
    }

    return 0;
}
