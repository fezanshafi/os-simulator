# Mini OS Simulator - CCP Report

**Course:** Operating Systems Lab  
**Project:** Complex Computing Problem (CCP)  
**Weightage:** 10 Marks

---

## 1. Introduction

This report documents the design and implementation of a Mini OS Simulator that demonstrates core operating system concepts:

- **CPU Scheduling** using Priority and Round Robin algorithms
- **Process Synchronization** using the Producer-Consumer pattern
- **Deadlock Prevention** using Banker's Algorithm

The simulator is implemented in C++ with POSIX threads and runs as a command-line application.

---

## 2. Module-wise Explanation

### 2.1 Part A: Process & Scheduler Module (40%)

**Purpose:** Simulate CPU scheduling using two classical algorithms.

**Process Structure:**
```cpp
struct Process {
    int pid;              // Process ID
    int arrival_time;     // When process arrives
    int burst_time;       // CPU time needed
    int priority;         // Lower = higher priority
    vector<int> resource_needs;  // For Banker's Algorithm
    int remaining_time;   // For Round Robin
    int waiting_time;     // Statistics
    int turnaround_time;  // Statistics
};
```

**Scheduler Selection Rule:**
| Condition | Algorithm Used |
|-----------|----------------|
| ≤ 5 ready processes | Priority Scheduling (Non-preemptive) |
| > 5 ready processes | Round Robin (Preemptive, Quantum=2) |

**Priority Scheduling Algorithm:**
1. Sort processes by arrival time
2. Select process with lowest priority number (highest priority)
3. Execute completely (non-preemptive)
4. Update waiting and turnaround times
5. Add to Gantt chart

**Round Robin Algorithm:**
1. Maintain circular ready queue
2. Execute each process for time quantum (2 units)
3. If not complete, re-add to queue
4. Context switch and continue

**Output:** Text-based Gantt chart, waiting time, turnaround time, and averages.

---

### 2.2 Part B: Producer-Consumer Module (30%)

**Purpose:** Simulate concurrent process generation and consumption.

**Components:**
- **Bounded Buffer:** Circular queue with capacity of 10 processes
- **2 Producer Threads:** Generate processes with random attributes
- **1 Consumer Thread:** Fetches processes and sends to scheduler

**Synchronization Mechanism:**

```cpp
// Semaphores for buffer management
std::counting_semaphore<MAX_SIZE> empty_slots{MAX_SIZE};
std::counting_semaphore<MAX_SIZE> full_slots{0};
std::mutex mtx;  // Mutual exclusion
```

**Producer Operation:**
```
1. empty_slots.acquire()    // Wait for empty slot
2. mtx.lock()               // Enter critical section
3. buffer.push(process)     // Insert process
4. mtx.unlock()             // Exit critical section
5. full_slots.release()     // Signal full slot
```

**Consumer Operation:**
```
1. full_slots.acquire()     // Wait for full slot
2. mtx.lock()               // Enter critical section
3. process = buffer.pop()   // Remove process
4. mtx.unlock()             // Exit critical section
5. empty_slots.release()    // Signal empty slot
```

**Key Point:** No busy waiting - threads block on semaphore acquire.

---

### 2.3 Part C: Deadlock Prevention Module (30%)

**Purpose:** Ensure the system never enters an unsafe state.

**Banker's Algorithm Data Structures:**
- **Available[m]:** Available instances of each resource type
- **Maximum[n][m]:** Maximum demand of each process
- **Allocation[n][m]:** Currently allocated resources
- **Need[n][m]:** Remaining resource needs (Maximum - Allocation)

**Safety Algorithm:**
```
1. Initialize Work = Available, Finish[i] = false for all i
2. Find process i where:
   - Finish[i] == false
   - Need[i] <= Work
3. If found:
   - Work = Work + Allocation[i]
   - Finish[i] = true
   - Add i to safe sequence
   - Go to step 2
4. If all Finish[i] == true: System is SAFE
   Else: System is UNSAFE
```

**Resource Request Handling:**
1. Check if request ≤ need (process not exceeding claim)
2. Check if request ≤ available (resources are free)
3. Pretend to allocate
4. Run safety algorithm
5. If safe: grant request; else: rollback and block process

