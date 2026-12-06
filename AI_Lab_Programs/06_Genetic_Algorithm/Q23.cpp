/*
 * Problem 23: Logistics Delivery Route Optimization using Genetic Algorithm (TSP)
 * Description:
 *   Central warehouse (node 0) and 10 customer locations (1..10).
 *   Chromosome: permutation of the 10 customer locations.
 *   Uses Order Crossover (OX), Swap Mutation, Tournament Selection, and Elitism.
 *   Displays initial best route, improvement over generations, and final route.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

struct Point {
    double x, y;
};

double distMatrix[11][11];

double routeDistance(const vector<int>& tour) {
    double total = distMatrix[0][tour[0]];
    for (size_t i = 0; i + 1 < tour.size(); i++) {
        total += distMatrix[tour[i]][tour[i + 1]];
    }
    total += distMatrix[tour.back()][0];
    return total;
}

// Order Crossover (OX) for permutation chromosomes
vector<int> orderCrossover(const vector<int>& p1, const vector<int>& p2) {
    int n = (int)p1.size();
    vector<int> child(n, -1);
    int a = rand() % n;
    int b = rand() % n;
    if (a > b) swap(a, b);

    vector<bool> used(11, false);
    for (int i = a; i <= b; i++) {
        child[i] = p1[i];
        used[p1[i]] = true;
    }

    int idx = (b + 1) % n;
    for (int i = 0; i < n; i++) {
        int gene = p2[(b + 1 + i) % n];
        if (!used[gene]) {
            child[idx] = gene;
            used[gene] = true;
            idx = (idx + 1) % n;
        }
    }
    return child;
}

void swapMutate(vector<int>& tour, double mutRate) {
    if ((double)rand() / RAND_MAX < mutRate) {
        int i = rand() % tour.size();
        int j = rand() % tour.size();
        swap(tour[i], tour[j]);
    }
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q23: Logistics Delivery Route (Genetic Algorithm)\n";
    cout << "====================================================\n";
    cout << "1. Use built-in warehouse + 10 customer coordinates\n";
    cout << "2. Enter custom GA parameters (popSize, generations)\n";
    cout << "Enter choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    int popSize = 60, generations = 120;
    if (choice == 2) {
        cout << "Enter population size (>= 10) and generations (>= 10): ";
        while (!(cin >> popSize >> generations) || popSize < 10 || generations < 10) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Re-enter: ";
        }
    }

    vector<Point> pts = {
        {50, 50}, // 0: Central Warehouse
        {10, 20}, {20, 80}, {35, 15}, {40, 75}, {65, 85},
        {80, 70}, {90, 40}, {75, 15}, {55, 25}, {25, 45}
    };

    for (int i = 0; i <= 10; i++) {
        for (int j = 0; j <= 10; j++) {
            double dx = pts[i].x - pts[j].x;
            double dy = pts[i].y - pts[j].y;
            distMatrix[i][j] = sqrt(dx * dx + dy * dy);
        }
    }

    vector<vector<int>> pop(popSize);
    vector<int> base = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    for (int i = 0; i < popSize; i++) {
        pop[i] = base;
        random_shuffle(pop[i].begin(), pop[i].end());
    }

    vector<int> initialBest = pop[0];
    double initialDist = routeDistance(pop[0]);
    for (int i = 1; i < popSize; i++) {
        double d = routeDistance(pop[i]);
        if (d < initialDist) {
            initialDist = d;
            initialBest = pop[i];
        }
    }

    cout << "\nInitial Best Route: Warehouse -> ";
    for (int c : initialBest) cout << "C" << c << " -> ";
    cout << "Warehouse\nInitial Distance  : " << fixed << setprecision(2) << initialDist
         << " (Fitness = " << setprecision(5) << 1.0 / initialDist << ")\n\n";

    vector<int> globalBest = initialBest;
    double globalBestDist = initialDist;

    cout << "--- Fitness Improvement Over Generations ---\n";
    for (int gen = 1; gen <= generations; gen++) {
        vector<double> dists(popSize);
        int bestIdx = 0;
        for (int i = 0; i < popSize; i++) {
            dists[i] = routeDistance(pop[i]);
            if (dists[i] < dists[bestIdx]) bestIdx = i;
        }
        if (dists[bestIdx] < globalBestDist) {
            globalBestDist = dists[bestIdx];
            globalBest = pop[bestIdx];
        }

        if (gen == 1 || gen % 20 == 0 || gen == generations) {
            int bars = max(1, (int)(400.0 / globalBestDist * 10));
            cout << "Gen " << setw(3) << gen << " | Best Dist: " << fixed << setprecision(2)
                 << setw(7) << globalBestDist << " | Fitness: " << setprecision(5)
                 << (1.0 / globalBestDist) << " | ";
            for (int b = 0; b < min(bars, 30); b++) cout << "#";
            cout << "\n";
        }

        vector<vector<int>> nextPop;
        nextPop.push_back(globalBest); // Elitism

        while ((int)nextPop.size() < popSize) {
            // Tournament selection (size 3)
            int p1 = rand() % popSize;
            for (int k = 0; k < 2; k++) {
                int cand = rand() % popSize;
                if (dists[cand] < dists[p1]) p1 = cand;
            }
            int p2 = rand() % popSize;
            for (int k = 0; k < 2; k++) {
                int cand = rand() % popSize;
                if (dists[cand] < dists[p2]) p2 = cand;
            }

            vector<int> child = orderCrossover(pop[p1], pop[p2]);
            swapMutate(child, 0.20);
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "\n=== Optimized Delivery Route ===\n";
    cout << "Route: Warehouse -> ";
    for (int c : globalBest) cout << "C" << c << " -> ";
    cout << "Warehouse\n";
    cout << "Minimum Total Distance: " << fixed << setprecision(2) << globalBestDist << "\n";
    cout << "Best Fitness (1/Dist) : " << setprecision(5) << (1.0 / globalBestDist) << "\n";

    return 0;
}
