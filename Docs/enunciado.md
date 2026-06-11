# Sistema de Reservas de un Predio Deportivo

## Descripción general

Se desea modelar el sistema de reservas de un predio deportivo que cuenta con canchas de fútbol y servicios adicionales como botines y pecheras. El sistema debe permitir gestionar la disponibilidad de las canchas, realizar y cancelar reservas, y administrar el stock de los servicios adicionales.

---

## Requerimientos

### 1. Servicios adicionales

El predio ofrece dos tipos de servicios adicionales para alquilar: botines y pecheras. Ambos comparten la misma lógica de negocio, por lo que deben heredar de una clase base abstracta `ServicioAdicional` que defina los siguientes comportamientos:

- Calcular el subtotal según la cantidad solicitada.
- Verificar si hay stock suficiente para una cantidad dada.
- Agregar stock.
- Eliminar stock, solo si hay suficiente disponible.

La clase `Pechera` incorpora además el atributo `color` para diferenciar unidades de distintos colores.

---

### 2. Cancha de fútbol

Cada cancha pertenece a un predio y puede o no contar con iluminación. Su precio se calcula como un precio base al que se le suma un adicional en caso de tener luces.

El estado de cada cancha se gestiona de forma independiente mediante el siguiente esquema:

| Estado | Descripción |
|---|---|
| `DISPONIBLE` | La cancha puede ser reservada. |
| `RESERVADO` | La cancha tiene una reserva activa. |
| `PAGADO` | La reserva fue abonada. |
| `CANCELADO` | La reserva fue cancelada. |

La cancha debe permitir cambiar su estado, consultar si está disponible, y actualizar sus precios de forma independiente.

---

### 3. Predio

El predio es la entidad central del sistema. Administra su propio stock de botines y pecheras de forma encapsulada, y delega en las canchas el manejo de su estado y precio. Sus responsabilidades son:

- Obtener todas las canchas disponibles.
- Calcular el precio de una cancha.
- Cambiar el estado de una cancha.
- Agregar nuevas instancias de botines y pecheras al stock.
- Gestionar el stock existente, pudiendo agregar o retirar unidades.
- Calcular el subtotal del conjunto de servicios adicionales solicitados en una reserva.

---

### 4. Bloque horario

Representa el turno reservado. Contiene el día, la hora de inicio y la hora de fin. Los turnos tienen una duración fija de una hora. Es un objeto de valor: solo almacena datos, sin lógica de negocio.

---

### 5. Reserva

Una reserva asocia un usuario con una cancha de un predio en un bloque horario determinado. Sus responsabilidades son:

- **Reservar**: verifica que la cancha esté disponible y la marca como `RESERVADO`.
- **Calcular el total**: suma el precio de la cancha y el subtotal de los servicios adicionales solicitados, admitiendo múltiples tipos de botines y pecheras.
- **Pagar**: transiciona el estado a `PAGADO`, únicamente si la reserva se encuentra en estado `RESERVADO`.
- **Cancelar**: libera la cancha volviendo su estado a `DISPONIBLE` y marca la reserva como `CANCELADO`.

---

### 6. Usuario

El usuario puede realizar múltiples reservas. El sistema debe permitirle:

- Realizar una reserva, solo si la cancha está disponible.
- Cancelar una reserva por código.
- Consultar el listado de sus reservas con el día, la hora y el lugar correspondiente.

---

## Consideraciones de diseño

- El estado de la cancha es responsabilidad de `CanchaFutbol`, no de `Reserva`.
- El stock de botines y pecheras es privado en `Predio` y nunca se expone directamente.
- `BloqueHorario` es un objeto de valor sin lógica de negocio.
- La transición al estado `PAGADO` solo es válida desde el estado `RESERVADO`.