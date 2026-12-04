//Gemini
#include "CsvLogger.h"
#include <fstream>
#include <sstream>
#include <filesystem>
#include <stdexcept>
#include <algorithm>
#include <vector>
#include <unordered_map>

namespace {
    std::string active_file_path;
    constexpr size_t MAX_RUNS_PER_TRACK = 100;

    struct RaceRecord {
        int ai_id = 0;
        int track_num = 0;
        int total_score = 0;
        int track_score = 0;
        double score_per_sec = 0.0;
        int elapsed_sec = 0;
        int laps = 0;
        std::string weights_and_bias; // Stored unquoted in memory, quoted when written
    };

    // Strips newlines and outer quotes so weights stay cleanly inside one CSV cell
    std::string cleanWeightsString(std::string text) {
        std::replace(text.begin(), text.end(), '\n', ' ');
        std::replace(text.begin(), text.end(), '\r', ' ');
        text.erase(std::remove(text.begin(), text.end(), '\"'), text.end());
        return text;
    }

    // Parses a single CSV line into a RaceRecord
    bool parseCsvLine(const std::string& line, RaceRecord& out) {
        if (line.empty()) return false;

        size_t quoteStart = line.find('\"');
        std::string numericPart = (quoteStart != std::string::npos)
                                      ? line.substr(0, quoteStart)
                                      : line;

        std::stringstream ss(numericPart);
        std::string token;
        std::vector<std::string> cols;

        while (std::getline(ss, token, ',')) {
            if (!token.empty()) {
                cols.push_back(token);
            }
        }

        if (cols.size() < 7) return false;

        try {
            out.ai_id         = std::stoi(cols[0]);
            out.track_num     = std::stoi(cols[1]);
            out.total_score   = std::stoi(cols[2]);
            out.track_score   = std::stoi(cols[3]);
            out.score_per_sec = std::stod(cols[4]);
            out.elapsed_sec   = std::stoi(cols[5]);
            out.laps          = std::stoi(cols[6]);
        } catch (...) {
            return false;
        }

        if (quoteStart != std::string::npos) {
            size_t quoteEnd = line.rfind('\"');
            if (quoteEnd > quoteStart) {
                out.weights_and_bias = line.substr(quoteStart + 1, quoteEnd - quoteStart - 1);
            }
        }
        return true;
    }

    // Loads all existing records from the CSV file
    std::vector<RaceRecord> loadAllRecords() {
        std::vector<RaceRecord> records;
        if (!std::filesystem::exists(active_file_path)) return records;

        std::ifstream in(active_file_path);
        if (!in.is_open()) return records;

        std::string line;
        bool isHeader = true;
        while (std::getline(in, line)) {
            if (isHeader) {
                isHeader = false;
                continue;
            }
            RaceRecord rec;
            if (parseCsvLine(line, rec)) {
                records.push_back(rec);
            }
        }
        return records;
    }

    // Writes the header and all sorted records back to the CSV file
    void writeAllRecords(const std::vector<RaceRecord>& records) {
        std::ofstream out(active_file_path, std::ios::out | std::ios::trunc);
        if (!out.is_open()) {
            throw std::runtime_error("Failed to write to log file: " + active_file_path);
        }

        out << "ai_id,track_num,total_score,track_score,"
            << "score_per_sec,elapsed_sec,laps,weights_and_bias\n";

        for (const auto& r : records) {
            out << r.ai_id << ","
                << r.track_num << ","
                << r.total_score << ","
                << r.track_score << ","
                << r.score_per_sec << ","
                << r.elapsed_sec << ","
                << r.laps << ","
                << "\"" << cleanWeightsString(r.weights_and_bias) << "\"\n";
        }
        out.flush();
    }

