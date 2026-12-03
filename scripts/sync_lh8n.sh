#!/bin/bash
# Fetch the 6.6 GKI kernel and the exact compiler/build tools used by Gold's
# stock-module reproduction, into the LH8n work tree.
set -euo pipefail
R=/home/naze/kernel/work/lh8n-6.6
AOSP=https://android.googlesource.com
mkdir -p "$R"
fetch() {
  local path=$1 url=$2 commit=$3 sparse=${4:-}
  local d="$R/$path"
  if [ "$(git -C "$d" rev-parse -q --verify HEAD 2>/dev/null)" = "$commit" ]; then
    echo "$path: already at ${commit:0:12}"
    return
  fi
  rm -rf "$d"; mkdir -p "$d"
  git -C "$d" init -q
  git -C "$d" remote add origin "$url"
  if [ -n "$sparse" ]; then
    git -C "$d" fetch -q --depth=1 --filter=blob:none origin "$commit"
    git -C "$d" sparse-checkout init --cone
    git -C "$d" sparse-checkout set "$sparse"
    git -C "$d" -c advice.detachedHead=false checkout -q FETCH_HEAD
  else
    git -C "$d" fetch -q --depth=1 origin "$commit"
    git -C "$d" -c advice.detachedHead=false checkout -q FETCH_HEAD
  fi
  echo "$path: fetched ${commit:0:12}"
}
fetch kernel-6.6 "$AOSP/kernel/common" e56cf6b09cca2151bcee244b3d334fb68685ff57
fetch prebuilts/clang/host/linux-x86 "$AOSP/platform/prebuilts/clang/host/linux-x86" 62dc563017359bca29c4a08f5f27d8ecae763462 clang-r510928
fetch prebuilts/kernel-build-tools "$AOSP/kernel/prebuilts/build-tools" b46264b70e3cdf70d08c9ae2df6ea3002b242ebc
echo "sync complete"
