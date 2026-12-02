#pragma once
#include <fstream>
#include <string>
#include <filesystem>
#include <stdexcept>
#include "scoring.h"

class CsvLogger {
private:
    std::ofstream file;

public:
    CsvLogger(const std::string& file_path) {
        // Check if the file already exists and has content before opening
        bool write_header = !std::filesystem::exists(file_path) ||
                            std::filesystem::file_size(file_path) == 0;

        // Open in append mode so past runs are preserved
        file.open(file_path, std::ios::out | std::ios::app);
        if (!file.is_open()) {
            throw std::runtime_error("Failed to open log file: " + file_path);
        }

        // Write column headers only once when the file is first created
        if (write_header) {
            file << "run_id,episode_num,track,final_score,"
                 << "checkpoints_fwd,laps_completed,best_lap_place,"
                 << "coins_collected,items_picked,items_used,"
                 << "checkpoints_bwd,coins_lost,item_hits,"
                 << "fell_off_map,spin_outs,collisions,"
                 << "total_steps,epsilon\n";
            file.flush();
        }
    }

    ~CsvLogger() {
        if (file.is_open()) {
            file.flush();
            file.close();
        }
    }

    void logEpisode(int run_id, int episode_num, const std::string& track,
                    scoring& scorer, double epsilon) {
        double final_score = scorer.getScore();
        const EpisodeStats& s = scorer.getStats();

        int best_place = (s.lapsCompleted > 0) ? s.bestLapPlace : -1;

        file << run_id << ","
             << episode_num << ","
             << track << ","
             << final_score << ","
             << s.checkpointsForward << ","
             << s.lapsCompleted << ","
             << best_place << ","
             << s.coinsCollected << ","
             << s.itemsPicked << ","
             << s.itemsUsed << ","
             << s.checkpointsBackward << ","
             << s.coinsLost << ","
             << s.itemHits << ","
             << s.fellOffMap << ","
             << s.spinOuts << ","
             << s.collisions << ","
             << s.totalSteps << ","
             << epsilon << "\n";

        // Flush to disk at the end of each episode so data isn't lost if the emulator crashes
        file.flush();
    }
};
