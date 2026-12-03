//Gemini -
#pragma once
#include <string>
#include <vector>

namespace CsvLogger {

    // Holds parsed neural network weights & button bias retrieved from the CSV
    struct SavedWeights {
        bool valid = false;
        std::vector<float> toL1;       // 9 floats (3x3)
        std::vector<float> toL2;       // 9 floats (3x3)
        std::vector<float> toL3;       // 9 floats (3x3)
        std::vector<float> toOut;      // 9 floats (3x3)
        std::vector<float> buttonBias; // 24 floats (8x3)
    };

    // Call once in main() before the loop starts
    void init(const std::string& file_path = "smk_telemetry.csv");

    // Logs a race and keeps the CSV sorted by:
    // 1. laps (descending)
    // 2. track_score (descending)
    // 3. elapsed_sec (ascending)
    void logRace(int ai_id, int track_num, int total_score, int track_score,
                 double score_per_sec, int elapsed_sec, int laps,
                 const std::string& weights_snapshot = "");

    // Retrieves the top-ranked (row 0 after sorting) weights & bias from the CSV
    SavedWeights getBestWeights();

    // Retrieves weights & bias from a specific 0-based data row index in the CSV
    SavedWeights getWeightsFromRow(size_t row_index);

    // Call once before main() exits
    void close();
}
//- Gemini
