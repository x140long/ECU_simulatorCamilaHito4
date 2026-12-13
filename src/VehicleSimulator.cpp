#include "VehicleSimulator.h"

namespace {
     // Probabilidad de que una señal empiece una falla en un ciclo
    const double PROBABILIDAD_FALLA = 0.01;

    // Cuántos ciclos seguidos deja de llegar una señal cuando falla
    const int DURACION_SILENCIO = 6;
}

VehicleSimulator :: VehicleSimulator()
    : generador(12345),
      ruido(0.0, 1.0),
      uniforme(0.0, 1.0),
      acelerador(0.2),
      velocidad(0.0),
      rpm(800.0),
      temperatura(60.0),
      bateria(13.8),
      presionAceite(1.5),
      ciclosSilencio{0, 0, 0, 0, 0}
{
}

SenalSimulada VehicleSimulator::aplicarFallas(double valorReal ,int indice)
{
// Si la señal está "en silencio", no llega nada
    if (ciclosSilencio[indice] > 0)
    {
        ciclosSilencio[indice]--;
        return {0.0, false};
    }

 double sorteo = uniforme(generador);

    // Falla tipo 1: la señal deja de llegar varios ciclos
    if (sorteo < PROBABILIDAD_FALLA)
    {
        ciclosSilencio[indice] = DURACION_SILENCIO - 1;
        return {0.0, false};
    }

    // Falla tipo 2: llega un valor absurdo (fuera de rango)
    if (sorteo < 2 * PROBABILIDAD_FALLA)
    {
        return {valorReal * 10.0 + 500.0, true};
    }
    // Caso normal
    return {valorReal, true};
 }

 SalidaSimulador VehicleSimulator::avanzar()
{
    // 1. El acelerador sube o baja un poco al azar (entre 0 y 1)
    acelerador += (uniforme(generador) - 0.5) * 0.16;
    if (acelerador < 0.0) acelerador = 0.0;
    if (acelerador > 1.0) acelerador = 1.0;

    // 2. Las RPM persiguen un objetivo que depende del acelerador
    double rpmObjetivo = 800.0 + acelerador * 5200.0;
    rpm += (rpmObjetivo - rpm) * 0.3 + ruido(generador) * 20.0;

    // 3. La velocidad depende de las RPM
    double velocidadObjetivo = rpm / 6000.0 * 180.0;
    velocidad += (velocidadObjetivo - velocidad) * 0.1 + ruido(generador) * 0.5;
    if (velocidad < 0.0) velocidad = 0.0;

    // 4. La temperatura sube lento cuando se exige más al motor
    double temperaturaObjetivo = 80.0 + acelerador * 15.0;
    temperatura += (temperaturaObjetivo - temperatura) * 0.05
                   + ruido(generador) * 0.2;

    // 5. El voltaje de la batería casi no cambia
    bateria = 13.8 + ruido(generador) * 0.05;

    // 6. La presión de aceite aumenta con las RPM
    presionAceite = 1.5 + rpm / 6000.0 * 3.0 + ruido(generador) * 0.05;

    // 7. Cada señal pasa por el filtro de fallas antes de salir
    SalidaSimulador salida;
    salida.velocidad     = aplicarFallas(velocidad, 0);
    salida.rpm           = aplicarFallas(rpm, 1);
    salida.temperatura   = aplicarFallas(temperatura, 2);
    salida.bateria       = aplicarFallas(bateria, 3);
    salida.presionAceite = aplicarFallas(presionAceite, 4);

    return salida;
}
