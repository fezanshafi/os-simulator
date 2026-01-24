#ifndef ROUND_ROBIN_SCHEDULER_H
#define ROUND_ROBIN_SCHEDULER_H

#include "scheduler.h"
#include <queue>

class RoundRobinScheduler : public Scheduler {
private:
    int time_quantum;
    
public:
    RoundRobinScheduler(int quantum = 2) : time_quantum(quantum) {}
    
    void setTimeQuantum(int quantum) { time_quantum = quantum; }
    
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
        
        // Sort by arrival time initially
        std::vector<int> indices(n);
        for (int i = 0; i < n; i++) indices[i] = i;
        std::sort(indices.begin(), indices.end(), [&processes](int a, int b) {
            return processes[a].arrival_time < processes[b].arrival_time;
        });
        
        std::cout << "\n[Round Robin Scheduling - Preemptive]" << std::endl;
        std::cout << "Time Quantum: " << time_quantum << std::endl;
        std::cout << "Scheduler selected because ready queue has > 5 processes" << std::endl;
        
        std::queue<int> ready_queue;
        std::vector<bool> in_queue(n, false);
        int next_arrival_idx = 0;
        
        // Add first arriving processes
        while (next_arrival_idx < n && 
               processes[indices[next_arrival_idx]].arrival_time <= current_time) {
            ready_queue.push(indices[next_arrival_idx]);
            in_queue[indices[next_arrival_idx]] = true;
            next_arrival_idx++;
        }
        
        while (completed_count < n) {
            if (ready_queue.empty()) {
                // Jump to next arrival
                if (next_arrival_idx < n) {
                    current_time = processes[indices[next_arrival_idx]].arrival_time;
                    while (next_arrival_idx < n && 
                           processes[indices[next_arrival_idx]].arrival_time <= current_time) {
                        ready_queue.push(indices[next_arrival_idx]);
                        in_queue[indices[next_arrival_idx]] = true;
                        next_arrival_idx++;
                    }
                }
                continue;
            }
            
            int idx = ready_queue.front();
            ready_queue.pop();
            in_queue[idx] = false;
            
            Process& p = processes[idx];
            
            // Record start time if first execution
            if (!p.started) {
                p.start_time = current_time;
                p.started = true;
            }
            
            // Execute for time quantum or remaining time, whichever is less
            int exec_time = std::min(time_quantum, p.remaining_time);
            int start = current_time;
            current_time += exec_time;
            p.remaining_time -= exec_time;
            
            // Add to Gantt chart
            gantt_chart.push_back(GanttEntry(p.pid, start, current_time));
            
            // Add newly arrived processes to queue
            while (next_arrival_idx < n && 
                   processes[indices[next_arrival_idx]].arrival_time <= current_time) {
                ready_queue.push(indices[next_arrival_idx]);
                in_queue[indices[next_arrival_idx]] = true;
                next_arrival_idx++;
            }
            
            // Check if process completed
            if (p.remaining_time == 0) {
                p.completion_time = current_time;
                p.turnaround_time = p.completion_time - p.arrival_time;
                p.waiting_time = p.turnaround_time - p.burst_time;
                p.completed = true;
                completed_count++;
                completed_processes.push_back(p);
            } else {
                // Re-add to queue
                ready_queue.push(idx);
                in_queue[idx] = true;
            }
        }
    }
};

#endif // ROUND_ROBIN_SCHEDULER_H
