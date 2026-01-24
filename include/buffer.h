/*
 * =============================================================================
 * BUFFER.H - Bounded Buffer with Semaphore Synchronization
 * =============================================================================
 * 
 * This header implements a thread-safe bounded buffer for the Producer-Consumer
 * pattern. Key synchronization mechanisms:
 * 
 * SEMAPHORES (No Busy Waiting):
 *   - empty_slots: Counts available buffer spaces (initialized to MAX_SIZE)
 *   - full_slots:  Counts items in buffer (initialized to 0)
 * 
 * MUTEX:
 *   - mtx: Ensures mutual exclusion when modifying the buffer
 * 
 * PRODUCER SEQUENCE:
 *   1. empty_slots.acquire()  - Wait for empty slot
 *   2. mtx.lock()             - Enter critical section
 *   3. buffer.push(item)      - Insert item
 *   4. mtx.unlock()           - Exit critical section
 *   5. full_slots.release()   - Signal item available
 * 
 * CONSUMER SEQUENCE:
 *   1. full_slots.acquire()   - Wait for item
 *   2. mtx.lock()             - Enter critical section
 *   3. item = buffer.pop()    - Remove item
 *   4. mtx.unlock()           - Exit critical section
 *   5. empty_slots.release()  - Signal slot freed
 * 
 * Part of: PART B - Producer-Consumer Module (30%)
 * =============================================================================
 */

#ifndef BUFFER_H
#define BUFFER_H

#include <queue>
#include <mutex>
#include <semaphore>
#include <iostream>
#include "process.h"

// Bounded buffer for producer-consumer pattern
class BoundedBuffer {
private:
    static const int MAX_SIZE = 10;
    std::queue<Process> buffer;
    std::mutex mtx;
    std::counting_semaphore<MAX_SIZE> empty_slots{MAX_SIZE};
    std::counting_semaphore<MAX_SIZE> full_slots{0};
    bool shutdown;
    
public:
    BoundedBuffer() : shutdown(false) {}
    
    // Producer calls this to insert a process
    bool insert(const Process& p) {
        if (shutdown) return false;
        
        // Wait for an empty slot (blocks if buffer full)
        empty_slots.acquire();
        
        if (shutdown) {
            empty_slots.release();
            return false;
        }
        
        {
            std::lock_guard<std::mutex> lock(mtx);
            buffer.push(p);
            std::cout << "[Buffer] Process P" << p.pid << " inserted. Buffer size: " 
                      << buffer.size() << "/" << MAX_SIZE << std::endl;
        }
        
        // Signal that a slot is now full
        full_slots.release();
        return true;
    }
    
    // Consumer calls this to remove a process
    bool remove(Process& p) {
        if (shutdown && isEmpty()) return false;
        
        // Wait for a full slot (blocks if buffer empty)
        full_slots.acquire();
        
        if (shutdown && buffer.empty()) {
            full_slots.release();
            return false;
        }
        
        {
            std::lock_guard<std::mutex> lock(mtx);
            if (buffer.empty()) {
                full_slots.release();
                return false;
            }
            p = buffer.front();
            buffer.pop();
            std::cout << "[Buffer] Process P" << p.pid << " removed. Buffer size: " 
                      << buffer.size() << "/" << MAX_SIZE << std::endl;
        }
        
        // Signal that a slot is now empty
        empty_slots.release();
        return true;
    }
    
    bool isEmpty() {
        std::lock_guard<std::mutex> lock(mtx);
        return buffer.empty();
    }
    
    int size() {
        std::lock_guard<std::mutex> lock(mtx);
        return buffer.size();
    }
    
    void stop() {
        shutdown = true;
        // Release semaphores to unblock waiting threads
        for (int i = 0; i < MAX_SIZE; i++) {
            full_slots.release();
            empty_slots.release();
        }
    }
    
    void reset() {
        shutdown = false;
        while (!buffer.empty()) buffer.pop();
    }
    
    bool isShutdown() const { return shutdown; }
};

#endif // BUFFER_H
