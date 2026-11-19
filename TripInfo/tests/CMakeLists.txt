qt_add_executable(tst_roadworks
    tst_roadworks.cpp
)

target_link_libraries(tst_roadworks
    PRIVATE
        tripinfo_core
        Qt6::Test
)

add_test(NAME tst_roadworks COMMAND tst_roadworks)

qt_add_executable(tst_weatherapi
    tst_weatherapi.cpp
)

target_link_libraries(tst_weatherapi
    PRIVATE
        tripinfo_core
        Qt6::Test
)

add_test(NAME tst_weatherapi COMMAND tst_weatherapi)