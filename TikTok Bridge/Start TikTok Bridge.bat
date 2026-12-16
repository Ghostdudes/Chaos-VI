@echo off
title Chaos VI TikTok Voting Bridge
cd /d "%~dp0"
where python >nul 2>&1 || (echo Python 3 is needed: https://www.python.org/downloads/ ^(tick "Add python.exe to PATH"^) & pause & exit /b 1)
python -c "import TikTokLive" >nul 2>&1 || (echo Installing the TikTokLive library, one time... & python -m pip install --user -r requirements.txt)
python chaosvi_tiktok_votes.py
pause
