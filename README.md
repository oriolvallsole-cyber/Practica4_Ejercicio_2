# 🔁 ESP32 FreeRTOS – Sincronización de Tareas con Semáforos

## 📌 Descripción

Este proyecto implementa el **Ejercicio 2** de la práctica de Sistemas Operativos en Tiempo Real utilizando un **ESP32** y **FreeRTOS**.

El objetivo es crear dos tareas concurrentes:

* Una tarea que **enciende un LED**
* Otra tarea que **apaga el LED**

Ambas tareas están **sincronizadas mediante semáforos**, garantizando una ejecución alternada y evitando condiciones de carrera.

---

## ⚙️ Tecnologías utilizadas

* ESP32
* Arduino Framework
* FreeRTOS (incluido en ESP32)
* Lenguaje C++

---

## 🧠 Conceptos clave

* Multitarea en sistemas embebidos
* Planificación de tareas (scheduler)
* Semáforos binarios
* Sincronización entre tareas
* Evitar condiciones de carrera

---

## 🔄 Funcionamiento

El sistema utiliza **dos semáforos binarios** para coordinar las tareas:

1. Se inicializa permitiendo que la tarea de encendido comience.
2. La tarea de encendido:

   * Activa el LED
   * Espera un tiempo determinado
   * Libera el semáforo de la tarea de apagado
3. La tarea de apagado:

   * Desactiva el LED
   * Espera un tiempo determinado
   * Libera el semáforo de la tarea de encendido

Este comportamiento genera una ejecución alternada tipo *ping-pong*:

```
LED ENCENDIDO
LED APAGADO
LED ENCENDIDO
LED APAGADO
...
```

---

## 💻 Código principal

```cpp
#include <Arduino.h>

const int led = 2;

SemaphoreHandle_t semEncender;
SemaphoreHandle_t semApagar;

void taskEncender(void * parameter);
void taskApagar(void * parameter);

void setup() 
{
  Serial.begin(115200);
  pinMode(led, OUTPUT);

  semEncender = xSemaphoreCreateBinary();
  semApagar   = xSemaphoreCreateBinary();

  xTaskCreate(taskEncender, "Encender", 1000, NULL, 1, NULL);
  xTaskCreate(taskApagar,   "Apagar",   1000, NULL, 1, NULL);

  xSemaphoreGive(semEncender);
}

void loop() {}

void taskEncender(void * parameter) 
{
  for(;;)
  {
    if(xSemaphoreTake(semEncender, portMAX_DELAY))
    {
      digitalWrite(led, HIGH);
      Serial.println("LED ENCENDIDO");

      vTaskDelay(500 / portTICK_PERIOD_MS);

      xSemaphoreGive(semApagar);
    }
  }
}

void taskApagar(void * parameter) 
{
  for(;;)
  {
    if(xSemaphoreTake(semApagar, portMAX_DELAY))
    {
      digitalWrite(led, LOW);
      Serial.println("LED APAGADO");

      vTaskDelay(500 / portTICK_PERIOD_MS);

      xSemaphoreGive(semEncender);
    }
  }
}
```

---

## 🔌 Hardware

* ESP32 (con LED integrado en GPIO 2)
* Alternativamente, LED externo + resistencia (~220Ω)

---

## 📈 Resultado

* El LED parpadea de forma estable
* Las tareas se ejecutan de forma alternada
* No hay conflictos de acceso ni ejecución simultánea

---

## 👨‍💻 Autor

**Oriol Vall Solé**

---

## 📚 Referencias

* Documentación oficial de FreeRTOS
* Ejemplos de multitarea en ESP32
* Tutoriales de sincronización con semáforos

---

## ✅ Estado

✔️ Completado
✔️ Funcionando correctamente
✔️ Verificado en hardware real

---
