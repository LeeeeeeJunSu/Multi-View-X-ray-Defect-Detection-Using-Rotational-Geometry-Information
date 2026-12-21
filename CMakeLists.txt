cmake_minimum_required(VERSION 3.24)
project(MultiViewXrayDefectDetection VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
set(XRAY_SOURCE_LAYOUT "Implement_Data_Docs" CACHE INTERNAL "Project source and data layout")
include(Sdk.cmake)

add_library(xray_dataset_paths STATIC Implement/common/DatasetPaths.cpp)
target_include_directories(xray_dataset_paths PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/Implement/common")
target_link_libraries(xray_dataset_paths PUBLIC Rigel::Core Rigel::Base)
target_link_directories(xray_dataset_paths PUBLIC "${RIGEL_ROOT}/lib")
target_compile_definitions(xray_dataset_paths PUBLIC NOMINMAX WIN32_LEAN_AND_MEAN XRAY_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
target_compile_options(xray_dataset_paths PUBLIC /utf-8 /W4 /permissive- /external:anglebrackets /external:W0)
target_compile_options(xray_dataset_paths PUBLIC "$<$<CONFIG:Release>:/Zi>")
target_link_options(xray_dataset_paths INTERFACE "$<$<CONFIG:Release>:/DEBUG:FULL;/OPT:REF;/OPT:ICF>")

add_library(xray_pipeline STATIC
    Implement/common/AngleModels.cpp
    Implement/common/AngleTraining.cpp
    Implement/common/AngleInference.cpp
    Implement/common/Config.cpp
    Implement/common/Inference.cpp
    Implement/common/ImageInput.cpp
    Implement/common/TrainingData.cpp
    Implement/common/TrainingEngine.cpp
    Implement/common/Fusion.cpp
    Implement/common/Pipeline.cpp
)
target_include_directories(xray_pipeline PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/Implement/common")
target_link_libraries(xray_pipeline PUBLIC
    Rigel::Core Rigel::Base Rigel::ImageProcessing Rigel::Rad NeuroR::Runtime xray_dataset_paths winhttp
)
# Rigel umbrella headers also emit MSVC autolink directives for transitive modules.
target_link_directories(xray_pipeline PUBLIC "${RIGEL_ROOT}/lib")
target_compile_definitions(xray_pipeline PUBLIC NOMINMAX WIN32_LEAN_AND_MEAN XRAY_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
target_compile_options(xray_pipeline PUBLIC /utf-8 /W4 /permissive- /external:anglebrackets /external:W0)
# Keep Release symbols beside the executable for debugging and dump analysis.
target_compile_options(xray_pipeline PUBLIC "$<$<CONFIG:Release>:/Zi>")
target_link_options(xray_pipeline INTERFACE "$<$<CONFIG:Release>:/DEBUG:FULL;/OPT:REF;/OPT:ICF>")

add_executable(method1 Implement/method_1/Main.cpp)
add_executable(method2 Implement/method_2/Main.cpp)
target_link_libraries(method1 PRIVATE xray_pipeline)
target_link_libraries(method2 PRIVATE xray_pipeline)

# The R-CNN methods use PyTorch; Neuro-T only exposes the ANC/SEG tasks above.
find_package(Python3 COMPONENTS Interpreter QUIET)
if(NOT Python3_Interpreter_FOUND)
    set(Python3_EXECUTABLE "python.exe")
endif()
add_executable(method3 Implement/method_3/Main.cpp)
add_executable(method4 Implement/method_4/Main.cpp)
foreach(target IN ITEMS method3 method4)
    target_include_directories(${target} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Implement/common")
    target_compile_definitions(${target} PRIVATE
        XRAY_SOURCE_DIR="${CMAKE_SOURCE_DIR}" XRAY_PYTHON_EXECUTABLE="${Python3_EXECUTABLE}")
    target_compile_options(${target} PRIVATE /utf-8 /W4 /permissive-)
endforeach()

add_library(xray_volume_generation STATIC
    Implement/volume_generation/Config.cpp
    Implement/volume_generation/FieldOfView.cpp
    Implement/volume_generation/Generation.cpp
    Implement/volume_generation/LayeredGeneration.cpp
    Implement/volume_generation/CentralVoidGeometry.cpp
)
target_include_directories(xray_volume_generation PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/Implement/volume_generation" "${CMAKE_CURRENT_SOURCE_DIR}/Implement/common")
target_link_libraries(xray_volume_generation PUBLIC Rigel::Core Rigel::Base xray_dataset_paths)
target_link_directories(xray_volume_generation PUBLIC "${RIGEL_ROOT}/lib")
target_compile_definitions(xray_volume_generation PUBLIC NOMINMAX WIN32_LEAN_AND_MEAN XRAY_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
target_compile_options(xray_volume_generation PUBLIC /utf-8 /W4 /permissive- /external:anglebrackets /external:W0)
target_compile_options(xray_volume_generation PUBLIC "$<$<CONFIG:Release>:/Zi>")
target_link_options(xray_volume_generation INTERFACE "$<$<CONFIG:Release>:/DEBUG:FULL;/OPT:REF;/OPT:ICF>")
add_executable(volume_generation Implement/volume_generation/Main.cpp)
target_link_libraries(volume_generation PRIVATE xray_volume_generation)

add_library(xray_generation STATIC
    Implement/data_generation/Config.cpp
    Implement/data_generation/Volume.cpp
    Implement/data_generation/Generation.cpp
    Implement/data_generation/DefectProjection.cpp
)
target_include_directories(xray_generation PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/Implement/data_generation" "${CMAKE_CURRENT_SOURCE_DIR}/Implement/common")
target_link_libraries(xray_generation PUBLIC Rigel::Core Rigel::Rad Rigel::Sim Rigel::ImageProcessing xray_dataset_paths)
target_link_directories(xray_generation PUBLIC "${RIGEL_ROOT}/lib")
target_compile_definitions(xray_generation PUBLIC NOMINMAX WIN32_LEAN_AND_MEAN XRAY_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
target_compile_options(xray_generation PUBLIC /utf-8 /W4 /permissive- /external:anglebrackets /external:W0)
target_compile_options(xray_generation PUBLIC "$<$<CONFIG:Release>:/Zi>")
target_link_options(xray_generation INTERFACE "$<$<CONFIG:Release>:/DEBUG:FULL;/OPT:REF;/OPT:ICF>")
add_executable(data_generation Implement/data_generation/Main.cpp)
target_link_libraries(data_generation PRIVATE xray_generation)
target_link_libraries(xray_pipeline PRIVATE xray_generation)

add_library(xray_preprocessing STATIC Implement/preprocessing/Preprocessing.cpp)
target_include_directories(xray_preprocessing PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/Implement/preprocessing" "${CMAKE_CURRENT_SOURCE_DIR}/Implement/common")
target_link_libraries(xray_preprocessing PUBLIC
    Rigel::Core Rigel::Base Rigel::ImageProcessing xray_dataset_paths)
target_link_directories(xray_preprocessing PUBLIC "${RIGEL_ROOT}/lib")
target_compile_definitions(xray_preprocessing PUBLIC NOMINMAX WIN32_LEAN_AND_MEAN XRAY_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
target_compile_options(xray_preprocessing PUBLIC /utf-8 /W4 /permissive- /external:anglebrackets /external:W0)
target_compile_options(xray_preprocessing PUBLIC "$<$<CONFIG:Release>:/Zi>")
target_link_options(xray_preprocessing INTERFACE "$<$<CONFIG:Release>:/DEBUG:FULL;/OPT:REF;/OPT:ICF>")
add_executable(preprocessing Implement/preprocessing/Main.cpp)
target_link_libraries(preprocessing PRIVATE xray_preprocessing)

add_library(xray_analysis STATIC Implement/analysis_visualization/Analysis.cpp)
target_include_directories(xray_analysis PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/Implement/analysis_visualization")
target_link_libraries(xray_analysis PUBLIC xray_generation Rigel::ImageProcessing)
add_executable(analysis_visualization Implement/analysis_visualization/Main.cpp)
target_link_libraries(analysis_visualization PRIVATE xray_analysis)

stage_sdk_runtime(method1 method2 data_generation preprocessing volume_generation analysis_visualization)

include(CTest)
if(BUILD_TESTING)
    add_executable(material_rotation_tests Tests/MaterialRotationTests.cpp)
    target_link_libraries(material_rotation_tests PRIVATE xray_generation)
    add_dependencies(material_rotation_tests stage_sdk_runtime)
    add_test(NAME material_volume_rotation COMMAND material_rotation_tests)
    add_executable(volume_generation_tests Tests/VolumeGenerationTests.cpp)
    target_link_libraries(volume_generation_tests PRIVATE xray_volume_generation)
    add_dependencies(volume_generation_tests stage_sdk_runtime)
    add_test(NAME volume_generation_voxel_rounding
        COMMAND volume_generation_tests "${CMAKE_BINARY_DIR}/volume_generation_test_outputs")
    add_executable(training_tests Tests/TrainingTests.cpp Tests/TrainingGeometryTests.cpp Tests/AngleModelTests.cpp
        Tests/AngleSegmentationTests.cpp)
    target_link_libraries(training_tests PRIVATE xray_pipeline)
    add_dependencies(training_tests stage_sdk_runtime)
    add_test(NAME training_data COMMAND training_tests "${CMAKE_BINARY_DIR}/training_test_outputs")
    add_executable(fusion_tests Tests/FusionTests.cpp)
    target_link_libraries(fusion_tests PRIVATE xray_pipeline)
    add_dependencies(fusion_tests stage_sdk_runtime)
    add_test(NAME fusion_normalized_fov COMMAND fusion_tests)
    if(Python3_Interpreter_FOUND)
        add_test(NAME method3_help COMMAND method3 --help)
        add_test(NAME method4_help COMMAND method4 --help)
        execute_process(
            COMMAND "${Python3_EXECUTABLE}" -c "import numpy, PIL, torch, torchvision"
            RESULT_VARIABLE XRAY_LEARNING_DEPENDENCIES OUTPUT_QUIET ERROR_QUIET)
        if(XRAY_LEARNING_DEPENDENCIES EQUAL 0)
            add_test(NAME multiview_rcnn
                COMMAND "${Python3_EXECUTABLE}" -m unittest discover -s Tests -p "test_multiview*.py")
            set_tests_properties(multiview_rcnn PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
        endif()
    endif()
endif()
