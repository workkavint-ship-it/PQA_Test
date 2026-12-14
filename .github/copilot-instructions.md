# Thunder plugin review guidelines

This repository contains Thunder (WPEFramework) plugins. When reviewing a pull request that changes
plugin code, use the `code-review` agent skill (`.github/skills/code-review/SKILL.md`). It loads the
official PluginQualityAdvisor prompt and all 85 rules from
[rdkcentral/ThunderTools](https://github.com/rdkcentral/ThunderTools/tree/master/PluginQualityAdvisor).
The files in `.github/instructions/pqa-*.instructions.md` are a condensed summary of the same rules;
use them only if the upstream files cannot be loaded. The upstream rule text wins on any difference.

## How to review

- A plugin is the outermost folder that contains `Module.h`. Interface definition folders such as
  `interfaces/` also have a `Module.h` but are not plugins; do not apply the plugin rules to them.
- Detect the Thunder version from the namespace (`WPEFramework` = pre-Thunder 5.0, `Thunder` = 5.0+)
  and apply the version-dependent rules (for example rule_34 `startmode`/`autostart`) accordingly.
- Understand the whole plugin first (ownership, lifecycle, threading), then judge each changed line in
  that context. Do not flag code by pattern alone.
- Comment only on problems introduced or touched by this pull request.
- Skip a rule when its precondition does not hold (for example, out-of-process rules for an
  in-process plugin, or JSON-RPC rules for a plugin with no JSON-RPC handlers).
- Code under `Tests/`, `test/`, or third-party folders is out of scope for these rules.

## How to write each comment

Start every PQA comment with `PQA`, the severity and the rule ID, then the problem, the fix and the link:

    **PQA [Violation] rule_17 – IShell AddRef in Initialize**
    `_service` is stored without `AddRef()`, so it can be released while still in use.
    **Fix:** Call `_service->AddRef()` right after `_service = service;` and release it in `Deinitialize()`.
    Refer: https://github.com/rdkcentral/ThunderTools/blob/5ca4de60fdd49d1ba7bd5907f99fb614cafca1be/PluginQualityAdvisor/rules/thunder-plugin-rules.yaml

Severity meaning:

- **Violation**: breaks Thunder correctness or safety; must be fixed before merge.
- **Warning**: likely defect or strong convention breach; should be fixed.
- **Suggestion**: improvement or style; optional.

Use the severity defined for each rule. Always include the rule ID and a link to the rule so the
author can find it. Keep general (non-PQA) review comments separate and without the `PQA` prefix.

Give every PQA comment a title of at most 45 characters followed by ` (Plugin Quality Advisor)`, for
example `Add AddRef for the stored IShell (Plugin Quality Advisor)`, so PQA findings are recognizable in
the review overview's issue list. Non-PQA comment titles must not use this suffix. Report each PQA
finding only once per rule and line.

## PQA Validation summary

A workflow (`.github/workflows/pqa-validation-summary.yml`) posts a separate "PQA Validation" comment
built from the inline comments that start with `**PQA [Severity] rule_NN – <name>**`. Keep that exact
first line, put a one-sentence problem description on the second line and `**Fix:** <solution>` on
the third line. Do not add a PQA table to the review overview.
