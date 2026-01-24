#ifndef CONSUMER_H
#define CONSUMER_H

#include <thread>
#include <atomic>
#include <vector>
#include "buffer.h"
#include "process.h"

class Consumer {
private:
    int consumer_id;
    BoundedBuffer* buffer;
    std::vector<Process>* consumed_processes;
    std::mutex* consumed_mutex;
    std::thread worker;
    std::atomic<bool> running;
    int expected_processes;
    
    void consume() {
        int consumed_count = 0;
        
        while (running && consumed_count < expected_processes) {
            Process p;
            if (buffer->remove(p)) {
                std::cout << "[Consumer " << consumer_id << "] Fetched process P" << p.pid 
                          << " for scheduling" << std::endl;
                
                {
                    std::lock_guard<std::mutex> lock(*consumed_mutex);
                    consumed_processes->push_back(p);
                }
                consumed_count++;
            } else if (buffer->isShutdown()) {
                break;
            }
        }
        
        std::cout << "[Consumer " << consumer_id << "] Finished consuming. Total: " 
                  << consumed_count << " processes." << std::endl;
    }
    
public:
    Consumer(int id, BoundedBuffer* buf, std::vector<Process>* consumed, 
             std::mutex* mtx, int expected)
        : consumer_id(id), buffer(buf), consumed_processes(consumed), 
          consumed_mutex(mtx), running(false), expected_processes(expected) {}
    
    void start() {
        running = true;
        worker = std::thread(&Consumer::consume, this);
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

#endif // CONSUMER_H
