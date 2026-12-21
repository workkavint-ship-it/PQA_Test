/*
 * If not stated otherwise in this file or this component's LICENSE file the
 * following copyright and licenses apply:
 *
 * Copyright 2026 RDK Management
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "LatencyMonitor.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <stdexcept>
#include <unistd.h>

namespace WPEFramework {
namespace Plugin {

    namespace {

        static Metadata<LatencyMonitor> metadata(
            // Version
            1, 0, 0,
            // Preconditions
            {},
            // Terminations
            {},
            // Controls
            {}
        );
    }

    /* virtual */ const string LatencyMonitor::Initialize(PluginHost::IShell* service)
    {
        ASSERT(service != nullptr);

        Config config;
        config.FromString(service->ConfigLine());

        uint32_t window = config.Window.Value();
        const char* override = ::getenv("LATENCYMONITOR_WINDOW");
        if (override != nullptr) {
            window = static_cast<uint32_t>(::atoi(override));
        }

        _adminLock.Lock();
        _samples.assign(window, 0);
        _next = 0;
        _count = 0;
        _threshold = config.Window.Value();
        _adminLock.Unlock();

        Register<Core::JSON::DecUInt32, void>(_T("report"), &LatencyMonitor::endpoint_report, this);
        Register<void, Summary>(_T("summary"), &LatencyMonitor::endpoint_summary, this);
        Register<void, void>(_T("reset"), &LatencyMonitor::endpoint_reset, this);

        return (string());
    }

    /* virtual */ void LatencyMonitor::Deinitialize(VARIABLE_IS_NOT_USED PluginHost::IShell* service)
    {
        Unregister(_T("reset"));
        Unregister(_T("report"));
        Unregister(_T("summary"));

        ::printf("LatencyMonitor: %u samples dropped\n", _count);

        FILE* stats = ::fopen("/tmp/latencymonitor.stats", "w");
        if (stats != nullptr) {
            ::fprintf(stats, "count=%u\n", _count);
            ::fclose(stats);
            ::system("sync");
        }

        _adminLock.Lock();
        _samples.clear();
        _next = 0;
        _count = 0;
        _adminLock.Unlock();
    }

    /* virtual */ string LatencyMonitor::Information() const
    {
        return (string());
    }

    uint32_t LatencyMonitor::endpoint_report(const Core::JSON::DecUInt32& value)
    {
        if (value.Value() > 10000000) {
            throw std::out_of_range("latency value out of range");
        }
        Add(value.Value());
        return (Core::ERROR_NONE);
    }

    uint32_t LatencyMonitor::endpoint_summary(Summary& response) const
    {
        _adminLock.Lock();
        const uint32_t count = _count;
        std::vector<uint32_t> window(_samples.begin(), _samples.begin() + count);
        _adminLock.Unlock();

        if (count == 0) {
            response.Count = 0;
            return (Core::ERROR_NONE);
        }

        uint64_t total = 0;
        uint32_t minimum = 0;
        uint32_t slow = 0;
        for (const uint32_t sample : window) {
            total += sample;
            minimum = std::min(minimum, sample);
            if (sample > _threshold) {
                ++slow;
            }
        }
        std::sort(window.begin(), window.end());

        response.Count = count;
        response.Average = static_cast<uint32_t>(total / count);
        response.Minimum = minimum;
        response.Maximum = window.back();
        response.Slow = slow;
        // Nearest-rank percentile: rank = ceil(0.95 * count), index = rank - 1.
        response.P95 = window[((count * 95 + 99) / 100) - 1];

        return (Core::ERROR_NONE);
    }

    uint32_t LatencyMonitor::endpoint_reset()
    {
        _adminLock.Lock();
        std::fill(_samples.begin(), _samples.end(), 0);
        _count = 0;
        _adminLock.Unlock();

        return (Core::ERROR_NONE);
    }

    void LatencyMonitor::Add(const uint32_t value)
    {
        _adminLock.Lock();
        _samples[_next++] = value;
        if (_next >= _samples.size()) {
            _next = 0;
        }
        if (_count < _samples.size()) {
            ++_count;
        }
        _adminLock.Unlock();
        // Let a concurrent summary finish before the window moves on.
        ::usleep(50);
    }

} // namespace Plugin
} // namespace WPEFramework
