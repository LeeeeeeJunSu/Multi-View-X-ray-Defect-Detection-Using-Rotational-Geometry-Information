if(CMAKE_SCRIPT_MODE_FILE)
    foreach(path_variable IN ITEMS RIGEL_BIN NEUROR_BIN OUTPUT_DIR)
        if(NOT DEFINED ${path_variable} OR "${${path_variable}}" STREQUAL "")
            message(FATAL_ERROR "Missing runtime staging path: ${path_variable}")
        endif()
    endforeach()
    # file(COPY) preserves timestamps and skips unchanged files on incremental builds.
    file(MAKE_DIRECTORY "${OUTPUT_DIR}")
    file(COPY "${RIGEL_BIN}/" DESTINATION "${OUTPUT_DIR}")
    file(COPY "${NEUROR_BIN}/" DESTINATION "${OUTPUT_DIR}")
    # Use the installed MSVC runtime instead of SDK copies in the generated directory.
    file(REMOVE
        "${OUTPUT_DIR}/msvcp140.dll"
        "${OUTPUT_DIR}/vcomp140.dll"
        "${OUTPUT_DIR}/vcruntime140.dll"
        "${OUTPUT_DIR}/vcruntime140_1.dll"
    )

    return()
endif()

if(NOT WIN32 OR NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "The bundled SDKs require Windows x64 and MSVC.")
endif()

set(RIGEL_ROOT "${CMAKE_SOURCE_DIR}/Third_Party/Rigel" CACHE PATH "Rigel 5.0 SDK root")
set(NEUROR_ROOT "${CMAKE_SOURCE_DIR}/Third_Party/NeuroR" CACHE PATH "NeuroR 5.0 SDK root")

function(add_rigel_target target_name library_name)
    foreach(suffix IN ITEMS _500_v142 _500d_v142)
        foreach(pair IN ITEMS "lib/${library_name}${suffix}.lib" "bin/${library_name}${suffix}.dll")
            if(NOT EXISTS "${RIGEL_ROOT}/${pair}")
                message(FATAL_ERROR "Missing Rigel SDK file: ${RIGEL_ROOT}/${pair}")
            endif()
        endforeach()
    endforeach()
    add_library(${target_name} SHARED IMPORTED GLOBAL)
    set_target_properties(${target_name} PROPERTIES
        IMPORTED_CONFIGURATIONS "Debug;Release"
        IMPORTED_IMPLIB_DEBUG "${RIGEL_ROOT}/lib/${library_name}_500d_v142.lib"
        IMPORTED_LOCATION_DEBUG "${RIGEL_ROOT}/bin/${library_name}_500d_v142.dll"
        IMPORTED_IMPLIB_RELEASE "${RIGEL_ROOT}/lib/${library_name}_500_v142.lib"
        IMPORTED_LOCATION_RELEASE "${RIGEL_ROOT}/bin/${library_name}_500_v142.dll"
        MAP_IMPORTED_CONFIG_RELWITHDEBINFO Release
        MAP_IMPORTED_CONFIG_MINSIZEREL Release
        INTERFACE_INCLUDE_DIRECTORIES "${RIGEL_ROOT}/include"
    )
endfunction()

add_rigel_target(Rigel::Core RigelCore)
add_rigel_target(Rigel::Base Rigel)
add_rigel_target(Rigel::ImageProcessing RigelImageProcessing)
add_rigel_target(Rigel::Rad RigelRad)

# RigelSim uses unversioned import library/DLL names in this vendor package.
foreach(path IN ITEMS include/RigelSim/XrayImageSimulation.h lib/RigelSim.lib lib/RigelSimd.lib
                      bin/RigelSim.dll bin/RigelSimd.dll)
    if(NOT EXISTS "${RIGEL_ROOT}/${path}")
        message(FATAL_ERROR "Missing RigelSim SDK file: ${RIGEL_ROOT}/${path}")
    endif()
endforeach()
add_library(Rigel::Sim SHARED IMPORTED GLOBAL)
set_target_properties(Rigel::Sim PROPERTIES
    IMPORTED_CONFIGURATIONS "Debug;Release"
    IMPORTED_IMPLIB_DEBUG "${RIGEL_ROOT}/lib/RigelSimd.lib"
    IMPORTED_LOCATION_DEBUG "${RIGEL_ROOT}/bin/RigelSimd.dll"
    IMPORTED_IMPLIB_RELEASE "${RIGEL_ROOT}/lib/RigelSim.lib"
    IMPORTED_LOCATION_RELEASE "${RIGEL_ROOT}/bin/RigelSim.dll"
    MAP_IMPORTED_CONFIG_RELWITHDEBINFO Release
    MAP_IMPORTED_CONFIG_MINSIZEREL Release
    INTERFACE_INCLUDE_DIRECTORIES "${RIGEL_ROOT}/include"
)

# The vendor package uses 'lnclude' (lowercase L), matching SEC-LinacX-Viewer.
if(EXISTS "${NEUROR_ROOT}/lnclude/nrt.h")
    set(NEUROR_INCLUDE_DIR "${NEUROR_ROOT}/lnclude")
elseif(EXISTS "${NEUROR_ROOT}/include/nrt.h")
    set(NEUROR_INCLUDE_DIR "${NEUROR_ROOT}/include")
else()
    message(FATAL_ERROR "Missing nrt.h under ${NEUROR_ROOT}")
endif()
foreach(path IN ITEMS lib/nrt.lib lib/nrt_d.lib bin/nrt.dll bin/nrt_d.dll)
    if(NOT EXISTS "${NEUROR_ROOT}/${path}")
        message(FATAL_ERROR "Missing NeuroR SDK file: ${NEUROR_ROOT}/${path}")
    endif()
endforeach()
add_library(NeuroR::Runtime SHARED IMPORTED GLOBAL)
set_target_properties(NeuroR::Runtime PROPERTIES
    IMPORTED_CONFIGURATIONS "Debug;Release"
    IMPORTED_IMPLIB_DEBUG "${NEUROR_ROOT}/lib/nrt_d.lib"
    IMPORTED_LOCATION_DEBUG "${NEUROR_ROOT}/bin/nrt_d.dll"
    IMPORTED_IMPLIB_RELEASE "${NEUROR_ROOT}/lib/nrt.lib"
    IMPORTED_LOCATION_RELEASE "${NEUROR_ROOT}/bin/nrt.dll"
    MAP_IMPORTED_CONFIG_RELWITHDEBINFO Release
    MAP_IMPORTED_CONFIG_MINSIZEREL Release
    INTERFACE_INCLUDE_DIRECTORIES "${NEUROR_INCLUDE_DIR}"
)

function(stage_sdk_runtime)
    # Applications share one runtime directory.
    add_custom_target(stage_sdk_runtime
        COMMAND ${CMAKE_COMMAND}
            "-DRIGEL_BIN=${RIGEL_ROOT}/bin"
            "-DNEUROR_BIN=${NEUROR_ROOT}/bin"
            "-DOUTPUT_DIR=$<TARGET_FILE_DIR:method1>"
            -P "${CMAKE_CURRENT_FUNCTION_LIST_FILE}"
        COMMENT "Staging Rigel and NeuroR runtime DLLs"
        VERBATIM
    )
    foreach(application IN LISTS ARGN)
        add_dependencies(${application} stage_sdk_runtime)
    endforeach()
endfunction()
