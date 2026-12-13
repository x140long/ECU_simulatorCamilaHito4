#pragma once 
#include <string>
#include <vector>
#include "sensor.h"
#include "VehicleSimulator.h"


class ECUGateway
{
    private :
        std::vector<Sensor> sensores;
        void procesarSenal( const std:: string& nombre,
                            const SenalSimulada& senal );
    public :
    ECUGateway();
    void recibir(const SalidaSimulador& salida);

    const Sensor* buscarSensor(const std :: string& nombre) const;
    const std:: vector<Sensor>& obtenerSensores () const;
    int contarInvalidos () const;
    

};