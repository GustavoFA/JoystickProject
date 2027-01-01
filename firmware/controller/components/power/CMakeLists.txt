idf_component_register(SRCS "power.c"
                       INCLUDE_DIRS "include"
                       REQUIRES board esp_driver_gpio esp_hw_support esp_system)

target_compile_options(${COMPONENT_LIB} PRIVATE -Wall -Wextra -Werror)
