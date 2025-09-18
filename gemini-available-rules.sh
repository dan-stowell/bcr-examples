#!/usr/bin/env bash
PROMPT="What rules, toolchains, or targets does this Bazel module make available?"
for output_module in `ls 01-output-modules | sort | grep rules_`; do
	log="${PWD}/03-available-rules/${output_module}.gemini.log"
	pushd "01-output-modules/${output_module}"
	gemini --prompt "$PROMPT" > "$log" 2>&1
	popd
done