    // Helper to extract comma-separated floats after a label like "Layer 1: "
    std::vector<float> extractFloatList(const std::string& text,
                                        const std::string& startLabel,
                                        const std::string& endLabel) {
        std::vector<float> values;
        size_t startPos = text.find(startLabel);
        if (startPos == std::string::npos) return values;
        startPos += startLabel.length();

        size_t endPos = endLabel.empty() ? text.length() : text.find(endLabel, startPos);
        if (endPos == std::string::npos) endPos = text.length();

        std::string segment = text.substr(startPos, endPos - startPos);
        std::stringstream ss(segment);
        std::string item;
        while (std::getline(ss, item, ',')) {
            try {
                values.push_back(std::stof(item));
            } catch (...) {
                // Ignore whitespace/empty tokens
            }
        }
        return values;
    }

    CsvLogger::SavedWeights parseWeightsString(const std::string& raw) {
        CsvLogger::SavedWeights result;
        if (raw.empty()) return result;

        result.toL1       = extractFloatList(raw, "Layer 1:",     "Layer 2:");
        result.toL2       = extractFloatList(raw, "Layer 2:",     "Layer 3:");
        result.toL3       = extractFloatList(raw, "Layer 3:",     "Out Layer:");
        result.toOut      = extractFloatList(raw, "Out Layer:",   "Button Bias:");
        result.buttonBias = extractFloatList(raw, "Button Bias:", "");

        if (!result.toL1.empty() && !result.toL2.empty() &&
            !result.toL3.empty() && !result.toOut.empty() &&
            !result.buttonBias.empty()) {
            result.valid = true;
        }
        return result;
    }
}

namespace CsvLogger {

    void init(const std::string& file_path) {
        active_file_path = file_path;

        bool write_header = !std::filesystem::exists(active_file_path) ||
                            std::filesystem::file_size(active_file_path) == 0;

        if (write_header) {
            std::ofstream out(active_file_path, std::ios::out | std::ios::trunc);
            if (!out.is_open()) {
                throw std::runtime_error("Failed to create log file: " + active_file_path);
            }
            out << "ai_id,track_num,total_score,track_score,"
                << "score_per_sec,elapsed_sec,laps,weights_and_bias\n";
            out.flush();
        }
    }

    void logRace(int ai_id, int track_num, int total_score, int track_score,
                 double score_per_sec, int elapsed_sec, int laps,
                 const std::string& weights_snapshot) {
        if (active_file_path.empty()) return;

        // 1. Load existing rows
        std::vector<RaceRecord> records = loadAllRecords();

        // 2. Add the new run
        RaceRecord newRec;
        newRec.ai_id            = ai_id;
        newRec.track_num        = track_num;
        newRec.total_score      = total_score;
        newRec.track_score      = track_score;
        newRec.score_per_sec    = score_per_sec;
        newRec.elapsed_sec      = elapsed_sec;
        newRec.laps             = laps;
        newRec.weights_and_bias = cleanWeightsString(weights_snapshot);
        records.push_back(newRec);

        // 3. Sort:
        //    Primary:   laps (descending)
        //    Tiebreak1: track_score (descending)
        //    Tiebreak2: elapsed_sec (ascending)
        std::sort(records.begin(), records.end(), [](const RaceRecord& a, const RaceRecord& b) {
            if (a.laps != b.laps) {
                return a.laps > b.laps;
            }
            if (a.track_score != b.track_score) {
                return a.track_score > b.track_score;
            }
            return a.elapsed_sec < b.elapsed_sec;
        });

        // 4. Keep only the top 100 runs per track_num
        std::vector<RaceRecord> trimmedRecords;
        trimmedRecords.reserve(records.size());
        std::unordered_map<int, size_t> trackCounts;

        for (const auto& rec : records) {
            if (trackCounts[rec.track_num] < MAX_RUNS_PER_TRACK) {
                trimmedRecords.push_back(rec);
                trackCounts[rec.track_num]++;
            }
        }

        // 5. Write sorted and trimmed records back to disk
        writeAllRecords(trimmedRecords);
    }

    SavedWeights getBestWeights() {
        return getWeightsFromRow(0);
    }

    SavedWeights getWeightsFromRow(size_t row_index) {
        std::vector<RaceRecord> records = loadAllRecords();
        if (row_index >= records.size()) {
            return SavedWeights{}; // valid = false
        }
        return parseWeightsString(records[row_index].weights_and_bias);
    }

    void close() {
        // File handles are opened and flushed atomically per operation
    }
}
