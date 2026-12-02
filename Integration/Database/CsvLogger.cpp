#include "CsvLogger.h"
#include <fstream>
#include <filesystem>
#include <stdexcept>
#include <algorithm>

namespace {
    std::ofstream file;

    // Replaces newlines in theMatrix::getBiasWeights() so the entire weight string fits cleanly in one CSV cell
    std::string sanitizeForCsv(std::string text) {
        std::replace(text.begin(), text.end(), '\n', ' ');
        std::replace(text.begin(), text.end(), '\r', ' ');
        return "\"" + text + "\"";
    }
}

namespace CsvLogger {

    void init(int ai_id, const std::string& base_name) {
        // Gives each process its own file so multiple SMKAI.exe instances don't lock each other out
        std::string file_path = base_name + "_ai" + std::to_string(ai_id) + ".csv";

        bool write_header = !std::filesystem::exists(file_path) ||
                            std::filesystem::file_size(file_path) == 0;

        file.open(file_path, std::ios::out | std::ios::app);
        if (!file.is_open()) {
            throw std::runtime_error("Failed to open log file: " + file_path);
        }

        if (write_header) {
            file << "event_type,ai_id,race_or_frame,total_score,score_delta,"
                 << "score_per_sec,elapsed_sec,laps,coins,timed_out,weights_and_bias\n";
            file.flush();
        }
    }

    void logRace(int ai_id, int race_num, int final_score, int race_score_delta,
                 double score_per_sec, int elapsed_sec, int laps, int coins,
                 bool timed_out, const std::string& weights_snapshot) {
        if (!file.is_open()) return;

        file << "RACE_END,"
             << ai_id << ","
             << race_num << ","
             << final_score << ","
             << race_score_delta << ","
             << score_per_sec << ","
             << elapsed_sec << ","
             << laps << ","
             << coins << ","
             << (timed_out ? 1 : 0) << ","
             << sanitizeForCsv(weights_snapshot) << "\n";
        file.flush();
    }

    void logFeedback(int ai_id, int frame_count, int current_score,
                     int score_change, double score_per_sec) {
        if (!file.is_open()) return;

        file << "FEEDBACK,"
             << ai_id << ","
             << frame_count << ","
             << current_score << ","
             << score_change << ","
             << score_per_sec << ","
             << "0,0,0,0,\"\"\n";
        file.flush();
    }

    void close() {
        if (file.is_open()) {
            file.flush();
            file.close();
        }
    }
}
