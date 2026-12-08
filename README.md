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
- Runs all five schedulers on the same input and shows waiting, turnaround and response time.

### 4. AI-Based Scheduler
- A KNN model (K = 5) chooses a scheduling algorithm, and the program runs that algorithm.
- Features: process count, average burst, burst standard deviation, average arrival gap, average priority.
- Training data: 600 generated workloads, labelled by the algorithm with the lowest average waiting time.
- Evaluation compares FCFS, a simple heuristic, KNN and an oracle (best of the five) on normal, heavy and boundary workloads, and saves `results.csv`.
- Limitation: burst times are assumed to be known in advance. SJF is often optimal here, so KNN has little room to beat the heuristic.

### Real Process Execution (menu option 9)
- The KNN model chooses a scheduler, which builds the schedule (Gantt chart).
- The parent creates one child per process with `fork()` and dispatches them with `SIGCONT` and `SIGSTOP`.
- Children report CPU time back through a `pipe`; the parent uses `waitpid` and handles Ctrl+C.
- 1 time unit = 50 ms. Limits: 20 processes, 600 time units.
- Limitations: the order is computed before execution, arrivals are simulated, and measured times vary slightly between runs.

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

Run `make run` and pick an option from the menu. Enter processes (option 1) before options 3, 4 or 9.

Run the tests with `make test`.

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
- Make scheduling decisions online while processes are running.

## Author

Developed as an Operating Systems academic project.

---

**IntelliSched-C — Intelligent Scheduling and Resource Management Simulator**

## AI Usage Declaration

Claude (Anthropic) was used to review the first version of this project and to write
major changes: the menu and input validation, the restructured schedulers, the KNN
model and evaluation, the real process execution (fork, signals, pipe), the automated
tests and the related README text.
