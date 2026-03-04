@echo off
title C++ Task Manager

:: This command opens a brand new cmd window and runs your Docker container inside it
start "Task Manager" cmd /c "docker-compose run --rm web"