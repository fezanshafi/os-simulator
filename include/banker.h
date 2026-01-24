/*
 * =============================================================================
 * BANKER.H - Banker's Algorithm for Deadlock Prevention
 * =============================================================================
 * 
 * This header implements the Banker's Algorithm to ensure the system never
 * enters an unsafe state. It prevents deadlock by checking resource allocation
 * safety before granting requests.
 * 
 * DATA STRUCTURES:
 *   - Available[m]:      Free instances of each resource type
 *   - Maximum[n][m]:     Maximum demand of each process
 *   - Allocation[n][m]:  Currently allocated to each process
 *   - Need[n][m]:        Remaining needs (Maximum - Allocation)
 * 
 * SAFETY ALGORITHM:
 *   1. Initialize Work = Available, Finish[i] = false
 *   2. Find process i where Finish[i] == false AND Need[i] <= Work
 *   3. If found: Work = Work + Allocation[i], Finish[i] = true, goto 2
 *   4. If all Finish[i] == true: SAFE, else: UNSAFE
 * 
 * RESOURCE REQUEST ALGORITHM:
 *   1. Check Request <= Need (not exceeding maximum claim)
 *   2. Check Request <= Available (resources are free)
 *   3. Pretend to allocate and run Safety Algorithm
 *   4. If safe: grant; else: rollback and block process
 * 
 * Part of: PART C - Resource Management & Deadlock Prevention (30%)
 * =============================================================================
 */

#ifndef BANKER_H
#define BANKER_H

#include <vector>
#include <iostream>
#include <iomanip>
#include "process.h"

class BankerAlgorithm {
private:
    int num_processes;
    int num_resources;
    std::vector<int> available;
    std::vector<std::vector<int>> maximum;
    std::vector<std::vector<int>> allocation;
    std::vector<std::vector<int>> need;
    std::vector<bool> finished;
    std::vector<int> safe_sequence;
    std::vector<int> blocked_processes;
    
public:
    BankerAlgorithm(int resources) : num_processes(0), num_resources(resources) {
        available.resize(resources, 0);
    }
    
    // Initialize available resources
    void setAvailable(const std::vector<int>& avail) {
        available = avail;
    }
    
    // Add a new process with its maximum needs and current allocation
    void addProcess(int pid, const std::vector<int>& max_need, const std::vector<int>& current_alloc) {
        num_processes++;
        
        // Ensure vectors are sized properly
        maximum.resize(num_processes);
        allocation.resize(num_processes);
        need.resize(num_processes);
        finished.resize(num_processes, false);
        
        int idx = num_processes - 1;
        maximum[idx] = max_need;
        allocation[idx] = current_alloc;
        
        // Calculate need = max - allocation
        need[idx].resize(num_resources);
        for (int j = 0; j < num_resources; j++) {
            need[idx][j] = max_need[j] - current_alloc[j];
        }
    }
    
    // Check if the system is in a safe state
    bool isSafe() {
        safe_sequence.clear();
        blocked_processes.clear();
        
        std::vector<int> work = available;
        std::vector<bool> finish(num_processes, false);
        
        int completed = 0;
        while (completed < num_processes) {
            bool found = false;
            
            for (int i = 0; i < num_processes; i++) {
                if (!finish[i]) {
                    // Check if process i can be allocated
                    bool can_allocate = true;
                    for (int j = 0; j < num_resources; j++) {
                        if (need[i][j] > work[j]) {
                            can_allocate = false;
                            break;
                        }
                    }
                    
                    if (can_allocate) {
                        // Simulate allocation and release
                        for (int j = 0; j < num_resources; j++) {
                            work[j] += allocation[i][j];
                        }
                        finish[i] = true;
                        safe_sequence.push_back(i);
                        completed++;
                        found = true;
                    }
                }
            }
            
            if (!found) {
                // No process could be allocated - not safe
                for (int i = 0; i < num_processes; i++) {
                    if (!finish[i]) {
                        blocked_processes.push_back(i);
                    }
                }
                return false;
            }
        }
        
        return true;
    }
    
