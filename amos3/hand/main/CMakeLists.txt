set(srcs "main.c")
set(reqs esp_wifi esp_event esp_timer nvs_flash esp_driver_gpio esp_driver_tsens)
if(IDF_TARGET STREQUAL "esp32") # the T4 and its screen
    list(APPEND srcs "face.c")
    list(APPEND reqs esp_driver_spi esp_lcd)
endif()
idf_component_register(SRCS ${srcs} PRIV_REQUIRES ${reqs})
