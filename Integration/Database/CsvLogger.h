#pragma once
#include <string>

namespace CsvLogger {
    // Call once in main() before the loop starts
    void init(const std::string& file_path = "smk_telemetry.csv");

    // Logs a completed race or timeout event from AIgorithm
    void logRace(int ai_id, int track_num, int final_score, int track_score,
                 double score_per_sec, int elapsed_sec, int laps,
                 const std::string& weights_snapshot = "");

    // Call once before main() exits
    void close();
}
