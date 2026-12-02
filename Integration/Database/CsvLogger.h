#pragma once
#include <string>

namespace CsvLogger {
    // Call once in main() before the loop starts
    void init(const std::string& file_path = "smk_telemetry.csv");

    // Logs a completed race or timeout event from AIgorithm
    void logRace(int ai_id, int race_num, int final_score, int race_score_delta,
                 double score_per_sec, int elapsed_sec, int laps, int coins,
                 bool timed_out, const std::string& weights_snapshot = "");

    // Call once before main() exits
    void close();
}
