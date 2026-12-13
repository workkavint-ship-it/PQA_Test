# Thunder plugin review guidelines

This repository contains Thunder (WPEFramework) plugins. When reviewing a pull request, apply the
Thunder PluginQualityAdvisor rules in `.github/instructions/*.instructions.md` in addition to normal
review practice. The rules come from
[rdkcentral/ThunderTools PluginQualityAdvisor](https://github.com/rdkcentral/ThunderTools/tree/master/PluginQualityAdvisor/rules).

## How to review

- A plugin is the folder that contains `Module.h`. Understand the whole plugin first (ownership,
  lifecycle, threading), then judge each changed line in that context. Do not flag code by pattern alone.
- Comment only on problems introduced or touched by this pull request.
- Skip a rule when its precondition does not hold (for example, out-of-process rules for an
  in-process plugin, or JSON-RPC rules for a plugin with no JSON-RPC handlers).
- Code under `Tests/`, `test/`, or third-party folders is out of scope for these rules.

## How to write each comment

Start every comment with the severity and rule ID, then explain the problem and the fix:

    **[Violation] PQA rule_17 – IShell AddRef in Initialize**
    `_service` is stored without `AddRef()`. Call `_service->AddRef()` after assigning it.
    Refer: .github/instructions/pqa-lifecycle.instructions.md#rule_17

Severity meaning:

- **Violation**: breaks Thunder correctness or safety; must be fixed before merge.
- **Warning**: likely defect or strong convention breach; should be fixed.
- **Suggestion**: improvement or style; optional.

Use the severity listed next to each rule. Always include the rule ID and a link to the instruction
file section so the author can find the full rule.
