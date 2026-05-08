@echo off
echo =========================================
echo   Pushing Health Tracker to GitHub
echo =========================================
echo.

echo 1. Initializing Git...
git init

echo 2. Adding files (respecting .gitignore)...
git add .

echo 3. Committing files...
git commit -m "Initial commit: Add Health Tracker C CLI Application"

echo 4. Setting branch to main...
git branch -M main

echo 5. Linking to your GitHub repository...
git remote remove origin 2>nul
git remote add origin https://github.com/dev-krishna-3/FITNESS-TRACKER-CLI-Application.git

echo 6. Pushing code...
git push -u origin main

echo.
echo =========================================
echo Done! If you didn't see any red errors above, your code is now live on GitHub.
echo You can close this window now.
pause
