# Thunder plugin review guidelines

This repository contains Thunder (WPEFramework) plugins. When reviewing a pull request that changes
plugin code, use the `code-review` agent skill (`.github/skills/code-review/SKILL.md`). It loads the
official PluginQualityAdvisor prompt and all 85 rules from
[rdkcentral/ThunderTools](https://github.com/rdkcentral/ThunderTools/tree/master/PluginQualityAdvisor).
The files in `.github/instructions/pqa-*.instructions.md` are a condensed summary of the same rules;
use them only if the upstream files cannot be loaded. The upstream rule text wins on any difference.

## How to review

- A plugin is the folder that contains `Module.h`. Understand the whole plugin first (ownership,
  lifecycle, threading), then judge each changed line in that context. Do not flag code by pattern alone.
- Comment only on problems introduced or touched by this pull request.
- Skip a rule when its precondition does not hold (for example, out-of-process rules for an
  in-process plugin, or JSON-RPC rules for a plugin with no JSON-RPC handlers).
- Code under `Tests/`, `test/`, or third-party folders is out of scope for these rules.

## How to write each comment

Start every PQA comment with `PQA`, the severity and the rule ID, then explain the problem and the fix:

    **PQA [Violation] rule_17 – IShell AddRef in Initialize**
    `_service` is stored without `AddRef()`. Call `_service->AddRef()` after assigning it.
    Refer: https://github.com/rdkcentral/ThunderTools/blob/5ca4de60fdd49d1ba7bd5907f99fb614cafca1be/PluginQualityAdvisor/rules/thunder-plugin-rules.yaml

Severity meaning:

- **Violation**: breaks Thunder correctness or safety; must be fixed before merge.
- **Warning**: likely defect or strong convention breach; should be fixed.
- **Suggestion**: improvement or style; optional.

Use the severity defined for each rule. Always include the rule ID and a link to the rule so the
author can find it. Keep general (non-PQA) review comments separate and without the `PQA` prefix.

## PQA Validation section in the review overview

Every review must include a separate section titled `## 🧪 PQA Validation – Thunder PluginQualityAdvisor`
in the overview comment, after the general summary, even when nothing is found. It contains a
per-plugin result table (Result, Violations, Warnings, Suggestions) and a table listing every PQA
finding (Severity, Rule, Location, Issue). The exact layout is defined in
`.github/skills/code-review/SKILL.md`, step 4. Do not mix PQA findings into the general summary.
