/*
 * =============================================================================
 * PROCESS.H - Process Control Block (PCB) Structure
 * =============================================================================
 * 
 * This header defines the Process structure that represents a process in the
 * Mini OS Simulator. Each process contains:
 *   - Identification: PID
 *   - Timing: Arrival time, burst time, completion time
 *   - Scheduling: Priority value, remaining time (for Round Robin)
 *   - Resources: Resource requirement vector (for Banker's Algorithm)
 *   - Statistics: Waiting time, turnaround time
 * 
 * Part of: PART A - Process & Scheduler Module (40%)
 * =============================================================================
 */

#ifndef PROCESS_H
#define PROCESS_H

#include <vector>
#include <string>

struct Process {
    int pid;                          // Process ID
    int arrival_time;                 // When process arrives
    int burst_time;                   // Total CPU time needed
    int priority;                     // Lower number = higher priority
    std::vector<int> resource_needs;  // Resource requirement vector
    
    // Runtime tracking
    int remaining_time;               // For Round Robin
    int waiting_time;                 // Time spent waiting
    int turnaround_time;              // Total time from arrival to completion
    int start_time;                   // When process first gets CPU
    int completion_time;              // When process finishes
    bool started;                     // Has this process started execution?
    bool completed;                   // Is this process finished?
    
    // Constructor
    Process(int id, int arrival, int burst, int prio, std::vector<int> resources)
        : pid(id), arrival_time(arrival), burst_time(burst), priority(prio),
          resource_needs(resources), remaining_time(burst), waiting_time(0),
          turnaround_time(0), start_time(-1), completion_time(0),
          started(false), completed(false) {}
    
    // Default constructor
    Process() : pid(0), arrival_time(0), burst_time(0), priority(0),
                remaining_time(0), waiting_time(0), turnaround_time(0),
                start_time(-1), completion_time(0), started(false), completed(false) {}
};

#endif // PROCESS_H
