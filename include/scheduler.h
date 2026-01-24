/*
 * =============================================================================
 * SCHEDULER.H - Base Scheduler Class with Gantt Chart Display
 * =============================================================================
 * 
 * This header defines the base Scheduler class that provides:
 *   - Gantt Chart: Text-based visualization of process execution timeline
 *   - Statistics: Waiting time, turnaround time, and averages
 * 
 * SCHEDULING SELECTION RULE (as per CCP requirements):
 *   - <= 5 ready processes: Priority Scheduling (Non-preemptive)
 *   - > 5 ready processes:  Round Robin (Preemptive, Time Quantum = 2)
 * 
 * STATISTICS CALCULATED:
 *   - Waiting Time = Turnaround Time - Burst Time
 *   - Turnaround Time = Completion Time - Arrival Time
 *   - Average Waiting Time = Sum(Waiting Times) / Number of Processes
 * 
 * Part of: PART A - Process & Scheduler Module (40%)
 * =============================================================================
 */

#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <vector>
#include <string>
#include <iostream>
#include <iomanip>
#include "process.h"

// Structure to track Gantt chart entries
struct GanttEntry {
    int pid;
    int start_time;
    int end_time;
    
    GanttEntry(int p, int s, int e) : pid(p), start_time(s), end_time(e) {}
};

// Base Scheduler class
class Scheduler {
protected:
    std::vector<GanttEntry> gantt_chart;
    std::vector<Process> completed_processes;
    
public:
    virtual ~Scheduler() = default;
    
    // Pure virtual method - each scheduler implements its own logic
    virtual void schedule(std::vector<Process>& processes) = 0;
    
    // Print the Gantt chart
    void printGanttChart() {
        std::cout << "\n=== GANTT CHART ===" << std::endl;
        
        // Top border
        std::cout << "+";
        for (const auto& entry : gantt_chart) {
            int width = (entry.end_time - entry.start_time) * 3;
            if (width < 5) width = 5;
            for (int i = 0; i < width; i++) std::cout << "-";
            std::cout << "+";
        }
        std::cout << std::endl;
        
        // Process IDs
        std::cout << "|";
        for (const auto& entry : gantt_chart) {
            int width = (entry.end_time - entry.start_time) * 3;
            if (width < 5) width = 5;
            std::cout << std::setw(width/2) << "P" << entry.pid 
                      << std::setw(width - width/2 - 1) << "|";
        }
        std::cout << std::endl;
        
        // Bottom border
        std::cout << "+";
        for (const auto& entry : gantt_chart) {
            int width = (entry.end_time - entry.start_time) * 3;
            if (width < 5) width = 5;
            for (int i = 0; i < width; i++) std::cout << "-";
            std::cout << "+";
        }
        std::cout << std::endl;
        
        // Time markers
        if (!gantt_chart.empty()) {
            std::cout << gantt_chart[0].start_time;
            for (const auto& entry : gantt_chart) {
                int width = (entry.end_time - entry.start_time) * 3;
                if (width < 5) width = 5;
                std::cout << std::setw(width + 1) << entry.end_time;
            }
            std::cout << std::endl;
        }
    }
    
    // Print statistics
    void printStats() {
        std::cout << "\n=== PROCESS STATISTICS ===" << std::endl;
        std::cout << std::left << std::setw(6) << "PID" 
                  << std::setw(10) << "Arrival"
                  << std::setw(8) << "Burst"
                  << std::setw(10) << "Priority"
                  << std::setw(10) << "Waiting"
                  << std::setw(12) << "Turnaround" << std::endl;
        std::cout << std::string(56, '-') << std::endl;
        
        double total_waiting = 0;
        double total_turnaround = 0;
        
        for (const auto& p : completed_processes) {
            std::cout << std::left << std::setw(6) << p.pid
                      << std::setw(10) << p.arrival_time
                      << std::setw(8) << p.burst_time
                      << std::setw(10) << p.priority
                      << std::setw(10) << p.waiting_time
                      << std::setw(12) << p.turnaround_time << std::endl;
            total_waiting += p.waiting_time;
            total_turnaround += p.turnaround_time;
        }
        
        int n = completed_processes.size();
        if (n > 0) {
            std::cout << std::string(56, '-') << std::endl;
            std::cout << "Average Waiting Time: " << std::fixed << std::setprecision(2) 
                      << (total_waiting / n) << std::endl;
            std::cout << "Average Turnaround Time: " << std::fixed << std::setprecision(2)
                      << (total_turnaround / n) << std::endl;
        }
    }
    
    // Get completed processes
    std::vector<Process>& getCompletedProcesses() { return completed_processes; }
    
    // Clear for reuse
    void clear() {
        gantt_chart.clear();
        completed_processes.clear();
    }
};

#endif // SCHEDULER_H
