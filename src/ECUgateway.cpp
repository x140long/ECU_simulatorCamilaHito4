#include "ECUgateway.h"
#include <algorithm>

namespace{
    // Cuántos ciclos sin dato aguantamos antes de marcar un sensor inválido.
    // Tiene que ser menor que la duración del silencio del simulador (6).
    const int LIMITE_CICLOS = 3;
}
ECUGateway::ECUGateway()
{
    //                  nombre           unidad  min    max     límite
    sensores.push_back(Sensor("Velocidad",      "km/h", 0.0,   250.0,  LIMITE_CICLOS));
    sensores.push_back(Sensor("RPM",            "rpm",  0.0,   7000.0, LIMITE_CICLOS));
    sensores.push_back(Sensor("Temperatura",    "C",    0.0,   110.0,  LIMITE_CICLOS));
    sensores.push_back(Sensor("Bateria",        "V",    11.0,  15.0,   LIMITE_CICLOS));
    sensores.push_back(Sensor("Presion aceite", "bar",  0.5,   6.0,    LIMITE_CICLOS));
}

void ECUGateway::procesarSenal(const std::string& nombre,
                               const SenalSimulada& senal)
{
    auto encontrado = std::find_if(
        sensores.begin(),
        sensores.end(),
        [&](const Sensor& sensor)
        {
            return sensor.obtenerNombre() ==nombre;
        });

    if (encontrado == sensores.end())
    {
        return;
    }

    if (senal.llego)
    {
        encontrado->actualizar(senal.valor);
    }
    else
    {
        encontrado-> registrarCiclosSinActualizacion();
    }
}
void ECUGateway::recibir(const SalidaSimulador& salida)
{
    procesarSenal("Velocidad",      salida.velocidad);
    procesarSenal("RPM",            salida.rpm);
    procesarSenal("Temperatura",    salida.temperatura);
    procesarSenal("Bateria",        salida.bateria);
    procesarSenal("Presion aceite", salida.presionAceite);
}
const Sensor* ECUGateway::buscarSensor(const std::string& nombre) const
{
    auto encontrado = std::find_if(
        sensores.begin(),
        sensores.end(),
        [&](const Sensor& sensor)
        {
            return sensor.obtenerNombre() == nombre;
        });

    if (encontrado == sensores.end())
    {
        return nullptr;
    }

    return &(*encontrado);
}
const std::vector<Sensor>& ECUGateway::obtenerSensores() const
{
    return sensores;
}

int ECUGateway::contarInvalidos() const
{
    return static_cast<int>(std::count_if(
        sensores.begin(),
        sensores.end(),
        [](const Sensor& sensor)
        {
            return !sensor.esValido();
        }));
}




