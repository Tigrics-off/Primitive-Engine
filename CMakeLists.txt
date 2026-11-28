cmake_minimum_required(VERSION 3.20)
project(PrimitiveEngine CXX C)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.cpp" "src/*.c")

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PUBLIC 
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_directories(${PROJECT_NAME} PUBLIC ${CMAKE_SOURCE_DIR}/lib)

if(WIN32)
    target_link_libraries(${PROJECT_NAME} PUBLIC glfw3 opengl32 gdi32)
else()
    target_link_libraries(${PROJECT_NAME} PUBLIC glfw GL X11 pthread dl)
endif()

add_custom_target(copy_assets ALL
    COMMAND ${CMAKE_COMMAND} -E echo "Copying assets..."
    COMMAND ${CMAKE_COMMAND} -E echo "Source: ${CMAKE_CURRENT_SOURCE_DIR}/assets"
    COMMAND ${CMAKE_COMMAND} -E echo "Destination: $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"

    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
)

add_dependencies(${PROJECT_NAME} copy_assets)