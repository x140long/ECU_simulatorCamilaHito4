#pragma once
#include <string>

class Sensor 
{
  private:
  std::string nombre;
  std::string unidad;
  double valor;
  double minimo;
  double maximo;
  bool valido;
  int ciclosSinActualizar;
  int limiteCiclos;

  void validar();

    public:
    Sensor (const std::string& nombre,
            const std::string& unidad,
            double minimo,
            double maximo,
            int limiteCiclos);

            void actualizar(double nuevoValor);
            void registrarCiclosSinActualizacion();

            std::string obtenerNombre() const;
            std::string obtenerUnidad() const;
            double obtenerValor() const;
            bool esValido() const;

    };
