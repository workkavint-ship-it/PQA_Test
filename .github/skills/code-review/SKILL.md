---
name: code-review
description: Thunder PluginQualityAdvisor (PQA) review for pull requests that change Thunder/WPEFramework plugin code. Use for every pull request review that touches files inside a folder containing Module.h. Loads the official PQA prompt and 85 plugin rules from rdkcentral/ThunderTools and reports rule violations on changed lines.
---

# Thunder PluginQualityAdvisor (PQA) pull request review

Use this skill when the pull request changes any file inside a Thunder plugin folder.
A plugin folder is the outermost folder that contains a `Module.h`.

## 1. Load the official PQA prompt and rules (do not use memory)

Use the GitHub MCP server (`get_file_contents`) to read these files from the public repository
`rdkcentral/ThunderTools` at commit `5ca4de60fdd49d1ba7bd5907f99fb614cafca1be`:

1. `PluginQualityAdvisor/Prompts/thunder-plugin-review.prompt.md`: the review methodology.
2. `PluginQualityAdvisor/rules/thunder-plugin-rules.yaml`: all 85 rules (`rule_01` to `rule_85`).

Read both files completely. Confirm the last rule loaded is `rule_85`; if a read is truncated, keep
reading until the end. If the files cannot be fetched, use `.github/instructions/pqa-*.instructions.md`
in this repository instead, and say so in the review overview.

## 2. Review the plugin the way the PQA prompt describes

Follow "Mode 1 - Full plugin review" from the prompt for each plugin folder touched by this pull request:

- Read every `.h` and `.cpp` file in the plugin folder, including subfolders, in the prompt's canonical
  order (`Module.h`, `Module.cpp`, `<Plugin>.h`, `<Plugin>.cpp`, `<Plugin>Implementation.*`,
  `CMakeLists.txt`, `<Plugin>.conf.in`, then the rest).
- Apply every rule's `verification_logic` / `review_question`, the completeness sweep, the file scoping
  rules and the JUDGE step, including each rule's exceptions and conditional severities.
- Detect the Thunder version from the namespace (`WPEFramework` = pre-5.0, `Thunder` = 5.0+).

Ignore the parts of the prompt that only apply inside VS Code: slash-command usage, the "Mandatory gate"
chat statements, the local exemptions file, and the HTML report.

## 3. Report only what this pull request introduces

- Comment only on lines added or modified in this pull request, or on problems directly caused by them.
  Existing issues in unchanged code are out of scope.
- One inline comment per finding, on the exact line, starting with:

      **PQA [Violation|Warning|Suggestion] rule_NN – <rule name>**

  followed by a short explanation and the fix from the rule's `fix_template`. End with a link to the rule:
  `https://github.com/rdkcentral/ThunderTools/blob/5ca4de60fdd49d1ba7bd5907f99fb614cafca1be/PluginQualityAdvisor/rules/thunder-plugin-rules.yaml`
- Use the severity from the YAML. Severity may only be lowered by the JUDGE step, never raised.
- In the review overview, add a section titled **Thunder PluginQualityAdvisor** with one line per plugin:
  `<Plugin>: <V> violations, <W> warnings, <S> suggestions`.
