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
    void init(const std::string&); //Cleaned up by user

    // Logs a race and keeps the CSV sorted by:
    // 1. laps (descending)
    // 2. track_score (descending)
    // 3. elapsed_sec (ascending)
    void logRace(int, int, int, int, //ai_id, track_num, total_score, track_score (Cleaned up by user)
                 double, int, int, //score_per_sec, elapsed_sec, laps (Cleaned by user)
                 const std::string&); //weights_snapshot (Cleaned by user)

    // Retrieves the top-ranked (row 0 after sorting) weights & bias from the CSV
    SavedWeights getBestWeights();

    // Retrieves weights & bias from a specific 0-based data row index in the CSV
    SavedWeights getWeightsFromRow(size_t); //Cleaned up by user

    // Call once before main() exits
    void close();
}
//- Gemini
