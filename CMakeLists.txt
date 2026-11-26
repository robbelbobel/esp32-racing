cmake_minimum_required(VERSION 4.4.0)

find_package(Zephyr)
project(esp32-racing)

target_include_directories(app PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/assets ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_sources(app PRIVATE src/main.c src/render/render.c src/car/car.c src/game/game.c assets/cars/bobcar/bobcar.c src/menu/menu.c)