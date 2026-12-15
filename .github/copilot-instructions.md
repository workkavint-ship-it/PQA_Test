# Thunder plugin review guidelines

This repository contains Thunder (WPEFramework) plugins.

## PQA review only with the `pqa-review` label

Before you start the review, read this pull request's labels with the GitHub MCP server (get the pull
request; its details list the labels).

- **The pull request has the `pqa-review` label:** for changes to plugin code (any file in a folder that
  contains `Module.h`), use the `code-review` agent skill (`.github/skills/code-review/SKILL.md`) in
  addition to the general review. It loads the PluginQualityAdvisor (PQA) prompt and rules from
  rdkcentral/ThunderTools and defines the format of PQA comments.
- **The pull request does not have the `pqa-review` label, or the labels cannot be read:** do only a
  general code review. Do not use the `code-review` skill, do not load the PQA prompt or rules, and do
  not mention PQA rules or rule IDs. Report any problem you find as a general comment.

## General comments

Review comments that are not PQA findings (general comments) must not start with `PQA` and must not
end their title with `(Plugin Quality Advisor)`.
