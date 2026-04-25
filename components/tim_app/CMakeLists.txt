idf_component_register(SRCS "tim_app.c"
                    INCLUDE_DIRS "."
                    REQUIRES driver
                    REQUIRES esp_timer)
