@echo off
cd /d "C:\Users\askvv\Documents\HACK_WITH_INFY_Sample"

echo Checking for changes...
git add .

git diff --cached --quiet
if %errorlevel% equ 0 (
    echo No changes to commit
    exit /b 0
)

git commit -m "HACK WITH INFI - Sample Problem Solutions"
echo Committed changes

git push
echo Pushed to GitHub

exit /b 0