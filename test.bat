@echo off
setlocal
cd /d "%~dp0"
call build.bat
if errorlevel 1 exit /b 1
g++ -std=c++17 tests/integration_tests.cpp clinic_shared.cpp input_utils.cpp login_module.cpp patient_module.cpp appointment_queuemanagement.cpp consultation_medicine.cpp billing_report.cpp -o build/integration_tests.exe
if errorlevel 1 exit /b 1
where python >nul 2>nul
if errorlevel 1 (
    echo ERROR: Python 3 is required by the test runner only.
    exit /b 1
)
python tests/run_tests.py
if errorlevel 1 exit /b 1
python tests/menu_flow.py
if errorlevel 1 exit /b 1

