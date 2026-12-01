#!/bin/bash

script_path="$(realpath "$0")"
script_dir="$(dirname "$script_path")"

source_zip="$(ls -1 -t ~/Downloads/zsa_moonlander_* | head -n 1)"

if [[ -z $source_zip ]]; then
  echo "File not found for ~/Downloads/zsa_moonlander_*"
  exit 1
fi

git rm "$script_dir/*.md5"
unzip -o "$source_zip" -d "$script_dir"
git add "$script_dir"
