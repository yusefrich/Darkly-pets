add_definitions(-DTRANSLATION_DOMAIN="darkly_kwin_deco")

################# configuration #################
configure_file(config-darkly.h.cmake ${CMAKE_CURRENT_BINARY_DIR}/config-darkly.h )

################# includes #################
include_directories(${CMAKE_SOURCE_DIR}/libdarklycommon)
include_directories(${CMAKE_BINARY_DIR}/libdarklycommon)

################# newt target #################
### plugin classes
set(darklydecoration_SRCS
    pets.qrc
    pet.cpp
    darklybutton.cpp
    darklydecoration.cpp
    darklyeffectloader.cpp
    darklyexceptionlist.cpp
    darklysettingsprovider.cpp
)
### build library
kconfig_add_kcfg_files(darklydecoration_SRCS darklysettings.kcfgc)
add_library(darklydecoration MODULE
    ${darklydecoration_SRCS}
)

set_target_properties(darklydecoration PROPERTIES
    AUTORCC ON
    OUTPUT_NAME org.kde.darklypets
)

target_link_libraries(darklydecoration
     PRIVATE
        darklycommon6
        KF6::CoreAddons
        KF6::ConfigWidgets
        KF6::GuiAddons
        KF6::I18n
        KF6::IconThemes
        KF6::WindowSystem
        Qt6::DBus
        KWin::kwin
        KDecoration3::KDecoration
)
install(TARGETS darklydecoration DESTINATION ${KDE_INSTALL_PLUGINDIR}/${KDECORATION_PLUGIN_DIR})
