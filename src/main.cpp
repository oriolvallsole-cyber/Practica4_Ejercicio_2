#include <Arduino.h>

const int led = 2;

// Dos semáforos
SemaphoreHandle_t semEncender;
SemaphoreHandle_t semApagar;

// Tareas
void taskEncender(void * parameter);
void taskApagar(void * parameter);

void setup() 
{
  Serial.begin(115200);
  pinMode(led, OUTPUT);

  // Crear semáforos
  semEncender = xSemaphoreCreateBinary();
  semApagar   = xSemaphoreCreateBinary();

  // Crear tareas
  xTaskCreate(taskEncender, "Encender", 1000, NULL, 1, NULL);
  xTaskCreate(taskApagar,   "Apagar",   1000, NULL, 1, NULL);

  // Empezamos encendiendo
  xSemaphoreGive(semEncender);
}

void loop() {}

// Tarea encender
void taskEncender(void * parameter) 
{
  for(;;)
  {
    if(xSemaphoreTake(semEncender, portMAX_DELAY))
    {
      digitalWrite(led, HIGH);
      Serial.println("LED ENCENDIDO");

      vTaskDelay(500 / portTICK_PERIOD_MS);

      // Ahora le toca apagar
      xSemaphoreGive(semApagar);
    }
  }
}

// Tarea apagar
void taskApagar(void * parameter) 
{
  for(;;)
  {
    if(xSemaphoreTake(semApagar, portMAX_DELAY))
    {
      digitalWrite(led, LOW);
      Serial.println("LED APAGADO");

      vTaskDelay(500 / portTICK_PERIOD_MS);

      // Ahora le toca encender
      xSemaphoreGive(semEncender);
    }
  }
}