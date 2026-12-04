# IntelliSched-C
### Intelligent CPU Scheduling and Memory Management Simulator

IntelliSched-C is a menu-driven Operating Systems project developed in the C programming language. It simulates different CPU scheduling algorithms, memory page replacement techniques, and deadlock management algorithms. It also includes an AI-based scheduler recommendation system using a simple K-Nearest Neighbors (KNN) approach.

## Features

### 1. CPU Scheduling Algorithms
The project implements the following CPU scheduling algorithms:

- First Come First Serve (FCFS)
- Shortest Job First (SJF)
- Round Robin (RR)
- Priority Scheduling
- Multilevel Feedback Queue (MLFQ)

The simulator calculates:
- Completion Time
- Turnaround Time
- Waiting Time
- Response Time
- Average Waiting Time
- Average Turnaround Time

### 2. Gantt Chart
- Displays the execution order of processes.
- Shows process execution intervals.
- Helps visualize CPU scheduling behavior.

### 3. Algorithm Comparison
- Compares the performance of different scheduling algorithms.
- Displays average waiting and turnaround times.
- Helps identify suitable scheduling algorithms.

### 4. AI-Based Scheduler
- Recommends a scheduling algorithm based on process information.
- Uses a KNN-based prediction approach.
- Provides an intelligent scheduling recommendation.

### 5. Memory Management
Implements four page replacement algorithms:

- FIFO (First In First Out)
- LRU (Least Recently Used)
- Optimal Page Replacement
- Clock Page Replacement

The simulator displays page faults and page replacement results.

### 6. Banker's Algorithm
- Implements the Banker's Algorithm for deadlock avoidance.
- Calculates the Need Matrix.
- Checks whether the system is in a safe state.
- Displays the safe sequence when one exists.

### 7. Deadlock Detection
- Implements a deadlock detection algorithm.
- Uses Allocation, Request, and Available resource information.
- Identifies whether processes are deadlocked.

## Technologies Used

- Programming Language: C
- Compiler: GCC
- Build System: GNU Make
- Operating System: Linux / Ubuntu
- Header Files: Standard C libraries

## Project Structure

```text
IntelliSched-C/
│
├── include/
│   ├── ai_scheduler.h
│   ├── bankers.h
│   ├── comparison.h
│   ├── deadlock.h
│   ├── gantt.h
│   ├── knn.h
│   ├── memory.h
│   ├── process.h
│   └── scheduler.h
│
├── src/
│   ├── ai_scheduler.c
│   ├── bankers.c
│   ├── comparison.c
│   ├── deadlock.c
│   ├── fcfs.c
│   ├── main.c
    ├── gantt.c
│   ├── knn.c
│   ├── mlfq.c
│   ├── priority.c
│   ├── process.c
│   ├── round_robin.c
│   ├── sjf.c
│   └── memory/
│       └── page_replacement.c
│
├── Makefile
└── README.md
```

## Installation and Execution

### Requirements

Make sure GCC and Make are installed on your Ubuntu system.

Install them using:

```bash
sudo apt update
sudo apt install gcc make
```

### Clone the Repository

```bash
git clone <repository-url>
cd IntelliSched-C
```

Replace `<repository-url>` with your actual repository URL.

### Compile the Project

```bash
make
```

### Run the Project

```bash
make run
```

### Clean Build Files

```bash
make clean
```

## How to Use

1. Compile the project using `make`.
2. Run the program using `make run`.
3. Follow the menu displayed in the terminal.
4. Enter the required process and resource information.
5. Select the scheduling or memory management operation.
6. View the calculated results and recommendations.

## Project Objectives

- Understand CPU scheduling concepts.
- Compare different scheduling algorithms.
- Understand memory page replacement techniques.
- Learn deadlock avoidance and detection.
- Explore basic machine learning concepts through KNN.
- Apply Operating Systems concepts using C programming.

## Future Improvements

- Add more scheduling algorithms.
- Improve AI-based scheduling recommendations.
- Add graphical visualization.
- Improve input validation and error handling.
- Add automated testing.

## Author

Developed as an Operating Systems academic project.

---

**IntelliSched-C — Intelligent Scheduling and Resource Management Simulator**
