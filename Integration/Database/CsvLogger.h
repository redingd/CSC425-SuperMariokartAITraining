#pragma once
#include <string>

namespace CsvLogger {
    // Initializes a unique CSV file per AI process (e.g., "smk_telemetry_ai0.csv")
    void init(int ai_id, const std::string& base_name = "smk_telemetry");

    // Logs a completed race or timeout event from AIgorithm
    void logRace(int ai_id, int race_num, int final_score, int race_score_delta,
                 double score_per_sec, int elapsed_sec, int laps, int coins,
                 bool timed_out, const std::string& weights_snapshot = "");

    // Logs periodic feedback intervals (e.g., every 300 frames in aiFeedback)
    void logFeedback(int ai_id, int frame_count, int current_score,
                     int score_change, double score_per_sec);

    void close();
}
