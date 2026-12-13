#pragma once 

#include <random>

struct SenalSimulada
{
   double valor;
   bool llego;

};

struct SalidaSimulador
{
    SenalSimulada velocidad;
    SenalSimulada rpm;
    SenalSimulada temperatura;
    SenalSimulada bateria;
    SenalSimulada presionAceite;
};

class VehicleSimulator
{
private:
    std::mt19937 generador;
    std::normal_distribution<double> ruido;
    std ::uniform_real_distribution<double> uniforme;
   
    double acelerador;
    double velocidad;
    double rpm;
    double temperatura;
    double bateria;
    double presionAceite;

    int ciclosSilencio[5];
    SenalSimulada aplicarFallas( double valorReal, int indice );

public:

    VehicleSimulator();
    SalidaSimulador avanzar();
};



