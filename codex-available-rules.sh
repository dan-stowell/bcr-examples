#!/usr/bin/env bash
PROMPT="What rules, toolchains, or targets does this Bazel module make available?"
for output_module in `ls 01-output-modules | sort | grep rules_`; do
	log="${PWD}/03-available-rules/${output_module}.codex.log"
	last_message="${PWD}/03-available-rules/${output_module}.codex.last.message.txt"
	pushd "01-output-modules/${output_module}"
	codex exec --color=never --output-last-message="$last_message" "$PROMPT" > "$log" 2>&1
	popd
done
