# Artificial Intelligence Lab Programs in C++

A complete, beginner-friendly C++17 collection of **62 Artificial Intelligence lab programs** implementing classical search, heuristic search, adversarial game search, automated planning, constraint satisfaction problems (CSP), genetic algorithms (GA), particle swarm optimization (PSO & Binary PSO), and ant colony optimization (ACO).

Every `.cpp` file compiles and runs independently using only the C++ standard library (`iostream`, `vector`, `queue`, `stack`, `algorithm`, `cmath`, `string`, `iomanip`, `cstdlib`), with built-in sample data and interactive input options.

---

## Requirements

- **Compiler**: `g++` (GCC / MinGW) supporting C++17 (`-std=c++17`)
- **Standard**: C++17 (no external libraries required)

---

## How to Compile and Run

Navigate to the folder containing any question file (for example `Q01.cpp`) and run:

```bash
g++ -std=c++17 Q01.cpp -o Q01
./Q01
```

On Windows (PowerShell / Command Prompt):

```powershell
g++ -std=c++17 Q01.cpp -o Q01.exe
.\Q01.exe
```

### Example Commands

```bash
# Compile and run Q03 (Campus Evacuation BFS & DFS)
cd 01_BFS_DFS
g++ -std=c++17 Q03.cpp -o Q03
./Q03

# Compile and run Q13 (Tic-Tac-Toe Minimax)
cd ../03_Game_Search
g++ -std=c++17 Q13.cpp -o Q13
./Q13

# Compile and run Q22 (N-Queens CSP)
cd ../05_CSP
g++ -std=c++17 Q22.cpp -o Q22
./Q22
```

---

## Folder Structure

```text
AI_Lab_Programs/
│
├── README.md
├── .gitignore
│
├── 01_BFS_DFS/
│   ├── Q03.cpp
│   ├── Q04.cpp
│   └── Q05.cpp
│
├── 02_AStar_Greedy/
│   ├── Q01.cpp
│   ├── Q06.cpp
│   ├── Q07.cpp
│   └── Q08.cpp
│
├── 03_Game_Search/
│   ├── Q02.cpp
│   └── Q13.cpp
│
├── 04_Goal_Stack_Planning/
│   ├── Q09.cpp
│   ├── Q10.cpp
│   ├── Q11.cpp
│   └── Q12.cpp
│
├── 05_CSP/
│   ├── Q14.cpp
│   ├── Q15.cpp
│   ├── Q16.cpp
│   ├── Q17.cpp
│   ├── Q18.cpp
│   ├── Q19.cpp
│   ├── Q20.cpp
│   ├── Q21.cpp
│   └── Q22.cpp
│
├── 06_Genetic_Algorithm/
│   └── Q23.cpp – Q34.cpp
│
├── 07_Particle_Swarm_Optimization/
│   └── Q35.cpp – Q46.cpp
│
├── 08_Ant_Colony_Optimization/
│   └── Q47.cpp – Q58.cpp
│
└── 09_Other_Search_Problems/
    ├── Q59.cpp
    ├── Q60.cpp
    ├── Q61.cpp
    └── Q62.cpp
```

---

## Algorithms Used

1. **Uninformed Search**: Breadth-First Search (BFS), Depth-First Search (DFS)
2. **Informed / Heuristic Search**: A* Search, Greedy Best-First Search
3. **Adversarial Game Search**: Minimax (and Alpha-Beta Pruning for Connect-3)
4. **Automated Planning**: Goal Stack Planning (GSP), Partial Order Planning (POP)
5. **Constraint Satisfaction Problems (CSP)**: Backtracking, Forward Checking, Graph Coloring, N-Queens, Timetabling, Scheduling
6. **Evolutionary Computation**: Genetic Algorithms (Binary, Real-Valued, and Permutation/OX/PPX)
7. **Swarm Intelligence**: Particle Swarm Optimization (PSO), Binary PSO (Sigmoid Transfer), Ant Colony Optimization (ACO)

---

## Complete List of All 62 Lab Questions

