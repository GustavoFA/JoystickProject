idf_component_register(SRCS "leds.c"
                       INCLUDE_DIRS "include"
                       REQUIRES board esp_driver_ledc esp_timer)

target_compile_options(${COMPONENT_LIB} PRIVATE -Wall -Wextra -Werror)
