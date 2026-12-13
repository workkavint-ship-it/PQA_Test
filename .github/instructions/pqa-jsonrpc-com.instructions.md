---
description: Thunder PluginQualityAdvisor - JSON-RPC and COM reference rules
applyTo: "**/*.h,**/*.hpp,**/*.cpp,**/*.cc"
---

# JSON-RPC and COM safety (PQA rule_29, 30, 38, 43, 52-56, 63, 68, 69, 72, 80, 84)

## JSON-RPC

- <a id="rule_29"></a>**rule_29 [Violation]** Every JSON-RPC handler registered in `Initialize()` is unregistered in `Deinitialize()` (generated stubs: `Exchange::JX::Register` / `Unregister`).
- <a id="rule_52"></a>**rule_52 [Violation]** Every `interface->Register(notification)` has a matching `interface->Unregister()` in `Deinitialize()`.
- <a id="rule_53"></a>**rule_53 [Violation]** Register notification handlers only after the observed interface is fully acquired; `service->Unregister()` must be the first step of `Deinitialize()`.
- <a id="rule_54"></a>**rule_54 [Violation]** Report handler and COM method failures with `Core::ERROR_*`, never raw numbers.
- <a id="rule_55"></a>**rule_55 [Warning]** Event names are named constants; send events through the generated event methods, not raw `Notify()` with hand-built JSON. Do not recommend using `JsonData::*` directly.
- <a id="rule_68"></a>**rule_68 [Violation]** No deprecated JSON-RPC registration or event APIs.
- <a id="rule_84"></a>**rule_84 [Warning]** Do not override JSONRPC internals such as `Dispatch()` or `Callback()`; register handlers instead.

## COM interfaces and reference counting

- <a id="rule_30"></a>**rule_30 [Violation]** Notification subscribers implement the interface's `INotification`, have an `INTERFACE_MAP`, and are held as `Core::SinkType<>`.
- <a id="rule_38"></a>**rule_38 [Violation]** Methods of `@json` COM interfaces return `Core::hresult` (Thunder 5+), with `/* @out */` parameters. For COM-RPC-only interfaces (no `@json`) this is only a Suggestion. Notification/event methods (`@event`) return `void`; do not flag them.
- <a id="rule_43"></a>**rule_43 [Violation]** Every `AddRef()` is balanced by exactly one `Release()` on all paths, including error paths.
- <a id="rule_56"></a>**rule_56 [Violation]** Interfaces passed in, returned or stored keep correct reference counts: AddRef when storing, Release when done, no leak or double release.
- <a id="rule_63"></a>**rule_63 [Violation]** Check the result of every `Core::hresult` call; do not ignore errors.
- <a id="rule_69"></a>**rule_69 [Violation]** Every class implementing COM interfaces has `BEGIN_INTERFACE_MAP` / `END_INTERFACE_MAP`; JSON-RPC plugins list `PluginHost::IDispatcher`.
- <a id="rule_72"></a>**rule_72 [Violation]** Never implement your own `AddRef()`, `Release()` or `QueryInterface()`.
- <a id="rule_80"></a>**rule_80 [Warning]** COM interfaces returned through out-parameters must have clear reference-counted lifetime (use `Core::ProxyType<T>` where applicable).
