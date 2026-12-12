cmake_minimum_required(VERSION 3.10)

project(OnlineFoodOrderingSystem VERSION 1.0 LANGUAGES CXX)

# ---- C++17, no compiler-specific extensions ----
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# ---- Warnings ----
if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# ---- Core library: all classes except main() ----
add_library(food_ordering_core STATIC
    src/Burger.cpp
    src/Pizza.cpp
    src/MealDecorator.cpp
    src/CheeseDecorator.cpp
    src/SauceDecorator.cpp
    src/DrinkDecorator.cpp
    src/Formatting.cpp
    src/CardPayment.cpp
    src/CashPayment.cpp
    src/WalletPayment.cpp
    src/OrderState.cpp
    src/PlacedState.cpp
    src/PreparingState.cpp
    src/OutForDeliveryState.cpp
    src/DeliveredState.cpp
    src/CustomerObserver.cpp
    src/KitchenObserver.cpp
    src/Order.cpp
    src/ConsoleApp.cpp
)
target_include_directories(food_ordering_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

# ---- Interactive console application ----
add_executable(FoodOrderingApp src/main.cpp)
target_link_libraries(FoodOrderingApp PRIVATE food_ordering_core)

# ---- Local browser UI backed by the same C++ domain classes ----
add_executable(FoodOrderingWebServer src/WebServer.cpp)
target_link_libraries(FoodOrderingWebServer PRIVATE food_ordering_core)
if(WIN32)
    target_link_libraries(FoodOrderingWebServer PRIVATE ws2_32)
endif()
add_custom_target(FoodOrderingWebAssets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_CURRENT_SOURCE_DIR}/web ${CMAKE_BINARY_DIR}/web
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_CURRENT_SOURCE_DIR}/web ${CMAKE_BINARY_DIR}/$<CONFIG>/web
)
add_dependencies(FoodOrderingWebServer FoodOrderingWebAssets)

# ---- Automated tests ----
add_executable(FoodOrderingTests tests/test_main.cpp)
target_include_directories(FoodOrderingTests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tests)
target_link_libraries(FoodOrderingTests PRIVATE food_ordering_core)

enable_testing()
add_test(NAME AllUnitAndIntegrationTests COMMAND FoodOrderingTests)
