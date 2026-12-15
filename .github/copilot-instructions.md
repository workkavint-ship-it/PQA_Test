# Thunder plugin review guidelines

This repository contains Thunder (WPEFramework) plugins. When reviewing a pull request that changes
plugin code, use the `code-review` agent skill (`.github/skills/code-review/SKILL.md`). It loads the
official PluginQualityAdvisor prompt and rules from
[rdkcentral/ThunderTools](https://github.com/rdkcentral/ThunderTools/tree/master/PluginQualityAdvisor)
(branch `master`). Those files are the only source of the PQA rules: do not use rules from memory or
from anywhere else. If they cannot be loaded, report no PQA findings and say so in the review overview.

## How to review

- Follow the PluginQualityAdvisor prompt and apply each rule exactly as the rules YAML defines it,
  including its preconditions, exceptions and severities.
- Comment only on problems introduced or touched by this pull request.

## How to write each PQA comment

Every PQA finding is its own inline comment, in this format:

    **PQA [Violation] rule_NN – <title> (Plugin Quality Advisor)**
    <one-sentence description of the problem>
    **Fix:** <one-sentence solution>
    Refer: https://github.com/rdkcentral/ThunderTools/blob/master/PluginQualityAdvisor/rules/thunder-plugin-rules.yaml

- Line 1 is in bold and on its own line: the severity from the rules YAML (`[Violation]`, `[Warning]` or
  `[Suggestion]`), the rule ID, a short title of at most 45 characters, and always the suffix
  ` (Plugin Quality Advisor)`. Put nothing else on that line.
- Line 2 is the problem, line 3 is `**Fix:**` with the solution, then the `Refer:` link.
- Report each PQA finding only once per rule and line.
- Non-PQA (general) comments must NOT use the `PQA` prefix or the suffix.

## PQA Validation summary

A workflow (`.github/workflows/pqa-validation-summary.yml`) posts a separate "PQA Validation" comment
built from these inline comments, using line 1 for the rule, line 2 for the Issue and line 3 for the
Solution. Keep that format exactly. Do not add a PQA table to the review overview.
