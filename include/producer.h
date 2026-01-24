#ifndef PRODUCER_H
#define PRODUCER_H

#include <thread>
#include <chrono>
#include <random>
#include <atomic>
#include "buffer.h"
#include "process.h"

class Producer {
private:
    int producer_id;
    BoundedBuffer* buffer;
    std::atomic<int>* process_counter;
    int num_resources;
    int processes_to_produce;
    std::thread worker;
    bool running;
    
    void produce() {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> burst_dist(1, 10);
        std::uniform_int_distribution<> priority_dist(1, 5);
        std::uniform_int_distribution<> resource_dist(0, 3);
        std::uniform_int_distribution<> delay_dist(100, 500);
        
        for (int i = 0; i < processes_to_produce && running; i++) {
            // Simulate delay before producing next process
            std::this_thread::sleep_for(std::chrono::milliseconds(delay_dist(gen)));
            
            if (!running || buffer->isShutdown()) break;
            
            // Generate a new process
            int pid = (*process_counter)++;
            int arrival = 0; // Will be set based on system time
            int burst = burst_dist(gen);
            int priority = priority_dist(gen);
            
            std::vector<int> resources;
            for (int r = 0; r < num_resources; r++) {
                resources.push_back(resource_dist(gen));
            }
            
            Process p(pid, arrival, burst, priority, resources);
            
            std::cout << "[Producer " << producer_id << "] Created process P" << pid 
                      << " (Burst: " << burst << ", Priority: " << priority << ")" << std::endl;
            
            if (!buffer->insert(p)) {
                std::cout << "[Producer " << producer_id << "] Buffer shutdown, stopping." << std::endl;
                break;
            }
        }
        
        std::cout << "[Producer " << producer_id << "] Finished producing." << std::endl;
    }
    
public:
    Producer(int id, BoundedBuffer* buf, std::atomic<int>* counter, int num_res, int num_processes)
        : producer_id(id), buffer(buf), process_counter(counter), 
          num_resources(num_res), processes_to_produce(num_processes), running(false) {}
    
    void start() {
        running = true;
        worker = std::thread(&Producer::produce, this);
    }
    
    void stop() {
        running = false;
        if (worker.joinable()) {
            worker.join();
        }
    }
    
    void join() {
        if (worker.joinable()) {
            worker.join();
        }
    }
    
    bool isRunning() const { return running; }
};

#endif // PRODUCER_H
