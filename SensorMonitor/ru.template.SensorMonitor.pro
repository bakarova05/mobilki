QT += sql

TARGET = ru.template.SensorMonitor

CONFIG += auroraapp

SOURCES += \
    src/main.cpp

DISTFILES += \
    qml/SensorMonitor.qml \
    qml/cover/DefaultCoverPage.qml \
    qml/pages/AboutPage.qml \
    qml/pages/MainPage.qml \
    qml/pages/LogsPage.qml

AURORAAPP_ICONS = 86x86 108x108 128x128 172x172

CONFIG += auroraapp_i18n

TRANSLATIONS += \
    translations/ru.template.SensorMonitor.ts \
    translations/ru.template.SensorMonitor-ru.ts
