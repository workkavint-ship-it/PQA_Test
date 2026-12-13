---
description: Thunder PluginQualityAdvisor - class registration and plugin lifecycle rules
applyTo: "**/*.h,**/*.hpp,**/*.cpp,**/*.cc"
---

# Registration and lifecycle (PQA rule_14 - rule_28, rule_41, rule_51, rule_62, rule_83)

## Class registration

- <a id="rule_14"></a>**rule_14 [Warning]** The main plugin class must delete all four: copy/move constructor and copy/move assignment.
- <a id="rule_15"></a>**rule_15 [Violation]** Exactly one `Plugin::Metadata<PluginName>`; never in the same file as `SERVICE_REGISTRATION` for the same class. An out-of-process implementation needs its own `SERVICE_REGISTRATION`.
- <a id="rule_16"></a>**rule_16 [Violation]** If `Initialize()` registers JSON-RPC handlers, the class must inherit `PluginHost::JSONRPC` (directly or via a derived class).

## Initialize / Deinitialize

- <a id="rule_17"></a>**rule_17 [Violation]** A stored `IShell*` must be `AddRef()`ed in `Initialize()`.
- <a id="rule_18"></a>**rule_18 [Violation]** That `IShell*` must be `Release()`d and set to `nullptr` in `Deinitialize()`.
- <a id="rule_19"></a>**rule_19 [Violation]** Implement `string Information() const`.
- <a id="rule_20"></a>**rule_20 [Violation]** Check `service->Root<T>()` for `nullptr` before use and return an error string on failure.
- <a id="rule_21"></a>**rule_21 [Violation]** Release and null the `Root<T>()` pointer in `Deinitialize()`.
- <a id="rule_22"></a>**rule_22 [Violation]** Every observer registered in `Initialize()` is unregistered in `Deinitialize()`.
- <a id="rule_23"></a>**rule_23 [Violation]** Release `service->SubSystems()` in `Deinitialize()`.
- <a id="rule_24"></a>**rule_24 [Violation]** The constructor only initializes members; all set-up logic belongs in `Initialize()`.
- <a id="rule_25"></a>**rule_25 [Violation]** Each `service->Register()` has a matching `service->Unregister()`.
- <a id="rule_26"></a>**rule_26 [Violation]** `Initialize()` returns a non-empty error string on every failure path.
- <a id="rule_27"></a>**rule_27 [Violation]** `Initialize()` must not call `Deinitialize()`; `Deinitialize()` must tolerate partial initialization (null checks).
- <a id="rule_28"></a>**rule_28 [Violation]** The destructor must not depend on the lifecycle (no `Release()` of service pointers); that belongs in `Deinitialize()`.
- <a id="rule_41"></a>**rule_41 [Violation]** `Deinitialize()` releases resources in reverse order of acquisition.
- <a id="rule_51"></a>**rule_51 [Violation]** Configuration errors (a missing required field, an invalid or out-of-range value) make `Initialize()` return a non-empty error. Optional settings that fall back to defaults are fine.
- <a id="rule_62"></a>**rule_62 [Violation]** Every released pointer is nulled, and no worker, job or callback can touch framework pointers after `Deinitialize()` returns.
- <a id="rule_83"></a>**rule_83 [Violation]** No heavy work in `Initialize()` (or the OOP `Configure()`). Flag only: process spawning, synchronous network calls, `sleep()`-style delays, blocking D-Bus/GLib calls, waits with no timeout, and large blocking file or directory I/O. Short waits with a known fixed timeout are allowed. Do not flag the OOP `Configure()`/`Register()` call itself; check what its implementation does.
