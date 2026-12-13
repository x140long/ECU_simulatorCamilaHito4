#include "dashboard.h"
#include <iomanip>
#include <iostream>

void Dashboard::mostrar(const ECUGateway& gateway,
                        const ECUControl& control,
                        int ciclo) const
{

std::cout << "============================================\n";
    std::cout << "ECU GATEWAY / CONTROL          Ciclo " << ciclo << "\n";
    std::cout << "============================================\n";

    // Un solo decimal en los números
    std::cout << std::fixed << std::setprecision(2);

    // Estado de las señales (lo que reporta la Gateway)
    for (const Sensor& sensor : gateway.obtenerSensores())
    {
        std::cout << std::left  << std::setw(16) << sensor.obtenerNombre()
                  << std::right << std::setw(8)  << sensor.obtenerValor()
                  << " "
                  << std::left  << std::setw(6)  << sensor.obtenerUnidad()
                  << (sensor.esValido() ? "VALIDA" : "INVALIDA")
                  << "\n";

}
 std::cout << "--------------------------------------------\n";
    std::cout << "Senales invalidas: " << gateway.contarInvalidos() << "\n";

    // Estado de la ECU de Control (lo que decide el control)
    std::cout << "ECU CONTROL: " << control.obtenerNombreEstado() << "\n";
    std::cout << "Motivo: " << control.obtenerMotivo() << "\n";
    std::cout << "============================================\n\n";
}





