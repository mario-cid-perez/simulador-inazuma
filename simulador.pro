
TEMPLATE = app
QT += widgets
FORMS += simulador.ui selectteam.ui
HEADERS += MyForm.h QtextEditStream.h partido.hh jugador.hh equipo.hh selectteam.h
SOURCES += main.cpp MyForm.cpp QtextEditStream.cpp partido.cc jugador.cc equipo.cc selectteam.cpp
RC_FILE = app_icon.rc