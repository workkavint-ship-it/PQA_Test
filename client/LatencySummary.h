// Percentile and histogram summary of benchmark round-trip samples, shared by
// es1asyncclient and AsyncJsonRpcLoadClient.

#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace es1 {

struct LatencySummary {
    double p50Ms = 0;
    double p90Ms = 0;
    double p99Ms = 0;
    double bucketMs = 0;
    std::vector<uint32_t> histogram;
};

// samples: round-trip times in milliseconds, in the order they were measured.
// bucketMs / buckets: histogram layout; the last bucket collects everything above.
LatencySummary Summarize(const std::vector<double>& samples, double bucketMs, size_t buckets);

// {"p50":..,"p90":..,"p99":..,"bucket_ms":..,"histogram":[..]}
std::string ToJson(const LatencySummary& summary);

} // namespace es1
