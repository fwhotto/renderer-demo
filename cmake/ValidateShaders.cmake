if(NOT DEFINED GLSLC OR NOT DEFINED SPIRV_VAL OR NOT DEFINED SHADER_SRC OR NOT DEFINED SHADER_TMP)
    message(FATAL_ERROR "GLSLC, SPIRV_VAL, SHADER_SRC, and SHADER_TMP are required")
endif()

file(MAKE_DIRECTORY "${SHADER_TMP}")

set(_shader_stages vert frag)

foreach(_stage IN LISTS _shader_stages)
    set(_input "${SHADER_SRC}/volume.${_stage}")
    set(_output "${SHADER_TMP}/volume.${_stage}.spv")

    execute_process(
        COMMAND "${GLSLC}" "-fshader-stage=${_stage}" "${_input}" -o "${_output}"
        RESULT_VARIABLE _compile_result
        OUTPUT_VARIABLE _compile_output
        ERROR_VARIABLE _compile_error
    )
    if(NOT _compile_result EQUAL 0)
        message(FATAL_ERROR "Shader compile failed for ${_input}: ${_compile_output}${_compile_error}")
    endif()

    execute_process(
        COMMAND "${SPIRV_VAL}" "${_output}"
        RESULT_VARIABLE _validate_result
        OUTPUT_VARIABLE _validate_output
        ERROR_VARIABLE _validate_error
    )
    if(NOT _validate_result EQUAL 0)
        message(FATAL_ERROR "SPIR-V validation failed for ${_input}: ${_validate_output}${_validate_error}")
    endif()
endforeach()
