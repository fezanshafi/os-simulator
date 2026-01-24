#ifndef PRIORITY_SCHEDULER_H
#define PRIORITY_SCHEDULER_H

#include "scheduler.h"
#include <algorithm>

class PriorityScheduler : public Scheduler {
public:
    void schedule(std::vector<Process>& processes) override {
        if (processes.empty()) return;
        
        clear();
        int current_time = 0;
        int completed_count = 0;
        int n = processes.size();
        
        // Reset all processes
        for (auto& p : processes) {
            p.completed = false;
            p.started = false;
            p.remaining_time = p.burst_time;
        }
        
        std::cout << "\n[Priority Scheduling - Non-Preemptive]" << std::endl;
        std::cout << "Scheduler selected because ready queue has <= 5 processes" << std::endl;
        
        while (completed_count < n) {
            // Find the highest priority process that has arrived and not completed
            int best_idx = -1;
            int best_priority = INT_MAX;
            
            for (int i = 0; i < n; i++) {
                if (!processes[i].completed && 
                    processes[i].arrival_time <= current_time) {
                    if (processes[i].priority < best_priority) {
                        best_priority = processes[i].priority;
                        best_idx = i;
                    }
                }
            }
            
            if (best_idx == -1) {
                // No process available, jump to next arrival
                int next_arrival = INT_MAX;
                for (int i = 0; i < n; i++) {
                    if (!processes[i].completed && processes[i].arrival_time < next_arrival) {
                        next_arrival = processes[i].arrival_time;
                    }
                }
                current_time = next_arrival;
                continue;
            }
            
            Process& p = processes[best_idx];
            
            // Record start time
            if (!p.started) {
                p.start_time = current_time;
                p.started = true;
            }
            
            // Execute the process completely (non-preemptive)
            int start = current_time;
            current_time += p.burst_time;
            p.completion_time = current_time;
            p.turnaround_time = p.completion_time - p.arrival_time;
            p.waiting_time = p.turnaround_time - p.burst_time;
            p.completed = true;
            p.remaining_time = 0;
            completed_count++;
            
            // Add to Gantt chart
            gantt_chart.push_back(GanttEntry(p.pid, start, current_time));
            completed_processes.push_back(p);
        }
    }
};

#endif // PRIORITY_SCHEDULER_H
