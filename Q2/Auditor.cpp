#include "Auditor.hpp"
#include "Logger.hpp"
#include "Config.hpp"
#include <sstream>

Auditor::Auditor(Storehouse &store, std::vector<std::unique_ptr<Worker>> &w, std::atomic<bool> &r)
    : storehouse(store), workers(w), running(r) {}

void Auditor::start() {
    thread_obj = std::thread(&Auditor::audit_loop, this);
}

void Auditor::join() {
    if (thread_obj.joinable())
        thread_obj.join();
}

void Auditor::audit_loop() {
    while (running) {
        // TODO: Sleep for Config::AUDITOR_RATE, then check the running flag and break if simulation has ended
        std::this_thread::sleep_for(Config::AUDITOR_RATE);
        if(!running) break;

        // TODO: Fetch stats from the Storehouse using get_statistics()
        auto stats = storehouse.get_statistics();

        // TODO: Compute the integrity check.
        //       The invariant is: (Config::INITIAL_ENERGY + total_produced) == (total_consumed + current_energy)
        //       Build a log string using a stringstream in this format:
        //         "[AUDIT] Tasks: X | Energy: Y | Integrity: PASS"
	    //	 Note that you should only add "PASS" if the integrity check is sucessfull.
        //       If the check fails, also log these two lines immediately (before the main audit line):
        //         "FAIL (Exp: X vs Act: Y)"
        //         "CRITICAL FAILURE: INTEGRITY CHECK FAILED!"
        int expected = Config::INITIAL_ENERGY + stats.total_produced;
        int actual = stats.total_consumed + stats.current_energy;
        bool integrity_ok = (expected == actual);

        if (!integrity_ok) {
            Logger::log("FAIL (Exp: " + std::to_string(expected) + " vs Act: " + std::to_string(actual) + ")");
            Logger::log("CRITICAL FAILURE: INTEGRITY CHECK FAILED!");
        }

        // TODO: Count how many workers are starving using w->is_starving().
        //       Append the count to the audit log string in this format:
        //         " | Starved: N"
        //       Then log the completed audit string with Logger::log()
        std::ostringstream oss;
        oss << "[AUDIT] Tasks: " << stats.tasks_completed
            << " | Energy: " << stats.current_energy
            << " | Integrity: " << (integrity_ok ? "PASS" : "FAIL");

        int starved_c = 0;
        for (auto& w : workers) {
            if (w->is_starving()) ++starved_c;
        }
        oss << " | Starved: " << starved_c;
        Logger::log(oss.str());

        // TODO: If starved_count > Config::MAX_STARVED_WORKERS, log the following line and set running = false:
        //         "FAIL - GAME OVER: TOO MANY STARVED WORKERS"
        if (starved_c > Config::MAX_STARVED_WORKERS){
            Logger::log("FAIL - GAME OVER: TOO MANY STARVED WORKERS");
            running = false;
        }

    }
}