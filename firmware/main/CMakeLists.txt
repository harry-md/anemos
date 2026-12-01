idf_component_register(
        SRCS "anemos.c"
        INCLUDE_DIRS "."
        PRIV_REQUIRES auto_controller fan_controller
)