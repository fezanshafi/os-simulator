# VIVA PREPARATION GUIDE
## Mini OS Simulator - Complete Study Material

---

# PART A: PROCESS & SCHEDULER MODULE (40%)

## What is a Process?
A process is a program in execution. In our simulator, each process has:
- **PID**: Unique identifier (P0, P1, P2...)
- **Arrival Time**: When the process enters the system
- **Burst Time**: How much CPU time it needs
- **Priority**: Importance level (lower number = higher priority)
- **Resource Vector**: Resources it needs [R0, R1, R2]

## CPU Scheduling
CPU scheduling decides which process runs next when the CPU is free.

### Priority Scheduling (Non-Preemptive)
**How it works:**
1. Look at all processes that have arrived
2. Pick the one with LOWEST priority number (highest importance)
3. Let it run COMPLETELY (non-preemptive = no interruption)
4. Repeat

**Example:**
```
Process  Arrival  Burst  Priority
P0       0        5      2
P1       1        3      1      ← Highest priority (lowest number)
P2       2        8      3
```
At time 0: Only P0 has arrived → P0 runs
At time 5: P1 and P2 have arrived → P1 runs (priority 1 < 2 < 3)
At time 8: Only P2 left → P2 runs

### Round Robin (Preemptive)
**How it works:**
1. Each process gets a fixed TIME QUANTUM (2 units in our system)
2. If process finishes within quantum → done
3. If not finished → goes to back of queue
4. Next process runs for its quantum
5. Repeat until all done

**Example (Quantum = 2):**
```
Process  Burst
P0       5
P1       3
P2       4
```
```
Time 0-2:  P0 runs (remaining: 3)
Time 2-4:  P1 runs (remaining: 1)  
Time 4-6:  P2 runs (remaining: 2)
Time 6-8:  P0 runs (remaining: 1)
Time 8-9:  P1 runs (remaining: 0) ← P1 done
Time 9-11: P2 runs (remaining: 0) ← P2 done
Time 11-12: P0 runs (remaining: 0) ← P0 done
```

### Why Dynamic Selection?
**≤5 processes → Priority Scheduling**
- Small batch, quick decisions
- High-priority tasks complete first
- Less overhead

**>5 processes → Round Robin**
- Many processes = need fairness
- Prevents starvation (everyone gets CPU time)
- Better response time for all

### Formulas You MUST Know
```
Turnaround Time = Completion Time - Arrival Time
Waiting Time = Turnaround Time - Burst Time
Average Waiting Time = Sum of all Waiting Times / Number of Processes
```

### Gantt Chart
A timeline showing which process ran when:
```
+-----+---+--------+------+
| P0  |P1 |   P2   |  P3  |
+-----+---+--------+------+
0     5   8        16     22
```

---

# PART B: PRODUCER-CONSUMER MODULE (30%)

## The Problem
- **Producers**: Create new processes (like users submitting jobs)
- **Consumer**: CPU that fetches and executes processes
- **Buffer**: Shared queue between them (size = 10)

**Challenge**: Multiple threads accessing shared data = RACE CONDITIONS!

## What is a Race Condition?
When two threads modify shared data simultaneously, results become unpredictable.

**Example of BAD situation:**
```
Producer 1 reads buffer size = 5
Producer 2 reads buffer size = 5
Producer 1 adds item, sets size = 6
Producer 2 adds item, sets size = 6  ← WRONG! Should be 7!
```

## Solution: Semaphores + Mutex

### What is a Semaphore?
A counter that controls access to resources.
- `acquire()`: Decrease counter. If 0, WAIT (block).
- `release()`: Increase counter. Wake up waiting threads.

### Our Two Semaphores
```cpp
counting_semaphore empty_slots{10};  // 10 empty spaces initially
counting_semaphore full_slots{0};    // 0 items initially
```

### What is a Mutex?
A lock that only ONE thread can hold at a time.
```cpp
mutex mtx;
mtx.lock();    // Only I can access now
// Critical section - modify shared data
mtx.unlock();  // Others can access now
```

## Producer Algorithm (MEMORIZE THIS!)
```
1. empty_slots.acquire()    ← Wait if buffer is FULL
2. mutex.lock()             ← Enter critical section
3. buffer.push(process)     ← Add process to buffer
4. mutex.unlock()           ← Exit critical section
5. full_slots.release()     ← Signal: "item available!"
```

