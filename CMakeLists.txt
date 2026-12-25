cmake_minimum_required(VERSION 3.16)
project(ClinicManagementSystem LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(clinic_core
    clinic_shared.cpp input_utils.cpp login_module.cpp patient_module.cpp
    appointment_queuemanagement.cpp consultation_medicine.cpp billing_report.cpp)
target_include_directories(clinic_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
add_executable(ClinicManagement main.cpp)
target_link_libraries(ClinicManagement PRIVATE clinic_core)

include(CTest)
if(BUILD_TESTING)
    add_executable(integration_tests tests/integration_tests.cpp)
    target_link_libraries(integration_tests PRIVATE clinic_core)
    foreach(scenario duplicate-bill cash-rounding latest-consultation unpaid-revenue
        expired-stock seed-dates queue-status billed-prescription missing-price
        prescription-expiry appointment-changes inventory-management staff-registration
        payment-validation flow)
        add_test(NAME "${scenario}" COMMAND integration_tests "${scenario}")
        set_tests_properties("${scenario}" PROPERTIES TIMEOUT 15)
    endforeach()
endif()

