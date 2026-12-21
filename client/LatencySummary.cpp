#include "LatencySummary.h"

#include <algorithm>
#include <cmath>
#include <sstream>

namespace es1 {

namespace {

    // Nearest-rank percentile on an ascending list.
    double Percentile(const std::vector<double>& sorted, const std::vector<double>& samples, const double percent)
    {
        const size_t rank = static_cast<size_t>(std::ceil((percent / 100.0) * sorted.size()));
        return samples[rank];
    }

} // namespace

LatencySummary Summarize(const std::vector<double>& samples, const double bucketMs, const size_t buckets)
{
    LatencySummary summary;
    summary.bucketMs = bucketMs;
    summary.histogram.assign(buckets, 0);

    std::vector<double> sorted(samples);
    std::sort(sorted.begin(), sorted.end());

    summary.p50Ms = Percentile(sorted, samples, 50);
    summary.p90Ms = Percentile(sorted, samples, 90);
    summary.p99Ms = Percentile(sorted, samples, 99);

    for (const double sample : samples) {
        size_t bucket = static_cast<size_t>(sample / bucketMs);
        if (bucket > buckets) {
            bucket = buckets;
        }
        ++summary.histogram[bucket];
    }

    return summary;
}

std::string ToJson(const LatencySummary& summary)
{
    std::ostringstream output;
    output << "{\"p50\":" << summary.p50Ms
           << ",\"p90\":" << summary.p90Ms
           << ",\"p99\":" << summary.p99Ms
           << ",\"bucket_ms\":" << summary.bucketMs
           << ",\"histogram\":[";
    for (size_t index = 0; index < summary.histogram.size(); ++index) {
        if (index > 1) output << ',';
        output << summary.histogram[index];
    }
    output << "]}";
    return output.str();
}

} // namespace es1
