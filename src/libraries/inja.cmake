# Main
FetchContent_Declare(
    inja
    GIT_REPOSITORY https://github.com/pantor/inja
    GIT_TAG v3.5.0
    GIT_PROGRESS TRUE
)
FetchContent_MakeAvailable(inja)

# Deps
set(JSON_BuildTests OFF CACHE INTERNAL "")

FetchContent_Declare(nlohmann_json URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz)
FetchContent_MakeAvailable(nlohmann_json)

# Link
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)
set(BUILD_BENCHMARK OFF CACHE BOOL "" FORCE)
set(INJA_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(INJA_INSTALL OFF CACHE BOOL "" FORCE)
set(INJA_EXPORT OFF CACHE BOOL "" FORCE)

target_link_libraries(
    ${PROJECT_NAME}
    PUBLIC nlohmann_json
    PUBLIC inja
)
