add_executable(${PROJECT_NAME} clox-main.c 
                               chunk.c 
                               clox-debug.c 
                               value.c 
                               clox-vm.c)

target_link_libraries(${PROJECT_NAME} PRIVATE dare)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
