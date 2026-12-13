#include "sensor.h"

Sensor::Sensor(const std::string& nombre,
               const std::string& unidad,
               double minimo,
               double maximo,
               int limiteCiclos)
    : nombre (nombre),
      unidad(unidad),
      valor(0.0),
      minimo(minimo),
      maximo(maximo),
      valido(false),
      ciclosSinActualizar(0),
      limiteCiclos(limiteCiclos)
      {

      }

      void Sensor ::validar()
      {
        valido = (valor>= minimo && valor<= maximo );

      }

      void Sensor :: actualizar (double nuevoValor)
      {
        valor =nuevoValor;
        ciclosSinActualizar = 0;
        validar();
      }
      void Sensor::registrarCiclosSinActualizacion(){
        ciclosSinActualizar ++;
        if (ciclosSinActualizar > limiteCiclos){
            valido=false;

        }
      }

      std :: string Sensor:: obtenerNombre () const 
      {
        return nombre;

      }

      std:: string Sensor::obtenerUnidad() const{
        return unidad;
      }

      double Sensor::obtenerValor() const
        {
            return valor;
        }

        bool Sensor::esValido() const
        {
            return valido;
     }
