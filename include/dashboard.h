#pragma once

#include "ECUgateway.h"
#include"ECUcontrol.h"

class Dashboard
{
    public: void mostrar(const ECUGateway&gateway,
                        const ECUControl& control,
                        int ciclo) const;

};

