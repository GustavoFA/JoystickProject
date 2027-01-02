idf_component_register(SRCS "buttons.c"
                       INCLUDE_DIRS "include"
                       REQUIRES board gamepad_report esp_driver_gpio)

target_compile_options(${COMPONENT_LIB} PRIVATE -Wall -Wextra -Werror)