### 01. BFS & DFS (`01_BFS_DFS/`)
| Q# | File | Problem Description | Algorithm |
|---|---|---|---|
| 3 | `Q03.cpp` | University campus fire emergency evacuation route finder | BFS & DFS |
| 4 | `Q04.cpp` | Hospital delivery robot route from pharmacy to patient room | BFS & DFS |
| 5 | `Q05.cpp` | Municipal water supply network connectivity & unreachable junctions | DFS & BFS |

### 02. A* & Greedy Best First Search (`02_AStar_Greedy/`)
| Q# | File | Problem Description | Algorithm |
|---|---|---|---|
| 1 | `Q01.cpp` | Emergency ambulance dispatch on weighted GPS city road network | A* Search |
| 6 | `Q06.cpp` | Smart city navigation system & warehouse robot grid navigation | A* Search |
| 7 | `Q07.cpp` | Tourist route recommendation from hotel to destination | A* Search |
| 8 | `Q08.cpp` | Tourist route recommendation from hotel to destination | Greedy Best-First Search |

### 03. Adversarial Game Search (`03_Game_Search/`)
| Q# | File | Problem Description | Algorithm |
|---|---|---|---|
| 2 | `Q02.cpp` | Connect-3 two-player game on a 4x4 vertical grid | Minimax (Alpha-Beta) |
| 13 | `Q13.cpp` | Intelligent Tic-Tac-Toe (Human vs AI Agent) | Minimax |

### 04. Goal Stack Planning & Partial Order Planning (`04_Goal_Stack_Planning/`)
| Q# | File | Problem Description | Algorithm |
|---|---|---|---|
| 9 | `Q09.cpp` | Warehouse robot package collection and vehicle loading | Goal Stack Planning |
| 10 | `Q10.cpp` | Smart home assistant arrival preparation | Goal Stack Planning |
| 11 | `Q11.cpp` | Hospital patient admission workflow planning | Goal Stack Planning |
| 12 | `Q12.cpp` | University technical symposium task planning | Partial Order Planning |

### 05. Constraint Satisfaction Problems (`05_CSP/`)
| Q# | File | Problem Description | Algorithm |
|---|---|---|---|
| 14 | `Q14.cpp` | University examination timetable (5 subjects, 3 days x 4 slots) | CSP Backtracking |
| 15 | `Q15.cpp` | University classroom allocation (capacity & uniqueness constraints) | CSP Backtracking |
| 16 | `Q16.cpp` | Hospital employee shift scheduling (availability & min staffing) | CSP Backtracking |
| 17 | `Q17.cpp` | Map coloring of 7 neighboring states with 4 colors | CSP Backtracking |
| 18 | `Q18.cpp` | Airline crew assignment (qualifications, overlaps, duty hours) | CSP Backtracking |
| 19 | `Q19.cpp` | Manufacturing job scheduling (machine conflicts & precedence) | CSP Backtracking |
| 20 | `Q20.cpp` | Logistics delivery assignment (5 vehicles, 10 locations, windows) | CSP Backtracking |
| 21 | `Q21.cpp` | Student project group allocation (skills & disjoint students) | CSP Backtracking |
| 22 | `Q22.cpp` | Classic N-Queens problem | CSP Backtracking |

### 06. Genetic Algorithms (`06_Genetic_Algorithm/`)
| Q# | File | Problem Description | Algorithm |
|---|---|---|---|
| 23 | `Q23.cpp` | Logistics delivery route for 10 customer locations (TSP) | GA (Order Crossover) |
| 24 | `Q24.cpp` | IT employee-task assignment (8 employees, 8 tasks) | GA (Permutation) |
| 25 | `Q25.cpp` | Examination timetable optimization (10 subjects, 15 slots) | GA |
| 26 | `Q26.cpp` | Electric vehicle fleet routing (10 EVs, 30 customers) | GA |
| 27 | `Q27.cpp` | Manufacturing makespan minimization (5 products, 3 machines) | GA (PPX Crossover) |
| 28 | `Q28.cpp` | Cloud VM task allocation (10 VMs, 20 tasks) | GA |
| 29 | `Q29.cpp` | Traffic signal green duration optimization (4 signals) | Real-Valued GA |
| 30 | `Q30.cpp` | Economic load dispatch (5 generators) | Real-Valued GA |
| 31 | `Q31.cpp` | Communication network routing (10 routers) | Path-Based GA |
| 32 | `Q32.cpp` | Feature selection on 20-feature dataset | Binary GA |
| 33 | `Q33.cpp` | Neural network hyperparameter optimization (educational MLP) | GA |
| 34 | `Q34.cpp` | Wireless sensor network placement & coverage optimization | GA |

