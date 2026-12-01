idf_component_register(
        SRCS "auto.c"
        INCLUDE_DIRS "."
        PRIV_REQUIRES esp_driver_gpio esp_timer esp-idf-lib__dht fan_controller
)