    // Try to grant resources to a process
    bool requestResources(int pid, const std::vector<int>& request) {
        if (pid >= num_processes) {
            std::cout << "Error: Invalid process ID" << std::endl;
            return false;
        }
        
        // Check if request <= need
        for (int j = 0; j < num_resources; j++) {
            if (request[j] > need[pid][j]) {
                std::cout << "Error: Process exceeded maximum claim" << std::endl;
                return false;
            }
        }
        
        // Check if request <= available
        for (int j = 0; j < num_resources; j++) {
            if (request[j] > available[j]) {
                std::cout << "Resources not available. Process P" << pid << " must wait." << std::endl;
                return false;
            }
        }
        
        // Try to allocate (pretend)
        std::vector<int> old_available = available;
        std::vector<int> old_allocation = allocation[pid];
        std::vector<int> old_need = need[pid];
        
        for (int j = 0; j < num_resources; j++) {
            available[j] -= request[j];
            allocation[pid][j] += request[j];
            need[pid][j] -= request[j];
        }
        
        // Check if resulting state is safe
        if (isSafe()) {
            std::cout << "Request granted to P" << pid << ". System remains in safe state." << std::endl;
            return true;
        } else {
            // Rollback
            available = old_available;
            allocation[pid] = old_allocation;
            need[pid] = old_need;
            std::cout << "Request denied to P" << pid << ". Would result in unsafe state." << std::endl;
            return false;
        }
    }
    
    // Release resources when process completes
    void releaseResources(int pid) {
        if (pid >= num_processes) return;
        
        for (int j = 0; j < num_resources; j++) {
            available[j] += allocation[pid][j];
            allocation[pid][j] = 0;
            need[pid][j] = maximum[pid][j];
        }
    }
    
    // Get the safe sequence
    std::vector<int> getSafeSequence() const { return safe_sequence; }
    
    // Get blocked processes
    std::vector<int> getBlockedProcesses() const { return blocked_processes; }
    
    // Display current state
    void displayState() {
        std::cout << "\n=== BANKER'S ALGORITHM STATE ===" << std::endl;
        
        std::cout << "\nAvailable Resources: ";
        for (int j = 0; j < num_resources; j++) {
            std::cout << "R" << j << "=" << available[j] << " ";
        }
        std::cout << std::endl;
        
        std::cout << "\n" << std::left << std::setw(6) << "PID";
        std::cout << std::setw(20) << "Maximum";
        std::cout << std::setw(20) << "Allocation";
        std::cout << std::setw(20) << "Need" << std::endl;
        std::cout << std::string(66, '-') << std::endl;
        
        for (int i = 0; i < num_processes; i++) {
            std::cout << std::left << std::setw(6) << ("P" + std::to_string(i));
            
            // Maximum
            std::string max_str = "";
            for (int j = 0; j < num_resources; j++) {
                max_str += std::to_string(maximum[i][j]) + " ";
            }
            std::cout << std::setw(20) << max_str;
            
            // Allocation
            std::string alloc_str = "";
            for (int j = 0; j < num_resources; j++) {
                alloc_str += std::to_string(allocation[i][j]) + " ";
            }
            std::cout << std::setw(20) << alloc_str;
            
            // Need
            std::string need_str = "";
            for (int j = 0; j < num_resources; j++) {
                need_str += std::to_string(need[i][j]) + " ";
            }
            std::cout << std::setw(20) << need_str << std::endl;
        }
        
        // Check and display safety
        std::cout << "\n--- Safety Check ---" << std::endl;
        if (isSafe()) {
            std::cout << "System is in SAFE state." << std::endl;
            std::cout << "Safe Sequence: ";
            for (size_t i = 0; i < safe_sequence.size(); i++) {
                std::cout << "P" << safe_sequence[i];
                if (i < safe_sequence.size() - 1) std::cout << " -> ";
            }
            std::cout << std::endl;
        } else {
            std::cout << "System is in UNSAFE state!" << std::endl;
            std::cout << "Blocked Processes: ";
            for (int pid : blocked_processes) {
                std::cout << "P" << pid << " ";
            }
            std::cout << std::endl;
        }
    }
    
    // Initialize with predefined state for testing
    void initializeTestState() {
        // 3 resource types: A, B, C
        num_resources = 3;
        available = {3, 3, 2};
        
        // Add 5 processes with their maximum needs and current allocations
        // Process 0
        addProcess(0, {7, 5, 3}, {0, 1, 0});
        // Process 1
        addProcess(1, {3, 2, 2}, {2, 0, 0});
        // Process 2
        addProcess(2, {9, 0, 2}, {3, 0, 2});
        // Process 3
        addProcess(3, {2, 2, 2}, {2, 1, 1});
        // Process 4
        addProcess(4, {4, 3, 3}, {0, 0, 2});
    }
    
    int getNumProcesses() const { return num_processes; }
    int getNumResources() const { return num_resources; }
};

#endif // BANKER_H
