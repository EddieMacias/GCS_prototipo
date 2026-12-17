cmake_minimum_required(VERSION 3.16)

project(miniGcs VERSION 0.20.5 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)
# Opcional: si está instalado, la pestaña Comunicaciones lista los puertos serie
find_package(Qt6 QUIET COMPONENTS SerialPort)
find_package(Qt6 QUIET COMPONENTS Multimedia)

qt_add_executable(miniGcs
    MANUAL_FINALIZATION
    main.cpp
    mainwindow.h mainwindow.cpp mainwindow.ui
    mapwidget.h mapwidget.cpp
    iconougv.h iconougv.cpp
    ubicacionpc.h ubicacionpc.cpp
    fuentesmapa.h
    puntomision.h
    modeloelevacion.h modeloelevacion.cpp
    figuraugvwidget.h figuraugvwidget.cpp
    figuraquadwidget.h figuraquadwidget.cpp
    formulariojson.h
    comunicacioneswidget.h comunicacioneswidget.cpp
    pruebaxbee.h pruebaxbee.cpp
    estilocompacto.h
    plataformawidget.h plataformawidget.cpp plataformawidget.ui
    plataformauavwidget.h plataformauavwidget.cpp plataformauavwidget.ui
    operacionwidget.h operacionwidget.cpp operacionwidget.ui
    camarawidget.h camarawidget.cpp
    tema.h tema.cpp
    navegacion.h navegacion.cpp
    vistavideo.h vistavideo.cpp
    logindialog.h logindialog.cpp
    muestracontrol.h
    scopewidget.h scopewidget.cpp
    graficaswidget.h graficaswidget.cpp graficaswidget.ui
    mapaslamwidget.h mapaslamwidget.cpp
    slamwidget.h slamwidget.cpp slamwidget.ui
    saludsistema.h saludsistema.cpp
    checklistmision.h checklistmision.cpp
    sintonizacionganancias.h sintonizacionganancias.cpp
    semaforowidget.h semaforowidget.cpp
    saludsistemawidget.h saludsistemawidget.cpp
    checklistwidget.h checklistwidget.cpp
    telemetriavehiculo.h
    simuladorugv.h simuladorugv.cpp
    simuladorsintonizacion.h simuladorsintonizacion.cpp
    graficarespuesta.h graficarespuesta.cpp
    logwidget.h logwidget.cpp
    logtramas.h logtramas.cpp
    reportelog.h reportelog.cpp
    sintonizacionwidget.h sintonizacionwidget.cpp
)

# Imágenes incluidas dentro del programa (sistema de recursos de Qt)
qt_add_resources(miniGcs "imagenes"
    PREFIX "/"
    FILES
        imagenes/presentacion.png
        imagenes/ugv_plano.png
        imagenes/ugv_geometria.png
        imagenes/logo_grifo.png
        imagenes/login_grifo.jpg
        imagenes/sin_video.jpg
)

# Formato de las tramas del log del UGV ($GU…, ICD 4.12)
qt_add_resources(miniGcs "formatos"
    PREFIX "/"
    FILES
        formatos/grifo_ugv.json
)

target_link_libraries(miniGcs PRIVATE Qt6::Widgets Qt6::Network)

# Windows con MSVC: los archivos del proyecto están en UTF-8 (tildes, °, →, ●...).
# Sin /utf-8, MSVC los lee como Windows-1252 y los textos salen mal ("MisiÃ³n").
# MinGW, GCC y Clang ya usan UTF-8 por defecto.
if(MSVC)
    target_compile_options(miniGcs PRIVATE /utf-8)
endif()

if(TARGET Qt6::SerialPort)
    target_link_libraries(miniGcs PRIVATE Qt6::SerialPort)
    target_compile_definitions(miniGcs PRIVATE GRIFO_SERIAL)
    message(STATUS "GRIFO: Qt Serial Port encontrado, se listarán los puertos serie")
else()
    message(STATUS "GRIFO: Qt Serial Port no instalado, la lista de puertos quedará vacía")
endif()

# Video de la cámara (opcional): sin Qt Multimedia, la pestaña Cámara avisa y no reproduce
if(TARGET Qt6::Multimedia)
    target_link_libraries(miniGcs PRIVATE Qt6::Multimedia)
    target_compile_definitions(miniGcs PRIVATE GRIFO_VIDEO)
    message(STATUS "GRIFO: Qt Multimedia encontrado, la pestaña Cámara reproducirá video")
else()
    message(STATUS "GRIFO: Qt Multimedia no instalado, la pestaña Cámara no reproducirá video")
endif()

set_target_properties(miniGcs PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS miniGcs
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

qt_finalize_executable(miniGcs)
