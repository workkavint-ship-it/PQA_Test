---
description: Thunder PluginQualityAdvisor - configuration and CMake rules
applyTo: "**/CMakeLists.txt,**/*.cmake,**/*.conf.in,**/*.config,**/*.h,**/*.cpp"
---

# Configuration and CMake (PQA rule_34 - rule_37, rule_44, rule_66, rule_85)

## Configuration

- <a id="rule_34"></a>**rule_34 [Violation]** The plugin `.conf.in` declares `startmode` explicitly (for example `startmode = Activated`). Mandatory for Thunder 5+ (`namespace Thunder`). For pre-Thunder-5 plugins (`namespace WPEFramework`) that use the legacy `autostart` instead, report only a Suggestion.
- <a id="rule_35"></a>**rule_35 [Violation]** A plugin `Config` class inherits `Core::JSON::Container` and registers each field with `Add(_T("name"), &Field)`.
- <a id="rule_36"></a>**rule_36 [Suggestion]** Timeouts, retry counts, buffer sizes and similar tuning values come from `Config`, not literals in code.
- <a id="rule_66"></a>**rule_66 [Warning]** Every `Config` field is registered with `Add()`, and resources created from configuration values are released in `Deinitialize()`.

## CMake

- <a id="rule_37"></a>**rule_37 [Violation]** `CXX_STANDARD` uses `${CXX_STD}`, never a hard-coded value such as `14` or `17`.
- <a id="rule_44"></a>**rule_44 [Suggestion]** Targets, packages and install paths use `${NAMESPACE}` (for example `${NAMESPACE}Plugins::${NAMESPACE}Plugins`), not a hard-coded `WPEFramework` or `Thunder`.
- <a id="rule_85"></a>**rule_85 [Violation]** If the plugin includes generated JSON-RPC headers (`interfaces/json/J*.h`, `JsonData_*.h`), `CMakeLists.txt` must also `find_package(${NAMESPACE}Definitions REQUIRED)` and link `${NAMESPACE}Definitions::${NAMESPACE}Definitions`, not only `${NAMESPACE}Plugins`. Also accept a compatibility shim: a `find_package(WPEFrameworkDefinitions)` fallback with an `ALIAS` target providing the same `${NAMESPACE}Definitions::${NAMESPACE}Definitions` target.