## Consumer Algorithm (MEMORIZE THIS!)
```
1. full_slots.acquire()     ← Wait if buffer is EMPTY
2. mutex.lock()             ← Enter critical section
3. process = buffer.pop()   ← Remove process from buffer
4. mutex.unlock()           ← Exit critical section
5. empty_slots.release()    ← Signal: "space freed!"
```

## Why No Busy Waiting?
**Busy waiting (BAD):**
```cpp
while (buffer.isFull()) {
    // Do nothing, waste CPU cycles
}
```

**Semaphore (GOOD):**
```cpp
empty_slots.acquire();  // Thread sleeps, CPU does other work
```

## Visual Flow
```
[Producer 1]  →  
                  →  [BUFFER]  →  [Consumer] → [Scheduler]
[Producer 2]  →      (10 slots)
```

---

# PART C: DEADLOCK PREVENTION (30%)

## What is Deadlock?
When processes wait forever for resources held by each other.

**Example:**
```
P1 holds R1, needs R2
P2 holds R2, needs R1
→ Both wait forever = DEADLOCK!
```

## Banker's Algorithm
A method to PREVENT deadlock by checking if allocation is SAFE before granting.

**Analogy:** Like a bank that won't give out more loans than it can cover.

## The 4 Data Structures

### 1. Available Vector
Resources currently free in the system.
```
Available = [3, 3, 2]  // 3 of R0, 3 of R1, 2 of R2
```

### 2. Maximum Matrix
Maximum resources each process might need.
```
        R0  R1  R2
P0      7   5   3
P1      3   2   2
P2      9   0   2
```

### 3. Allocation Matrix
Resources currently held by each process.
```
        R0  R1  R2
P0      0   1   0
P1      2   0   0
P2      3   0   2
```

### 4. Need Matrix
What each process still needs. **Need = Maximum - Allocation**
```
        R0  R1  R2
P0      7   4   3   (7-0, 5-1, 3-0)
P1      1   2   2   (3-2, 2-0, 2-0)
P2      6   0   0   (9-3, 0-0, 2-2)
```

## Safety Algorithm (MEMORIZE THIS!)
```
1. Work = Available             // Copy available resources
2. Finish[i] = false for all   // No process finished yet

3. Find process i where:
   - Finish[i] == false
   - Need[i] <= Work           // Can we satisfy its needs?
   
4. If found:
   - Work = Work + Allocation[i]  // Process returns resources
   - Finish[i] = true
   - Add i to safe sequence
   - Go to step 3
   
5. If all Finish[i] == true: SAFE!
   Else: UNSAFE!
```

## Example Walkthrough
```
Available = [3, 3, 2]

        Allocation    Need
P0      [0, 1, 0]    [7, 4, 3]
P1      [2, 0, 0]    [1, 2, 2]
P2      [3, 0, 2]    [6, 0, 0]
P3      [2, 1, 1]    [0, 1, 1]
P4      [0, 0, 2]    [4, 3, 1]
```

**Step 1:** Work = [3, 3, 2]
- Can P0 run? Need [7,4,3] > Work [3,3,2] → NO
- Can P1 run? Need [1,2,2] ≤ Work [3,3,2] → YES!
- P1 finishes, Work = [3,3,2] + [2,0,0] = [5,3,2]

**Step 2:** Work = [5, 3, 2]
- Can P3 run? Need [0,1,1] ≤ Work [5,3,2] → YES!
- P3 finishes, Work = [5,3,2] + [2,1,1] = [7,4,3]

**Step 3:** Work = [7, 4, 3]
- Can P4 run? Need [4,3,1] ≤ Work [7,4,3] → YES!
- P4 finishes, Work = [7,4,3] + [0,0,2] = [7,4,5]

**Step 4:** Work = [7, 4, 5]
- Can P2 run? Need [6,0,0] ≤ Work [7,4,5] → YES!
- P2 finishes, Work = [7,4,5] + [3,0,2] = [10,4,7]

**Step 5:** Work = [10, 4, 7]
- Can P0 run? Need [7,4,3] ≤ Work [10,4,7] → YES!
- P0 finishes

**SAFE! Safe Sequence: P1 → P3 → P4 → P2 → P0**

## What If Unsafe?
- Process is BLOCKED
- Added to blocked queue
- Waits until resources become available

---

