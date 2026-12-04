cmake_minimum_required(VERSION 3.20)

project (CallManagementBackend
    VERSION 1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(nlohmann_json CONFIG REQUIRED)

find_package(Crow CONFIG REQUIRED)

find_package(CURL REQUIRED)

add_executable(call-management-backend
    call-management-backend/src/main.cpp
    call-management-backend/src/repositories/CallRepository.cpp
)

target_link_libraries(call-management-backend
    PRIVATE nlohmann_json::nlohmann_json
    Crow::Crow
)

add_executable(call-management-tests
    call-management-backend/tests/CallRepositoryTest.cpp
    call-management-backend/src/repositories/CallRepository.cpp
)

target_link_libraries(call-management-tests
    PRIVATE nlohmann_json::nlohmann_json
)

enable_testing()

add_test(
    NAME repository-tests
    COMMAND call-management-tests
)

set_tests_properties(repository-tests PROPERTIES
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
)

add_executable(call-management-api-tests
    call-management-backend/tests/ApiTest.cpp
)

target_link_libraries(call-management-api-tests
    PRIVATE
    CURL::libcurl
    nlohmann_json::nlohmann_json
)