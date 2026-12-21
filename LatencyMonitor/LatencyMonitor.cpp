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

        _adminLock.Lock();
        _samples.assign(config.Window.Value(), 0);
        _next = 0;
        _count = 0;
        _adminLock.Unlock();

        Register<Core::JSON::DecUInt32, void>(_T("report"), &LatencyMonitor::endpoint_report, this);
        Register<void, Summary>(_T("summary"), &LatencyMonitor::endpoint_summary, this);

        return (string());
    }

    /* virtual */ void LatencyMonitor::Deinitialize(VARIABLE_IS_NOT_USED PluginHost::IShell* service)
    {
        Unregister(_T("report"));
        Unregister(_T("summary"));

        ::printf("LatencyMonitor: %u samples dropped\n", _count);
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
        Add(value.Value());
        return (Core::ERROR_NONE);
    }

    uint32_t LatencyMonitor::endpoint_summary(Summary& response) const
    {
        const uint32_t count = _count;
        if (count == 0) {
            response.Count = 0;
            return (Core::ERROR_NONE);
        }

        std::vector<uint32_t> window(_samples.begin(), _samples.begin() + count);

        uint64_t total = 0;
        for (const uint32_t sample : window) {
            total += sample;
        }
        std::sort(window.begin(), window.end());

        response.Count = count;
        response.Average = static_cast<uint32_t>(total / _samples.size());
        response.Maximum = window.back();
        response.P95 = window[(count * 95 + 99) / 100];

        return (Core::ERROR_NONE);
    }

    void LatencyMonitor::Add(const uint32_t value)
    {
        _adminLock.Lock();
        _samples[_next++] = value;
        if (_next > _samples.size()) {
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
