#include "ECUcontrol.h"

namespace
{
    // Cuántos ciclos dura cada fase de arranque (como en tu diagrama)
    const int CICLOS_INIT = 2;
    const int CICLOS_SELF_TEST = 4;
}

ECUControl::ECUControl()
    : estado(EstadoECU::INIT),
      ciclosEnEstado(0),
      motivo("Inicializando")
{
}

void ECUControl::cambiarEstado(EstadoECU nuevoEstado)
{
    estado = nuevoEstado;
    ciclosEnEstado = 0;
}

EstadoECU ECUControl::evaluarSenales(const ECUGateway& gateway)
{
    std::string criticasInvalidas;
    std::string menoresInvalidas;

    for (const Sensor& sensor : gateway.obtenerSensores())
    {
        if (sensor.esValido())
        {
            continue;
        }

        const std::string& nombre = sensor.obtenerNombre();

        // Señales críticas: temperatura y presión de aceite
        if (nombre == "Temperatura" || nombre == "Presion aceite")
        {
            if (!criticasInvalidas.empty())
            {
                criticasInvalidas += ", ";
            }
            criticasInvalidas += nombre;
        }
        else
        {
            if (!menoresInvalidas.empty())
            {
                menoresInvalidas += ", ";
            }
            menoresInvalidas += nombre;
        }
    }

    if (!criticasInvalidas.empty())
    {
        motivo = "Falla critica: " + criticasInvalidas;
        return EstadoECU::SAFE_STATE;
    }

    if (!menoresInvalidas.empty())
    {
        motivo = "Falla menor: " + menoresInvalidas;
        return EstadoECU::DEGRADED;
    }

    motivo = "Todas las senales validas";
    return EstadoECU::OPERATIONAL;
}

void ECUControl::ejecutar(const ECUGateway& gateway)
{
    ciclosEnEstado++;

    switch (estado)
    {
        case EstadoECU::INIT:
            motivo = "Inicializando";
            if (ciclosEnEstado >= CICLOS_INIT)
            {
                cambiarEstado(EstadoECU::SELF_TEST);
            }
            break;

        case EstadoECU::SELF_TEST:
            motivo = "Autodiagnostico";
            if (ciclosEnEstado >= CICLOS_SELF_TEST)
            {
                cambiarEstado(evaluarSenales(gateway));
            }
            break;

        case EstadoECU::OPERATIONAL:
        case EstadoECU::DEGRADED:
        case EstadoECU::SAFE_STATE:
        {
            EstadoECU nuevoEstado = evaluarSenales(gateway);
            if (nuevoEstado != estado)
            {
                cambiarEstado(nuevoEstado);
            }
            break;
        }
    }
}

EstadoECU ECUControl::obtenerEstado() const
{
    return estado;
}

std::string ECUControl::obtenerNombreEstado() const
{
    switch (estado)
    {
        case EstadoECU::INIT:        return "INIT";
        case EstadoECU::SELF_TEST:   return "SELF_TEST";
        case EstadoECU::OPERATIONAL: return "OPERATIONAL";
        case EstadoECU::DEGRADED:    return "DEGRADED";
        case EstadoECU::SAFE_STATE:  return "SAFE_STATE";
    }
    return "DESCONOCIDO";
}

std::string ECUControl::obtenerMotivo() const
{
    return motivo;
}
