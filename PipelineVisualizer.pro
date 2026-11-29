QT += widgets

CONFIG += c++17

msvc: QMAKE_CXXFLAGS += /utf-8

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    core/Cpu.cpp \
    core/Instruction.cpp \
    core/Memory.cpp \
    core/ProgramLoader.cpp \
    core/RegisterFile.cpp \
    gui/Visualizer.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    core/Cpu.h \
    core/Instruction.h \
    core/Memory.h \
    core/ProgramLoader.h \
    core/RegisterFile.h \
    core/Types.h \
    gui/Visualizer.h \
    mainwindow.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    .gitignore \
    programs/test1.txt
