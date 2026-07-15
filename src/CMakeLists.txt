
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
        json
        URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
)

FetchContent_MakeAvailable(json)


add_library(search_engine_lib
        ConverterJSON.cpp
        InvertedIndex.cpp
        SearchServer.cpp
)


target_include_directories(search_engine_lib PUBLIC
        ${CMAKE_SOURCE_DIR}/include
)


target_link_libraries(search_engine_lib PUBLIC
        nlohmann_json::nlohmann_json
)


add_executable(search_engine
        main.cpp
)

target_link_libraries(search_engine PRIVATE
        search_engine_lib
)

add_custom_command(TARGET search_engine POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/config
        $<TARGET_FILE_DIR:search_engine>/config

        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/resources
        $<TARGET_FILE_DIR:search_engine>/resources
)