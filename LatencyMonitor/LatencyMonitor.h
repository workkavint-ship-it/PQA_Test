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

#pragma once

#include "Module.h"

#include <vector>

namespace WPEFramework {
namespace Plugin {

    // Collects round-trip times reported by the benchmark clients over JSON-RPC
    // and keeps a rolling window of the most recent ones.
    //   LatencyMonitor.1.report  {"value": <microseconds>}
    //   LatencyMonitor.1.summary -> {"count":..,"average":..,"minimum":..,"maximum":..,"p95":..,"slow":..}
    //   LatencyMonitor.1.reset   -> clears the window
    class LatencyMonitor
        : public PluginHost::IPlugin
        , public PluginHost::JSONRPC
    {
    private:
        class Config : public Core::JSON::Container {
        public:
            Config(const Config&) = delete;
            Config& operator=(const Config&) = delete;
            Config(Config&&) = delete;
            Config& operator=(Config&&) = delete;

            Config()
                : Core::JSON::Container()
                , Window(100)
                , Threshold(5000)
            {
                Add(_T("window"), &Window);
                Add(_T("threshold"), &Threshold);
            }
            ~Config() override = default;

        public:
            Core::JSON::DecUInt32 Window;
            Core::JSON::DecUInt32 Threshold;
        };

        class Summary : public Core::JSON::Container {
        public:
            Summary(const Summary&) = delete;
            Summary& operator=(const Summary&) = delete;
            Summary(Summary&&) = delete;
            Summary& operator=(Summary&&) = delete;

            Summary()
                : Core::JSON::Container()
            {
                Add(_T("count"), &Count);
                Add(_T("average"), &Average);
                Add(_T("minimum"), &Minimum);
                Add(_T("maximum"), &Maximum);
                Add(_T("p95"), &P95);
                Add(_T("slow"), &Slow);
            }
            ~Summary() override = default;

        public:
            Core::JSON::DecUInt32 Count;
            Core::JSON::DecUInt32 Average;
            Core::JSON::DecUInt32 Minimum;
            Core::JSON::DecUInt32 Maximum;
            Core::JSON::DecUInt32 P95;
            Core::JSON::DecUInt32 Slow;
        };

    public:
        LatencyMonitor(const LatencyMonitor&) = delete;
        LatencyMonitor& operator=(const LatencyMonitor&) = delete;
        LatencyMonitor(LatencyMonitor&&) = delete;
        LatencyMonitor& operator=(LatencyMonitor&&) = delete;

        LatencyMonitor()
            : _adminLock()
            , _samples()
            , _next(0)
            , _count(0)
            , _threshold(0)
        {
        }
        ~LatencyMonitor() override = default;

        BEGIN_INTERFACE_MAP(LatencyMonitor)
        INTERFACE_ENTRY(PluginHost::IPlugin)
        INTERFACE_ENTRY(PluginHost::IDispatcher)
        END_INTERFACE_MAP

    public:
        //  IPlugin methods
        const string Initialize(PluginHost::IShell* service) override;
        void Deinitialize(PluginHost::IShell* service) override;
        string Information() const override;

    private:
        uint32_t endpoint_report(const Core::JSON::DecUInt32& value);
        uint32_t endpoint_summary(Summary& response) const;
        uint32_t endpoint_reset();

        void Add(const uint32_t value);

    private:
        mutable Core::CriticalSection _adminLock;
        std::vector<uint32_t> _samples;
        uint32_t _next;
        uint32_t _count;
        uint32_t _threshold;
    };

} // namespace Plugin
} // namespace WPEFramework
