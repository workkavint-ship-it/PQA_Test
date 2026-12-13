---
description: Thunder PluginQualityAdvisor - out-of-process, inter-plugin and security rules
applyTo: "**/*.h,**/*.hpp,**/*.cpp,**/*.cc"
---

# Out-of-process, inter-plugin design and security

## Out-of-process (only if the plugin runs out of process: `PLUGIN_<NAME>_MODE "Local"` or `outofprocess = true`)

- <a id="rule_32"></a>**rule_32 [Violation]** `Deinitialize()` releases the remote implementation and terminates the connection (`connection->Terminate()` and `Release()`).
- <a id="rule_33"></a>**rule_33 [Violation]** `IRemoteConnection::INotification` callbacks check that the `connectionId` matches the plugin's own before acting.

## Inter-plugin design

- <a id="rule_57"></a>**rule_57 [Warning]** No hard dependency on other plugins being present; acquire them dynamically and observe `IPlugin::INotification`.
- <a id="rule_71"></a>**rule_71 [Violation]** Do not use `ILocalDispatcher`; it bypasses security token checks. Use a direct COM-RPC interface.
- <a id="rule_73"></a>**rule_73 [Warning]** Store long-lived proxies to other plugins in `PluginSmartInterfaceType`, not raw pointers or `RPC::SmartInterfaceType`. Exceptions: `IController` proxies; and a class deriving from `RPC::SmartInterfaceType` whose `Operational()` registers/unregisters for plugin lifecycle events (verify it handles deactivation).
- <a id="rule_76"></a>**rule_76 [Warning]** Do not call `IController::Persist()`; it does nothing on release builds.
- <a id="rule_79"></a>**rule_79 [Warning]** No hard-coded callsigns (for example `"org.rdk.DeviceInfo"`); read them from configuration.

## Code quality and security

- <a id="rule_31"></a>**rule_31 [Violation]** No hard-coded filesystem paths; use configuration or `service->DataPath()` / `PersistentPath()`.
- <a id="rule_50"></a>**rule_50 [Violation]** File descriptors, sockets and OS handles are RAII-wrapped or closed in `Deinitialize()`; prefer Thunder types (`Core::File`, `Core::SocketPort`).
- <a id="rule_64"></a>**rule_64 [Warning]** `ASSERT` only for programmer invariants, never for runtime conditions such as bad input, missing config or network failure.
- <a id="rule_65"></a>**rule_65 [Violation]** Do not log secrets or PII, run shell commands built from input, expose internal error details in JSON-RPC responses, or allow path traversal.
- <a id="rule_70"></a>**rule_70 [Warning]** No `printf`, `fprintf`, `std::cout` or `std::cerr`; use Thunder tracing (`TRACE`, `SYSLOG`).
- <a id="rule_77"></a>**rule_77 [Warning]** Do not use libcurl directly; use Thunder `Web::` HTTP utilities.
- <a id="rule_78"></a>**rule_78 [Violation]** No `popen()`, `system()`, `fork()` or `exec*()` from a plugin.
- <a id="rule_81"></a>**rule_81 [Violation]** Use `Core::GetEnvironment()` / `Core::SetEnvironment()`, not `getenv()` / `setenv()`.
