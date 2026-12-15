@echo off
cd /d "%~dp0"
if exist "D:\Microsoft VS Code\bin\code.cmd" (
  call "D:\Microsoft VS Code\bin\code.cmd" --new-window "%CD%"
) else (
  call code --new-window "%CD%"
)
