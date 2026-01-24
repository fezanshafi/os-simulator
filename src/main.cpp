/*
 * Mini OS Simulator
 * Operating Systems Lab - CCP Project
 * 
 * This simulator demonstrates:
 * - CPU Scheduling (Priority & Round Robin)
 * - Producer-Consumer Pattern with Semaphores
 * - Deadlock Prevention using Banker's Algorithm
 */

#include <iostream>
#include <vector>
#include <atomic>
#include <thread>
#include <chrono>
#include <climits>
#include "process.h"
#include "scheduler.h"
#include "priority_scheduler.h"
#include "round_robin_scheduler.h"
#include "buffer.h"
#include "producer.h"
#include "consumer.h"
#include "banker.h"

// Global system state
std::vector<Process> manual_processes;
std::vector<Process> ready_queue;
std::mutex ready_queue_mutex;
BankerAlgorithm banker(3);  // 3 resource types
BoundedBuffer shared_buffer;
std::atomic<int> process_counter{0};

// Function prototypes
void displayMenu();
void startSimulation();
void addProcessManually();
void displaySystemState();
void runScheduler(std::vector<Process>& processes);
void runProducerConsumerDemo();

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "    MINI OS SIMULATOR" << std::endl;
    std::cout << "    Operating Systems Lab CCP" << std::endl;
    std::cout << "========================================" << std::endl;
    
    // Initialize Banker's Algorithm with some available resources
    banker.setAvailable({10, 5, 7});
    
    int choice;
    do {
        displayMenu();
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        
        switch (choice) {
            case 1:
                startSimulation();
                break;
            case 2:
                addProcessManually();
                break;
            case 3:
                displaySystemState();
                break;
            case 4:
                std::cout << "\nExiting Mini OS Simulator. Goodbye!\n" << std::endl;
                break;
            default:
                std::cout << "\nInvalid choice. Please try again.\n" << std::endl;
        }
    } while (choice != 4);
    
    return 0;
}

void displayMenu() {
    std::cout << "\n=== MAIN MENU ===" << std::endl;
    std::cout << "1. Start Simulation" << std::endl;
    std::cout << "2. Add Process Manually" << std::endl;
    std::cout << "3. Display System State" << std::endl;
    std::cout << "4. Exit" << std::endl;
}

void startSimulation() {
    int sim_choice;
    std::cout << "\n=== SIMULATION OPTIONS ===" << std::endl;
    std::cout << "1. Run Scheduler Only (with manual processes)" << std::endl;
    std::cout << "2. Run Producer-Consumer Demo" << std::endl;
    std::cout << "3. Run Full Integration (Producer-Consumer + Scheduler)" << std::endl;
    std::cout << "Enter choice: ";
    std::cin >> sim_choice;
    
    switch (sim_choice) {
        case 1: {
            if (manual_processes.empty()) {
                std::cout << "\nNo manual processes added. Adding sample processes..." << std::endl;
                // Add sample processes
                manual_processes.push_back(Process(0, 0, 5, 2, {1, 0, 0}));
                manual_processes.push_back(Process(1, 1, 3, 1, {0, 1, 0}));
                manual_processes.push_back(Process(2, 2, 8, 3, {1, 1, 1}));
                manual_processes.push_back(Process(3, 3, 6, 4, {0, 0, 1}));
            }
            runScheduler(manual_processes);
            break;
        }
        case 2:
            runProducerConsumerDemo();
            break;
        case 3: {
            std::cout << "\n=== FULL INTEGRATION SIMULATION ===" << std::endl;
            std::cout << "Starting producers and consumer..." << std::endl;
            
            shared_buffer.reset();
            ready_queue.clear();
            
            // Create producers and consumer
            int processes_per_producer = 3;
            Producer producer1(1, &shared_buffer, &process_counter, 3, processes_per_producer);
            Producer producer2(2, &shared_buffer, &process_counter, 3, processes_per_producer);
            Consumer consumer1(1, &shared_buffer, &ready_queue, &ready_queue_mutex, 
                             processes_per_producer * 2);
            
            // Start threads
            producer1.start();
            producer2.start();
            consumer1.start();
            
            // Wait for completion
            producer1.join();
            producer2.join();
            
            // Give consumer time to consume remaining items
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
            shared_buffer.stop();
            consumer1.join();
            
            std::cout << "\n--- Producer-Consumer phase complete ---" << std::endl;
            std::cout << "Processes in ready queue: " << ready_queue.size() << std::endl;
            
            // Assign arrival times based on order
            for (size_t i = 0; i < ready_queue.size(); i++) {
                ready_queue[i].arrival_time = i;
            }
            
            // Check with Banker's Algorithm before scheduling
            std::cout << "\n--- Banker's Algorithm Check ---" << std::endl;
            for (auto& p : ready_queue) {
                banker.addProcess(p.pid, p.resource_needs, {0, 0, 0});
            }
            
            if (banker.isSafe()) {
                std::cout << "System is SAFE. Proceeding with scheduling..." << std::endl;
                std::vector<int> safe_seq = banker.getSafeSequence();
                std::cout << "Safe sequence: ";
                for (size_t i = 0; i < safe_seq.size(); i++) {
                    std::cout << "P" << safe_seq[i];
                    if (i < safe_seq.size() - 1) std::cout << " -> ";
                }
                std::cout << std::endl;
            } else {
                std::cout << "Warning: System may enter UNSAFE state!" << std::endl;
                std::cout << "Blocked processes: ";
                for (int pid : banker.getBlockedProcesses()) {
                    std::cout << "P" << pid << " ";
                }
                std::cout << std::endl;
            }
            
            // Run scheduler
            runScheduler(ready_queue);
            break;
        }
        default:
            std::cout << "Invalid choice." << std::endl;
    }
}

