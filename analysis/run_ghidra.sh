#!/bin/sh
# Re-import the unpacked EXE, apply names.txt, and export decompiled C to ghidra_out/.
set -e
cd "$(dirname "$0")"
export JAVA_HOME=/opt/homebrew/opt/openjdk@25/libexec/openjdk.jdk/Contents/Home
mkdir -p ghidra_proj ghidra_out
/opt/homebrew/opt/ghidra/libexec/support/analyzeHeadless ghidra_proj hetzer \
  -import hetzer.000.exe -overwrite -scriptPath ghidra_scripts \
  -preScript SetDS.java \
  -postScript ApplyNames.java names.txt \
  -postScript ExportDecomp.java ghidra_out > ghidra_out/headless.log 2>&1
grep -E "applied|ERROR|Exception" ghidra_out/headless.log || true
