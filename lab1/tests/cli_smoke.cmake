execute_process(
    COMMAND "${APP}"
    INPUT_FILE "${SCRIPT}"
    OUTPUT_VARIABLE output
    ERROR_VARIABLE errors
    RESULT_VARIABLE result
    TIMEOUT 10
    ENCODING UTF-8
)
if(NOT result EQUAL 0)
    message(FATAL_ERROR "CLI returned ${result}: ${errors}")
endif()
foreach(expected "Ширина: 2, высота: 3" "Мощность булеана: 4")
    string(FIND "${output}" "${expected}" position)
    if(position EQUAL -1)
        message(FATAL_ERROR "CLI output missing: ${expected}")
    endif()
endforeach()
