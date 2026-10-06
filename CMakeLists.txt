cmake_minimum_required(VERSION 3.24)
project(MultiViewXrayDefectDetection VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
include(cmake/ThirdPartyTargets.cmake)

add_library(xray_pipeline STATIC
    common/Config.cpp
    common/Inference.cpp
    common/Fusion.cpp
    common/Pipeline.cpp
)
target_include_directories(xray_pipeline PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/common")
target_link_libraries(xray_pipeline PUBLIC
    Rigel::Core Rigel::Base Rigel::ImageProcessing Rigel::Rad NeuroR::Runtime
)
# Rigel umbrella headers also emit MSVC autolink directives for transitive modules.
target_link_directories(xray_pipeline PUBLIC "${RIGEL_ROOT}/lib")
target_compile_definitions(xray_pipeline PUBLIC NOMINMAX WIN32_LEAN_AND_MEAN XRAY_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
target_compile_options(xray_pipeline PUBLIC /utf-8 /W4 /permissive- /external:anglebrackets /external:W0)
# Keep Release symbols beside the executable for debugging and dump analysis.
target_compile_options(xray_pipeline PUBLIC "$<$<CONFIG:Release>:/Zi>")
target_link_options(xray_pipeline INTERFACE "$<$<CONFIG:Release>:/DEBUG:FULL;/OPT:REF;/OPT:ICF>")

add_executable(method1 02_method_1/Main.cpp)
add_executable(method2 03_method_2/Main.cpp)
target_link_libraries(method1 PRIVATE xray_pipeline)
target_link_libraries(method2 PRIVATE xray_pipeline)

add_library(xray_generation STATIC
    01_data_generation/Config.cpp
    01_data_generation/Volume.cpp
    01_data_generation/Generation.cpp
)
target_include_directories(xray_generation PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/01_data_generation" "${CMAKE_CURRENT_SOURCE_DIR}/common")
target_link_libraries(xray_generation PUBLIC Rigel::Core Rigel::Rad Rigel::Sim)
target_link_directories(xray_generation PUBLIC "${RIGEL_ROOT}/lib")
target_compile_definitions(xray_generation PUBLIC NOMINMAX WIN32_LEAN_AND_MEAN XRAY_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
target_compile_options(xray_generation PUBLIC /utf-8 /W4 /permissive- /external:anglebrackets /external:W0)
target_compile_options(xray_generation PUBLIC "$<$<CONFIG:Release>:/Zi>")
target_link_options(xray_generation INTERFACE "$<$<CONFIG:Release>:/DEBUG:FULL;/OPT:REF;/OPT:ICF>")
add_executable(data_generation 01_data_generation/Main.cpp)
target_link_libraries(data_generation PRIVATE xray_generation)

include(CTest)
if(BUILD_TESTING)
    add_executable(pipeline_tests tests/PipelineTests.cpp)
    target_link_libraries(pipeline_tests PRIVATE xray_pipeline)
    add_test(NAME pipeline_tests COMMAND pipeline_tests)
    add_test(NAME pipeline_tests_gpu COMMAND pipeline_tests --gpu)
    set_tests_properties(pipeline_tests pipeline_tests_gpu PROPERTIES TIMEOUT 45)
    add_executable(data_generation_tests tests/DataGenerationTests.cpp)
    target_link_libraries(data_generation_tests PRIVATE xray_generation)
    add_test(NAME data_generation_tests COMMAND data_generation_tests)
    set_tests_properties(data_generation_tests PROPERTIES TIMEOUT 45)
endif()

# Both applications share one runtime directory, as in the reference project.
add_custom_target(stage_sdk_runtime
    COMMAND ${CMAKE_COMMAND}
        "-DRIGEL_BIN=${RIGEL_ROOT}/bin"
        "-DNEUROR_BIN=${NEUROR_ROOT}/bin"
        "-DOUTPUT_DIR=$<TARGET_FILE_DIR:method1>"
        -P "${CMAKE_SOURCE_DIR}/cmake/StageRuntime.cmake"
    COMMENT "Staging Rigel and NeuroR runtime DLLs"
    VERBATIM
)
add_dependencies(method1 stage_sdk_runtime)
add_dependencies(method2 stage_sdk_runtime)
add_dependencies(data_generation stage_sdk_runtime)
if(BUILD_TESTING)
    add_dependencies(pipeline_tests stage_sdk_runtime)
    add_dependencies(data_generation_tests stage_sdk_runtime)
endif()
