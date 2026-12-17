@echo off
chcp 65001 >nul
if exist _build rmdir /s /q _build
mkdir _build\network-chat
for /d %%D in (1_* 2_* 3_* 4_* 5_* 6_*) do xcopy "%%D" _build\network-chat /E /I /Y /Q >nul
del _build\network-chat\README.md
rmdir /s /q _build\network-chat\docs
echo Готово: _build\network-chat\network-chat.pro
