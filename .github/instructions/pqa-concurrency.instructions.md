---
description: Thunder PluginQualityAdvisor - concurrency and threading rules
applyTo: "**/*.h,**/*.hpp,**/*.cpp,**/*.cc"
---

# Concurrency and threading (PQA rule_42, 45-49, 58-61, 74, 75, 82)

Reason about which thread runs each function (framework callback thread, JSON-RPC thread, worker
jobs, plugin-owned threads) before flagging.

- <a id="rule_42"></a>**rule_42 [Violation]** Observer lists are locked both when iterated and when observers are added or removed.
- <a id="rule_45"></a>**rule_45 [Violation]** Notification handlers (`IPlugin::INotification`, `IRemoteConnection::INotification`) must not block: no network, file I/O, sleep or synchronous waits.
- <a id="rule_46"></a>**rule_46 [Violation]** Never call `service->Activate()` or `Deactivate()` directly from a notification callback (deadlock); post a job instead.
- <a id="rule_47"></a>**rule_47 [Violation]** Members accessed from both the main thread and callbacks are protected by `Core::CriticalSection`.
- <a id="rule_48"></a>**rule_48 [Suggestion]** Do not hold a lock while calling back into the framework (`Submit()`, `Activate()`, `Deactivate()`, notification dispatch).
- <a id="rule_49"></a>**rule_49 [Warning]** Worker jobs (`IJob`, `WorkerPool`) cannot use stale framework pointers after `Deinitialize()` (revoke the job, use a state flag, or join).
- <a id="rule_58"></a>**rule_58 [Violation]** JSON-RPC handlers are safe for concurrent calls: only local state, or shared state under a lock.
- <a id="rule_59"></a>**rule_59 [Violation]** `IPlugin::INotification` callbacks (`Activated`, `Deactivated`, `Unavailable`) never block, wait or do I/O.
- <a id="rule_60"></a>**rule_60 [Suggestion]** Keep critical sections minimal; no I/O, blocking calls or callbacks while holding a lock.
- <a id="rule_61"></a>**rule_61 [Violation]** Every thread the plugin starts is stopped and joined before `Deinitialize()` returns, or detached with a guarantee that it can no longer touch plugin or framework state.
- <a id="rule_74"></a>**rule_74 [Warning]** Prefer `Core::WorkerPool` jobs over `std::thread` / `pthread_create` for background work.
- <a id="rule_75"></a>**rule_75 [Warning]** Do not make an outbound COM-RPC call inside an inbound COM-RPC notification; dispatch it asynchronously.
- <a id="rule_82"></a>**rule_82 [Warning]** No `sleep()`, `usleep()`, `std::this_thread::sleep_for()` or busy-wait polling; use timers, condition variables or events.
