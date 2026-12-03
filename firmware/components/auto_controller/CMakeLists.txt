idf_component_register(
        SRCS "auto.c" "auto_policy.c" "handle_auto.c" "motion_tracker.c"
             "pir_sensor.c" "temperature_sensor.c"
        INCLUDE_DIRS "."
        PRIV_REQUIRES esp_driver_gpio esp_timer esp-idf-lib__dht fan_controller
)
