# ⚽ Sistema de Reservas de Predio Deportivo

Aplicación de escritorio en **C++** con interfaz gráfica **FLTK** para gestionar reservas de canchas de fútbol en predios deportivos, con alquiler de servicios adicionales (botines y pecheras).

## Funcionalidades

- 🔐 **Login** de usuario con id, nombre y teléfono.
- 📅 **Nueva reserva**: elegir predio, cancha y bloque horario (turnos de una hora), con cálculo del precio que incluye el adicional por iluminación.
- 👟 **Servicios adicionales**: alquiler de botines y pecheras con control de stock por predio.
- 📋 **Mis reservas**: listado de reservas del usuario, con opción de **pagar** o **cancelar** (la cancelación libera la cancha).
- 💾 Los datos iniciales (predios, canchas y stock) se cargan desde archivos de texto en `data/`.

## Requisitos

- `g++` con soporte C++17
- `make`
- FLTK (en Fedora: `sudo dnf install fltk-devel`)

## Compilación y ejecución

```bash
make        # compila el binario "reservas"
make run    # compila (si hace falta) y ejecuta
make clean  # borra objetos y binario
```

> El build es incremental: `make` solo recompila los archivos que cambiaron.

## Estructura del proyecto

```
├── src/
│   ├── mai.cpp           # Punto de entrada: carga data/ y lanza la ventana
│   ├── gui/              # VentanaPrincipal (FLTK): login + pestañas
│   ├── predio/           # Predio: canchas y stock de servicios
│   ├── canchas/          # CanchaFutbol: estado y cálculo de precio
│   ├── turnos/           # BloqueHorario y Reserva
│   ├── servicios/        # ServicioAdicional (abstracta), Botin, Pechera
│   └── usuario/          # Usuario y sus reservas
├── data/                 # Datos iniciales (separados por ";")
├── Docs/                 # Enunciado y diagrama de clases
└── Makefile
```

## Diseño

El modelo de dominio está documentado en [`Docs/diagramaDeClase.puml`](Docs/diagramaDeClase.puml) y el enunciado completo en [`Docs/enunciado.md`](Docs/enunciado.md).

![Diagrama de clases](Docs/diagramaDeClase.png)

Puntos clave:

- `Botin` y `Pechera` heredan de la clase abstracta `ServicioAdicional`.
- `Predio` encapsula su stock: nunca se expone directamente.
- `Reserva` compone un `BloqueHorario` (objeto de valor sin lógica) y referencia una `CanchaFutbol` y un `Predio`.
- El estado de la cancha (`DISPONIBLE → RESERVADO → PAGADO / CANCELADO`) es responsabilidad de `CanchaFutbol`; pagar solo es válido desde `RESERVADO`.

## Datos

Archivos en `data/`, un registro por línea con campos separados por `;`:

| Archivo | Campos |
|---|---|
| `predio.txt` | id; nombre; dirección; teléfono |
| `canchas.txt` | id; id predio; precio base; adicional luz; tiene luz (0/1) |
| `botines.txt` | id; precio; stock |
| `pecheras.txt` | id; precio; stock; color |
