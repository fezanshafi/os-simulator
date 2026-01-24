# Mini OS Simulator

A command-line based simulator demonstrating core Operating System concepts.

## Features

### Part A: Process & Scheduler Module (40%)
- **Priority Scheduling** (Non-preemptive) - Used when ≤5 processes
- **Round Robin Scheduling** (Preemptive, Quantum=2) - Used when >5 processes
- Text-based Gantt Chart display
- Waiting Time and Turnaround Time statistics

### Part B: Producer-Consumer Module (30%)
- 2 Producer threads generating processes dynamically
- 1 Consumer thread fetching processes for scheduling
- Bounded buffer (size 10) with semaphore synchronization
- Mutex for mutual exclusion

### Part C: Resource Management & Deadlock Prevention (30%)
- Banker's Algorithm implementation
- Safety state checking before resource allocation
- Safe sequence calculation
- Blocked processes identification

## Compilation (Linux VM)

### Prerequisites
```bash
# Install required packages
sudo apt update
sudo apt install build-essential g++ -y

# Verify GCC version (needs 11+ for C++20)
g++ --version
```

### Build
```bash
cd os-simulator/src
make clean
make
```

### Run
```bash
./os_simulator
# OR
make run
```

## Usage

The simulator provides a menu-driven interface:

```
=== MAIN MENU ===
1. Start Simulation
2. Add Process Manually
3. Display System State
4. Exit
```

### Option 1: Start Simulation
- **Scheduler Only**: Run scheduling algorithms on manually added processes
- **Producer-Consumer Demo**: Watch threads produce/consume processes
- **Full Integration**: Producer-Consumer → Banker's Check → Scheduling

### Option 2: Add Process Manually
Add processes with:
- Arrival Time
- CPU Burst Time
- Priority (lower = higher)
- Resource Requirements (3 values)

### Option 3: Display System State
View:
- All processes in the queue
- Current scheduler selection
- Banker's Algorithm matrices (Available, Maximum, Allocation, Need)
- Safe sequence or blocked processes

## Project Structure

```
os-simulator/
├── include/
│   ├── process.h              # Process structure
│   ├── scheduler.h            # Base scheduler with Gantt chart
│   ├── priority_scheduler.h   # Priority scheduling
│   ├── round_robin_scheduler.h # Round Robin scheduling
│   ├── buffer.h               # Bounded buffer with semaphores
│   ├── producer.h             # Producer thread
│   ├── consumer.h             # Consumer thread
│   └── banker.h               # Banker's Algorithm
├── src/
│   ├── main.cpp               # Main program with menu
│   └── Makefile
└── README.md
```

## Key Concepts for Viva

### Scheduling
- **Priority (Non-preemptive)**: Process with lowest priority number runs to completion
- **Round Robin (Preemptive)**: Each process gets fixed time quantum, then context switch
- **Selection Rule**: ≤5 processes → Priority, >5 → Round Robin

### Producer-Consumer
- **Semaphores**: `empty_slots` counts free buffer spaces, `full_slots` counts occupied
- **Mutex**: Ensures only one thread modifies buffer at a time
- **No Busy Waiting**: Threads block on semaphore acquire

### Banker's Algorithm
- **Available**: Resources currently free
- **Maximum**: Max resources each process may claim
- **Allocation**: Currently allocated to each process
- **Need**: Maximum - Allocation
- **Safe State**: Exists at least one sequence where all processes can complete

## Author

OS Lab CCP Project