# INTEGRATION FLOW

```
┌─────────────────────────────────────────────────────────────┐
│                    USER INPUT                                │
│              (Add Process / Start Simulation)                │
└──────────────────────────┬──────────────────────────────────┘
                           ↓
┌─────────────────────────────────────────────────────────────┐
│                   PRODUCER THREADS                           │
│               (Generate processes dynamically)               │
└──────────────────────────┬──────────────────────────────────┘
                           ↓
┌─────────────────────────────────────────────────────────────┐
│                   BOUNDED BUFFER                             │
│              (Semaphores + Mutex for sync)                   │
└──────────────────────────┬──────────────────────────────────┘
                           ↓
┌─────────────────────────────────────────────────────────────┐
│                   CONSUMER THREAD                            │
│               (Fetches from buffer)                          │
└──────────────────────────┬──────────────────────────────────┘
                           ↓
┌─────────────────────────────────────────────────────────────┐
│                BANKER'S ALGORITHM CHECK                      │
│              (Is it safe to allocate?)                       │
│                    ↓           ↓                             │
│                 SAFE        UNSAFE                           │
│                   ↓           ↓                              │
│              Proceed      Block process                      │
└──────────────────────────┬──────────────────────────────────┘
                           ↓
┌─────────────────────────────────────────────────────────────┐
│                   SCHEDULER                                  │
│           ≤5 processes: Priority Scheduling                  │
│           >5 processes: Round Robin                          │
└──────────────────────────┬──────────────────────────────────┘
                           ↓
┌─────────────────────────────────────────────────────────────┐
│                   OUTPUT                                     │
│     Gantt Chart + Waiting Time + Turnaround Time            │
└─────────────────────────────────────────────────────────────┘
```

---

# COMMON VIVA QUESTIONS & ANSWERS

### Q1: "Why did you use semaphores instead of just mutex?"
**Answer:** Mutex only allows one thread. Semaphores count resources - we need to track BOTH empty slots AND filled slots separately.

### Q2: "What happens if buffer is full and producer tries to insert?"
**Answer:** Producer calls `empty_slots.acquire()`. Since counter is 0, it BLOCKS (sleeps) until consumer removes an item.

### Q3: "Explain your scheduler selection rule."
**Answer:** For ≤5 processes, Priority Scheduling ensures high-priority tasks finish first. For >5, Round Robin prevents starvation by giving everyone fair CPU time.

### Q4: "What is the difference between preemptive and non-preemptive?"
**Answer:** Non-preemptive: process runs until completion. Preemptive: process can be interrupted (like in Round Robin when quantum expires).

### Q5: "How does Banker's Algorithm prevent deadlock?"
**Answer:** Before allocating resources, it simulates the allocation and checks if all processes can still complete. If not possible, it blocks the request.

### Q6: "What are the four conditions for deadlock?"
**Answer:**
1. Mutual Exclusion - resources can't be shared
2. Hold and Wait - process holds resources while waiting for more
3. No Preemption - resources can't be forcibly taken
4. Circular Wait - processes form a circular chain waiting for each other

### Q7: "Show me the Need matrix calculation."
**Answer:** Need = Maximum - Allocation. For each process and each resource type, subtract what it has from what it may need.

---

# DEMONSTRATION SCRIPT

When asked to demo, follow these steps:

1. **Run the program:** `./os_simulator`

2. **Add 3 processes (Option 2):**
   - Shows Priority Scheduling will be used

3. **Display System State (Option 3):**
   - Shows process table
   - Shows Banker's matrices
   - Shows selected scheduler

4. **Run Simulation (Option 1 → 1):**
   - Shows Gantt Chart
   - Shows statistics

5. **Add 3 more processes** (now 6 total)
   - Run again → Now uses Round Robin

6. **Run Producer-Consumer Demo (Option 1 → 2):**
   - Shows threads producing/consuming
   - Shows synchronization in action

---

# QUICK REFERENCE CARD

| Term | Meaning |
|------|---------|
| PCB | Process Control Block |
| Burst Time | CPU time needed |
| Quantum | Time slice in Round Robin |
| Semaphore | Counter for resource access |
| Mutex | Lock for mutual exclusion |
| Safe State | All processes can complete |
| Starvation | Process never gets CPU |
| Preemption | Interrupting a running process |

---

**Good luck with your VIVA! 🎯**
