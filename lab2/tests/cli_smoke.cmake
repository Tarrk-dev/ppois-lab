execute_process(COMMAND "${APP}" INPUT_FILE "${SCRIPT}"
    RESULT_VARIABLE result OUTPUT_VARIABLE output ERROR_VARIABLE errors TIMEOUT 20 ENCODING UTF-8)
if(NOT result EQUAL 0)
    message(FATAL_ERROR "Console application failed: ${result}: ${errors}")
endif()
if(NOT output MATCHES "Устройство выдано" OR NOT output MATCHES "выручка 140"
        OR output MATCHES "Ошибка:")
    message(FATAL_ERROR "Unexpected console output: ${output}")
endif()
