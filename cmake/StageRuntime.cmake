# file(COPY) preserves timestamps and skips unchanged files on incremental builds.
file(MAKE_DIRECTORY "${OUTPUT_DIR}")
file(COPY "${RIGEL_BIN}/" DESTINATION "${OUTPUT_DIR}")
file(COPY "${NEUROR_BIN}/" DESTINATION "${OUTPUT_DIR}")
# Match the reference application's runtime policy: use the installed MSVC runtime.
# These files are SDK copies in the CMake target's generated runtime directory.
file(REMOVE
    "${OUTPUT_DIR}/msvcp140.dll"
    "${OUTPUT_DIR}/vcomp140.dll"
    "${OUTPUT_DIR}/vcruntime140.dll"
    "${OUTPUT_DIR}/vcruntime140_1.dll"
)
