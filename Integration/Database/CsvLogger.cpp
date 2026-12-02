#include "CsvLogger.h"
#include <fstream>
#include <mutex>
#include <filesystem>
#include <stdexcept>

namespace {
    // Internal state hidden from other .cpp files
    std::ofstream file;
    std::mutex log_mutex;
}

namespace CsvLogger {

    void init(const std::string& file_path) {
        std::lock_guard<std::mutex> lock(log_mutex);

        bool write_header = !std::filesystem::exists(file_path) ||
                            std::filesystem::file_size(file_path) == 0;

        file.open(file_path, std::ios::out | std::ios::app);
        if (!file.is_open()) {
            throw std::runtime_error("Failed to open log file: " + file_path);
        }

        if (write_header) {
            file << "run_id,agent_id,episode_num,track,final_score,"
                 << "checkpoints_fwd,laps_completed,best_lap_place,"
                 << "checkpoints_bwd,coins_lost,item_hits,"
                 << "fell_off_map,spin_outs,collisions,total_steps,epsilon\n";
            file.flush();
        }
    }

    void logEpisode(int run_id, int agent_id, int episode_num,
                    const std::string& track, scoring& scorer, double epsilon) {
        double final_score = scorer.getScore();
        const EpisodeStats& s = scorer.getStats();
        int best_place = (s.lapsCompleted > 0) ? s.bestLapPlace : -1;

        std::lock_guard<std::mutex> lock(log_mutex);
        if (!file.is_open()) return;

        file << run_id << ","
             << agent_id << ","
             << episode_num << ","
             << track << ","
             << final_score << ","
             << s.checkpointsForward << ","
             << s.lapsCompleted << ","
             << best_place << ","
             << s.checkpointsBackward << ","
             << s.coinsLost << ","
             << s.itemHits << ","
             << s.fellOffMap << ","
             << s.spinOuts << ","
             << s.collisions << ","
             << s.totalSteps << ","
             << epsilon << "\n";
        file.flush();
    }

    void close() {
        std::lock_guard<std::mutex> lock(log_mutex);
        if (file.is_open()) {
            file.flush();
            file.close();
        }
    }
}
