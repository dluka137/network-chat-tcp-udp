#!/usr/bin/env bash
# Собирает файлы всех участников в единое дерево _build/network-chat
set -e
rm -rf _build; mkdir -p _build/network-chat
for d in [1-6]_*/; do cp -r "$d". _build/network-chat/; done
rm -f _build/network-chat/README.md; rm -rf _build/network-chat/docs
echo "Готово: _build/network-chat/network-chat.pro"
