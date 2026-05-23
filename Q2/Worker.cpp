#include "Worker.hpp"
#include "Logger.hpp"
#include "Random.hpp"
#include "Config.hpp"

Worker::Worker(int id, WorkerType type, Storehouse& store, std::atomic<bool>& run_flag)
    : id(id), type(type), storehouse(store), running(run_flag) {
    last_meal_time = std::chrono::steady_clock::now();		// Initializes last_meal_time to current time
}

void Worker::start() {
    thread_obj = std::thread(&Worker::life_cycle, this);
}

void Worker::join() {
    if (thread_obj.joinable()) thread_obj.join();
}

bool Worker::is_starving() const {
    // TODO: Lock status_mutex, check if current time - last_meal_time > STARVATION_THRESHOLD and return status
    //       Hint: Refer to the constructor above to see how to obtain the current time
    std::lock_guard<std::mutex> lock(status_mutex);
    auto elapsed = std::chrono::steady_clock::now() - last_meal_time;
    return elapsed > Config::STARVATION_THRESHOLD;
}

void Worker::life_cycle() {
    while (running) {
        // TODO: Sleep for a random duration between 200-500ms to simulate rest

        // TODO: Attempt to acquire resources based on worker type using the methods in Storehouse.cpp

        // TODO: If acquisition successful, update last_meal_time, perform work (sleep for 50/150/300ms), 
        // record task completion, and release resources

        // sleep 200-500
        std::this_thread::sleep_for(std::chrono::milliseconds(Random::get(200, 500)));

        if (!running) break;

        if (type == WorkerType::GATHERER) {
            bool ok = storehouse.acquire_gatherer();
            if (ok){
                std::lock_guard<std::mutex> lock(status_mutex); 
                last_meal_time = std::chrono::steady_clock::now();
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
                storehouse.record_task_completion();
                storehouse.release_gatherer();
            }
        } else if ( type == WorkerType::BUILDER) {
            int hammer_id = storehouse.acquire_builder();
            if (hammer_id >= 0) {
                std::lock_guard<std::mutex> lock(status_mutex); 
                last_meal_time = std::chrono::steady_clock::now();
                std::this_thread::sleep_for(std::chrono::milliseconds(150));
                storehouse.record_task_completion();
                storehouse.release_builder(hammer_id);
            }
        } else {
            auto [hammer_id, saw_id] = storehouse.acquire_guardian();
            if (hammer_id >= 0 && saw_id >= 0) {
                std::lock_guard<std::mutex> lock(status_mutex); 
                last_meal_time = std::chrono::steady_clock::now();
                std::this_thread::sleep_for(std::chrono::milliseconds(300));
                storehouse.record_task_completion();
                storehouse.release_guardian(hammer_id, saw_id);
            }
        }

    }


}