---

## 3. Scheduling Decisions

The dynamic scheduler selection is based on ready queue size:

**Rationale:**
- **≤ 5 processes:** Priority scheduling is efficient for small batches, ensuring high-priority tasks complete first without preemption overhead.
- **> 5 processes:** Round Robin prevents starvation and provides fair CPU sharing among many competing processes.

**Implementation:**
```cpp
if (processes.size() <= 5) {
    PriorityScheduler scheduler;
    scheduler.schedule(processes);
} else {
    RoundRobinScheduler scheduler(2);  // quantum = 2
    scheduler.schedule(processes);
}
```

---

## 4. Semaphore Usage Explanation

**Why Semaphores?**
- Prevent race conditions in shared buffer access
- Avoid busy waiting (unlike spinlocks)
- Coordinate producer-consumer synchronization

**Two Counting Semaphores:**
1. `empty_slots`: Tracks available buffer space (initialized to MAX_SIZE)
2. `full_slots`: Tracks items in buffer (initialized to 0)

**Mutex:** Ensures only one thread modifies the buffer at a time.

**Sequence Diagram:**
```
Producer 1    Buffer    Consumer
    |           |          |
    |--acquire empty------>|
    |--lock mutex--------->|
    |--insert process----->|
    |--unlock mutex------->|
    |--release full------->|
    |           |          |
    |           |<--acquire full
    |           |<--lock mutex
    |           |<--remove process
    |           |<--unlock mutex
    |           |<--release empty
```

---

## 5. Deadlock Prevention Logic

**Problem:** Multiple processes competing for limited resources can cause deadlock.

**Solution:** Banker's Algorithm ensures the system never enters an unsafe state.

**Safe State:** A state where there exists at least one sequence in which all processes can complete.

**Before Executing Any Process:**
1. The system checks if granting resources keeps system safe
2. If safe → process executes
3. If unsafe → process is blocked and queued

**Example Safe Sequence Check:**
```
Available: [3, 3, 2]

Process  Maximum   Allocation   Need
P0       [7,5,3]   [0,1,0]     [7,4,3]
P1       [3,2,2]   [2,0,0]     [1,2,2]
P2       [9,0,2]   [3,0,2]     [6,0,0]
P3       [2,2,2]   [2,1,1]     [0,1,1]
P4       [4,3,3]   [0,0,2]     [4,3,1]

Safe Sequence: P1 → P3 → P4 → P2 → P0
```

---

## 6. System Integration

**Menu-Driven Interface:**
```
=== MAIN MENU ===
1. Start Simulation
2. Add Process Manually
3. Display System State
4. Exit
```

**Integration Flow:**
1. User adds processes manually OR producers generate them
2. Consumer fetches from buffer
3. Banker's Algorithm checks resource safety
4. Appropriate scheduler is selected based on queue size
5. Gantt chart and statistics are displayed

---

## 7. Limitations

1. **Simulated Time:** Uses logical time units, not real CPU cycles
2. **Fixed Resources:** Number of resource types is static at compile time
3. **Single CPU:** Only one consumer thread simulates a single processor
4. **No I/O Handling:** Focus is on CPU scheduling only
5. **Text Interface:** No graphical visualization
6. **Memory:** Processes stored in memory, no virtual memory simulation

---

## 8. Future Expansion (FYP Potential)

This simulator can be expanded into:
- GUI-based OS Simulator with visual Gantt charts
- Cloud workload scheduler with network delays
- Distributed resource manager for cluster computing
- Container orchestration simulator (like mini-Kubernetes)
- Real-time OS scheduler with deadline handling

---

## 9. Conclusion

This Mini OS Simulator successfully demonstrates:
- Dynamic scheduling algorithm selection
- Thread-safe producer-consumer synchronization
- Deadlock prevention using Banker's Algorithm
- Integrated modular design

The modular C++ implementation allows easy extension and serves as a foundation for advanced OS concepts.

---

**GitHub Repository:** https://github.com/cobzeu/os-simulator

---

*End of Report*