### 07. Particle Swarm Optimization (`07_Particle_Swarm_Optimization/`)
| Q# | File | Problem Description | Algorithm |
|---|---|---|---|
| 35 | `Q35.cpp` | Traffic signal green duration optimization (4 signals) | PSO |
| 36 | `Q36.cpp` | Electric vehicle fleet energy optimization (10 EVs, 30 customers) | PSO |
| 37 | `Q37.cpp` | Cloud VM resource allocation (10 VMs, 20 tasks) | PSO |
| 38 | `Q38.cpp` | Wireless sensor network placement & area coverage | PSO |
| 39 | `Q39.cpp` | Economic load dispatch (5 generators) | PSO |
| 40 | `Q40.cpp` | Manufacturing production cost & completion time optimization | PSO |
| 41 | `Q41.cpp` | Municipal water distribution pumping energy minimization | PSO |
| 42 | `Q42.cpp` | Solar panel tilt angle optimization | PSO |
| 43 | `Q43.cpp` | Neural network hyperparameter optimization (educational MLP) | PSO |
| 44 | `Q44.cpp` | Feature selection on 20-feature dataset | Binary PSO |
| 45 | `Q45.cpp` | Computer network routing (10 routers, cost & delay) | Priority-Encoded PSO |
| 46 | `Q46.cpp` | Medical image segmentation thresholding (Otsu's variance) | PSO |

### 08. Ant Colony Optimization (`08_Ant_Colony_Optimization/`)
| Q# | File | Problem Description | Algorithm |
|---|---|---|---|
| 47 | `Q47.cpp` | Logistics delivery route (warehouse + 10 customers) | ACO (TSP) |
| 48 | `Q48.cpp` | Ambulance shortest-time path across city intersections | ACO |
| 49 | `Q49.cpp` | Communication network routing (10 routers) | ACO |
| 50 | `Q50.cpp` | Tourist route recommendation (8 attractions + hotel) | ACO (TSP) |
| 51 | `Q51.cpp` | Manufacturing job scheduling (5 machines, 10 jobs) | ACO |
| 52 | `Q52.cpp` | Autonomous warehouse robot 2D grid pathfinding | ACO |
| 53 | `Q53.cpp` | Electric vehicle route planning with charging stations | ACO |
| 54 | `Q54.cpp` | Water distribution pipeline spanning tree optimization | ACO |
| 55 | `Q55.cpp` | Feature selection on 20-feature dataset | ACO |
| 56 | `Q56.cpp` | Medical image segmentation thresholding (Otsu quality) | ACO |
| 57 | `Q57.cpp` | Telecom communication tower placement | ACO |
| 58 | `Q58.cpp` | Examination timetable conflict minimization | ACO |

### 09. Other Search & Scheduling Problems (`09_Other_Search_Problems/`)
| Q# | File | Problem Description | Algorithm |
|---|---|---|---|
| 59 | `Q59.cpp` | Autonomous robot 6x6 warehouse navigation | A* Search |
| 60 | `Q60.cpp` | Autonomous robot 6x6 warehouse navigation | Best-First Search |
| 61 | `Q61.cpp` | College timetable generator (5 courses, 4 slots, 3 rooms) | BFS State-Space Search |
| 62 | `Q62.cpp` | College timetable generator (5 courses, 4 slots, 3 rooms) | CSP (Backtracking + FC) |

---

## Learning Objectives

- Understand uninformed vs. informed graph and grid search (`BFS`, `DFS`, `Greedy Best-First`, `A*`).
- Implement adversarial decision-making in deterministic two-player games (`Minimax` & `Alpha-Beta`).
- Model real-world planning workflows using `Goal Stack Planning` and `Partial Order Planning`.
- Formulate scheduling, allocation, and graph problems as `Constraint Satisfaction Problems (CSP)`.
- Apply metaheuristic optimization (`Genetic Algorithms`, `PSO`, `Binary PSO`, `ACO`) to combinatorial and continuous problems.
