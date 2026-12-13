---
description: Thunder PluginQualityAdvisor - module structure and code style rules
applyTo: "**/*.h,**/*.hpp,**/*.cpp,**/*.cc"
---

# Module structure and code style (PQA rule_01 - rule_13, rule_39, rule_40, rule_67)

## Module structure

- <a id="rule_01"></a>**rule_01 [Suggestion]** `#define MODULE_NAME` in `Module.h` must start with `Plugin_` (for example `Plugin_Dictionary`).
- <a id="rule_02"></a>**rule_02 [Violation]** `Module.cpp` must contain `MODULE_NAME_DECLARATION(BUILD_REFERENCE)`.
- <a id="rule_03"></a>**rule_03 [Warning]** `Module.h` must use `#pragma once`, not an `#ifndef` include guard.
- <a id="rule_39"></a>**rule_39 [Suggestion]** Every header in the plugin should use `#pragma once`.
- <a id="rule_40"></a>**rule_40 [Suggestion]** Every source file should start with the Apache 2.0 copyright header.
- <a id="rule_67"></a>**rule_67 [Suggestion]** Observer/notification classes are private classes nested inside the plugin class, not separate public classes.

## Code style

- <a id="rule_04"></a>**rule_04 [Violation]** `VARIABLE_IS_NOT_USED` must not mark a parameter that is used in the body.
- <a id="rule_05"></a>**rule_05 [Violation]** Do not overwrite an error code with `Core::ERROR_NONE` after it was set to a failure; return the preserved result.
- <a id="rule_06"></a>**rule_06 [Warning]** Use `nullptr`, never `NULL`.
- <a id="rule_07"></a>**rule_07 [Violation]** Never `delete` a COM interface pointer; call `Release()`.
- <a id="rule_08"></a>**rule_08 [Violation]** Set a member pointer to `nullptr` immediately after `->Release()`.
- <a id="rule_09"></a>**rule_09 [Violation]** Do not store `QueryInterfaceByCallsign()` results as members; acquire, use and `Release()` in the same scope.
- <a id="rule_10"></a>**rule_10 [Violation]** Do not wrap COM interface pointers in `std::shared_ptr` or `std::unique_ptr`; use raw pointers with explicit `Release()`.
- <a id="rule_11"></a>**rule_11 [Violation]** Do not use the deprecated `SmartLinkType`; use a direct COM-RPC interface pointer.
- <a id="rule_12"></a>**rule_12 [Violation]** Never `delete this`; the framework owns the plugin. Use `_service->Submit(PluginHost::IShell::DEACTIVATED, ...)` instead.
- <a id="rule_13"></a>**rule_13 [Violation]** No `throw` in plugin code; exceptions cannot cross COM boundaries. Return an error string or `Core::ERROR_*` instead.
