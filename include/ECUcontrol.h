#pragma once
#include <string>
#include "ECUgateway.h"
enum class EstadoECU
{
    INIT,
    SELF_TEST,
    OPERATIONAL,
    DEGRADED,
    SAFE_STATE
};
class ECUControl
{
private:
    EstadoECU estado;
    int ciclosEnEstado;
    std::string motivo;

    void cambiarEstado(EstadoECU nuevoEstado);
    EstadoECU evaluarSenales(const ECUGateway& gateway);

public:
    ECUControl();

    void ejecutar(const ECUGateway& gateway);

    EstadoECU obtenerEstado() const;
    std::string obtenerNombreEstado() const;
    std::string obtenerMotivo() const;
};