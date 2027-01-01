idf_component_register(SRCS "sticks.c"
                       INCLUDE_DIRS "include"
                       REQUIRES board esp_adc esp_rom)

target_compile_options(${COMPONENT_LIB} PRIVATE -Wall -Wextra -Werror)
