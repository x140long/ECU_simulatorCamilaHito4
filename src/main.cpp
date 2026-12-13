#include <chrono>
#include <thread>

#include "VehicleSimulator.h"
#include "ECUgateway.h"
#include "ECUcontrol.h"
#include "dashboard.h"

int main()
{
    VehicleSimulator simulador;
    ECUGateway gateway;
    ECUControl control;
    Dashboard dashboard;
     const int TOTAL_CICLOS = 80;

    for (int ciclo = 1; ciclo <= TOTAL_CICLOS; ciclo++)
    {
        // 1. El vehículo genera las señales de este ciclo
        SalidaSimulador salida = simulador.avanzar();

        // 2. La Gateway recibe y valida las señales
        gateway.recibir(salida);

        // 3. La ECU de Control lee la Gateway y decide el estado
        control.ejecutar(gateway);

        // 4. El Dashboard muestra los resultados
        dashboard.mostrar(gateway, control, ciclo);

        // 5. Esperar antes del siguiente ciclo
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    return 0;
}