#ifndef VALORINVALIDO_H
#define VALORINVALIDO_H

#include <Arduino.h>

class ValorInvalido {
public:
    ValorInvalido(const String& mensaje) : mensaje_(mensaje) {}

    const char* what() const {
        return mensaje_.c_str();
    }

private:
    String mensaje_;
};

#endif
