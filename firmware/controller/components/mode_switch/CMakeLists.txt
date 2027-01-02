idf_component_register(SRCS "mode_switch.c"
                       INCLUDE_DIRS "include"
                       REQUIRES board esp_driver_gpio esp_rom)

target_compile_options(${COMPONENT_LIB} PRIVATE -Wall -Wextra -Werror)
