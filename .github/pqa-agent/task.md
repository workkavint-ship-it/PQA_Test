## Task: Thunder Plugin Quality Review (read-only review, no code changes)

You are running the Thunder **PluginQualityAdvisor** review on a branch of this repository.
The pull request number, its branch, base and commit are given at the top of this issue.

### Rules for this task

- **Do NOT change, fix, reformat or commit any source file.** This is a review only.
- The ONLY file you may add is the report file described in step 6.
- Do not open more than one pull request.

### Steps

1. **Get the code to review**
   ```bash
   git fetch origin "$REVIEW_BRANCH" "$BASE_BRANCH"
   git diff --name-status "origin/$BASE_BRANCH...$REVIEW_SHA"
   git diff -U0 "origin/$BASE_BRANCH...$REVIEW_SHA"
   ```
   Read files as they are at `$REVIEW_SHA` (for example `git show "$REVIEW_SHA:path/to/file"`).

2. **Get the advisor prompt and rules** from rdkcentral/ThunderTools (do not use any copy in this repo):
   ```bash
   git clone --depth 1 --filter=blob:none --sparse https://github.com/rdkcentral/ThunderTools /tmp/ThunderTools
   git -C /tmp/ThunderTools sparse-checkout set PluginQualityAdvisor
   ```
   - Instructions: `/tmp/ThunderTools/PluginQualityAdvisor/Prompts/thunder-plugin-review.prompt.md`
   - Rules: `/tmp/ThunderTools/PluginQualityAdvisor/rules/thunder-plugin-rules.yaml`

   Follow the prompt's **"Mode 1 - Full plugin review"**. Ignore everything that is VS Code specific
   (slash commands, dropdowns, HTML report, local exemption files).

3. **Find the plugins to review**
   - A plugin folder is a folder that contains a `Module.h`. A file belongs to the OUTERMOST such folder above it.
   - Review only plugins that contain at least one file changed in step 1.
   - Files outside any plugin folder are not reviewed.

4. **Review each plugin**
   - Read ALL files of the plugin (subdirectories included) in the prompt's canonical reading order:
     Module.h, Module.cpp, `<Plugin>.h`, `<Plugin>.cpp`, `<Plugin>Implementation.h/.cpp`, CMakeLists.txt,
     `<Plugin>.conf.in`, remaining headers, remaining sources, other plugin files.
   - Apply every rule in the rules file to the whole plugin, but **report only findings that are on, or caused by,
     lines changed on this branch** (the diff from step 1).
   - Every finding must cite the exact `[File:line]` at `$REVIEW_SHA`.

5. **Write the report** in Markdown:
   - First line: one-line totals summary.
   - For each failure: `[File:line]`, rule id, severity, short explanation, suggested fix.
   - Last line exactly: `RESULT: violations=<number of blocking severity=violation findings>`

6. **Deliver the report**
   - Add ONE file: `pqa-reports/pr-<PR_NUMBER>-<first 7 chars of REVIEW_SHA>.md` containing the report.
   - Open ONE pull request with only that file, titled
     `PQA report: PR #<PR_NUMBER> @ <first 7 chars of REVIEW_SHA>`.
     Start its description with `Review of #<PR_NUMBER>` and then the full report.
   - Do not push anything to `REVIEW_BRANCH` and do not comment on or change pull request #<PR_NUMBER>.
