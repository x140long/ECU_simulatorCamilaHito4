# ECU_simulatorCamilaHito3

# ECU Simulator: Gateway + ECU de Control

## Integrantes
Camila

## Descripción

Simulador en C++ de dos unidades de control automotrices:

- **ECU Gateway**: recibe las señales del vehículo simulado, las almacena, las valida y supervisa que se actualicen.
- **ECU de Control**: lee las señales ya validadas por la Gateway, detecta fallas y ejecuta una máquina de estados.

Un **Dashboard** muestra por separado el estado de las señales y el estado de la ECU de Control.

## Arquitectura

Flujo de cada ciclo:

```
VehicleSimulator -> ECUGateway -> ECUControl -> Dashboard
```

| Clase | Responsabilidad |
|---|---|
| `Sensor` | Guarda una señal y sabe si es válida (por rango y por tiempo) |
| `VehicleSimulator` | Genera las señales de forma automática, con ruido y fallas ocasionales |
| `ECUGateway` | Almacena los sensores, valida rango y actualización, marca válida/inválida |
| `ECUControl` | Interpreta las señales, detecta fallas y ejecuta la máquina de estados |
| `Dashboard` | Muestra señales y estados de la ECU de Control |

La Gateway **no** controla el vehículo ni decide estados. La ECU de Control **no** valida señales, solo consulta lo que la Gateway reporta.

## Estructura de archivos

```
ECU_simulatorCamilaHito4/
|-- CMakeLists.txt
|-- README.md
|-- include/
|   |-- sensor.h
|   |-- VehicleSimulator.h
|   |-- ECUgateway.h
|   |-- ECUcontrol.h
|   `-- dashboard.h
`-- src/
    |-- main.cpp
    |-- sensor.cpp
    |-- VehicleSimulator.cpp
    |-- ECUgateway.cpp
    |-- ECUcontrol.cpp
    `-- dashboard.cpp

```
El código del sistema (todo menos `main.cpp`) se compila como la librería `ecu_core`.


## Señales implementadas

| Señal | Unidad | Rango válido |
|---|---|---|
| Velocidad | km/h | 0 a 250 |
| RPM | rpm | 0 a 7000 |
| Temperatura | °C | 0 a 110 |
| Batería | V | 11 a 15 |
| Presión de aceite | bar | 0.5 a 6 |

## Criterios de validez

- **Por rango**: una señal es inválida si su valor queda fuera del rango de la tabla.
- **Temporal**: cada sensor cuenta los ciclos sin recibir actualización. Si pasan más de **3 ciclos** sin dato nuevo, la señal se marca inválida. El sensor no se elimina del vector; solo cambia su estado de validez. Cuando llega un dato nuevo, el contador se reinicia y se vuelve a validar el rango.

## Estados de la ECU de Control

| Estado | Significado |
|---|---|
| `INIT` | Arranque, dura 2 ciclos |
| `SELF_TEST` | Autodiagnóstico, dura 4 ciclos; al terminar evalúa las señales |
| `OPERATIONAL` | Todas las señales son válidas |
| `DEGRADED` | Falla una señal no crítica (velocidad, RPM o batería) |
| `SAFE_STATE` | Falla una señal crítica (temperatura o presión de aceite) |

**Por que es esto :** la temperatura y la presión de aceite se consideran críticas porque, sin ellas, no se puede saber si el motor se está sobrecalentando o funciona sin lubricación, lo que podría dañarlo. Las demás señales permiten una operación limitada. La ECU reevalúa las señales en cada ciclo, así que puede recuperarse cuando las señales vuelven a ser válidas.

El estado `SHUTDOWN` no está implementado en esta versión.

## STL utilizado

- `std::vector<Sensor>`: almacena los sensores en la Gateway.
- `std::find_if`: localiza un sensor por nombre.
- `std::count_if`: cuenta las señales inválidas.
- `<random>` (`std::mt19937`, distribuciones normal y uniforme): genera la simulación con semilla fija, para poder reproducirla.

## Instrucciones de compilación

Requiere CMake (versión 3.10 o superior) y un compilador de C++17.

```bash
cmake -S . -B build
cmake --build build
```

## Instrucciones de ejecución

```bash
./cmake -S . -B build
cmake --build build
```

El programa corre 80 ciclos y se detiene solo.
