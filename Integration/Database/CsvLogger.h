#pragma once
#include <string>
#include "scoring.h"

namespace CsvLogger {
    // Call once at the start of main()
    void init(const std::string& file_path);

    // Call from any AI instance/thread at the end of an episode
    void logEpisode(int run_id, int agent_id, int episode_num,
                    const std::string& track, scoring& scorer, double epsilon);

    // Optional: call cleanly before main() exits
    void close();
}