void addProcessManually() {
    std::cout << "\n=== ADD PROCESS MANUALLY ===" << std::endl;
    
    int pid = process_counter++;
    int arrival, burst, priority;
    
    std::cout << "Process ID: P" << pid << " (auto-assigned)" << std::endl;
    
    std::cout << "Enter Arrival Time: ";
    std::cin >> arrival;
    
    std::cout << "Enter CPU Burst Time: ";
    std::cin >> burst;
    
    std::cout << "Enter Priority (lower = higher priority): ";
    std::cin >> priority;
    
    std::vector<int> resources(3);
    std::cout << "Enter Resource Requirements (3 values, space-separated): ";
    std::cin >> resources[0] >> resources[1] >> resources[2];
    
    Process p(pid, arrival, burst, priority, resources);
    manual_processes.push_back(p);
    
    // Add to Banker's Algorithm tracking
    banker.addProcess(pid, resources, {0, 0, 0});
    
    std::cout << "\nProcess P" << pid << " added successfully!" << std::endl;
    std::cout << "Current processes in queue: " << manual_processes.size() << std::endl;
}

void displaySystemState() {
    std::cout << "\n=== SYSTEM STATE ===" << std::endl;
    
    std::cout << "\n--- Manual Processes ---" << std::endl;
    if (manual_processes.empty()) {
        std::cout << "No manual processes added yet." << std::endl;
    } else {
        std::cout << std::left;
        std::cout << std::setw(6) << "PID" 
                  << std::setw(10) << "Arrival"
                  << std::setw(8) << "Burst"
                  << std::setw(10) << "Priority"
                  << "Resources" << std::endl;
        std::cout << std::string(50, '-') << std::endl;
        
        for (const auto& p : manual_processes) {
            std::cout << std::setw(6) << ("P" + std::to_string(p.pid))
                      << std::setw(10) << p.arrival_time
                      << std::setw(8) << p.burst_time
                      << std::setw(10) << p.priority;
            std::cout << "[";
            for (size_t i = 0; i < p.resource_needs.size(); i++) {
                std::cout << p.resource_needs[i];
                if (i < p.resource_needs.size() - 1) std::cout << ",";
            }
            std::cout << "]" << std::endl;
        }
    }
    
    std::cout << "\n--- Scheduler Selection Rule ---" << std::endl;
    std::cout << "Processes <= 5: Priority Scheduling (Non-preemptive)" << std::endl;
    std::cout << "Processes > 5:  Round Robin (Preemptive, Quantum=2)" << std::endl;
    std::cout << "Current count: " << manual_processes.size() << " processes" << std::endl;
    std::cout << "Selected scheduler: ";
    if (manual_processes.size() <= 5) {
        std::cout << "Priority Scheduling" << std::endl;
    } else {
        std::cout << "Round Robin" << std::endl;
    }
    
    // Display Banker's Algorithm state
    banker.displayState();
}

void runScheduler(std::vector<Process>& processes) {
    if (processes.empty()) {
        std::cout << "\nNo processes to schedule!" << std::endl;
        return;
    }
    
    std::cout << "\n=== RUNNING SCHEDULER ===" << std::endl;
    std::cout << "Total processes: " << processes.size() << std::endl;
    
    // Dynamic scheduler selection based on process count
    if (processes.size() <= 5) {
        std::cout << "Selection: Priority Scheduling (<=5 processes)" << std::endl;
        PriorityScheduler scheduler;
        scheduler.schedule(processes);
        scheduler.printGanttChart();
        scheduler.printStats();
    } else {
        std::cout << "Selection: Round Robin (>5 processes)" << std::endl;
        RoundRobinScheduler scheduler(2);  // Time quantum = 2
        scheduler.schedule(processes);
        scheduler.printGanttChart();
        scheduler.printStats();
    }
}

void runProducerConsumerDemo() {
    std::cout << "\n=== PRODUCER-CONSUMER DEMO ===" << std::endl;
    std::cout << "Configuration:" << std::endl;
    std::cout << "  - 2 Producer threads" << std::endl;
    std::cout << "  - 1 Consumer thread" << std::endl;
    std::cout << "  - Bounded buffer size: 10" << std::endl;
    std::cout << "  - Using semaphores for synchronization" << std::endl;
    std::cout << "\nStarting demo...\n" << std::endl;
    
    shared_buffer.reset();
    std::vector<Process> consumed;
    std::mutex consumed_mutex;
    
    int processes_per_producer = 3;
    
    Producer producer1(1, &shared_buffer, &process_counter, 3, processes_per_producer);
    Producer producer2(2, &shared_buffer, &process_counter, 3, processes_per_producer);
    Consumer consumer1(1, &shared_buffer, &consumed, &consumed_mutex, 
                      processes_per_producer * 2);
    
    producer1.start();
    producer2.start();
    consumer1.start();
    
    producer1.join();
    producer2.join();
    
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    shared_buffer.stop();
    consumer1.join();
    
    std::cout << "\n--- Demo Complete ---" << std::endl;
    std::cout << "Total processes produced and consumed: " << consumed.size() << std::endl;
    std::cout << "\nConsumed processes:" << std::endl;
    for (const auto& p : consumed) {
        std::cout << "  P" << p.pid << " (Burst: " << p.burst_time 
                  << ", Priority: " << p.priority << ")" << std::endl;
    }
}
