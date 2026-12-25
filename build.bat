@echo off
setlocal
cd /d "%~dp0"
where g++ >nul 2>nul
if errorlevel 1 (
    echo ERROR: g++ was not found. Install a Windows C++ compiler and add it to PATH.
    exit /b 1
)
if not exist build mkdir build
g++ -std=c++17 main.cpp clinic_shared.cpp input_utils.cpp login_module.cpp patient_module.cpp appointment_queuemanagement.cpp consultation_medicine.cpp billing_report.cpp -o build/ClinicManagement.exe
if errorlevel 1 exit /b 1
echo Build successful. Run build\ClinicManagement.exe

