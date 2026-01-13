
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#define TOGGLE_PIN 8

void setup() {
  Serial.begin(115200);
  Serial.setDebugOutput(true);
  pinMode(TOGGLE_PIN,OUTPUT);


  xTaskCreate(
    toggleTask,       // Función que implementa la tarea
    "Toggle Task",    // Nombre de la tarea (solo para depuración)
    2048,            // Tamaño de la pila (en bytes)
    NULL,             // Parámetros de la tarea (NULL si no se usan)
    10,                // Prioridad de la tarea (1 es baja prioridad)
    NULL              // Handle de la tarea (NULL si no se necesita)
  );

  
  xTaskCreate(
    shell,     // Función que implementa la tarea
    "shell",   // Nombre de la tarea (solo para depuración)
    4096,            // Tamaño de la pila (en bytes)
    NULL,             // Parámetros de la tarea (NULL si no se usan)
    1,                // Prioridad de la tarea (1 es baja prioridad)
    NULL              // Handle de la tarea (NULL si no se necesita)
  );
  //shell(0);

}

void loop() {
 
}


void toggleTask(void *pvParameters) {
  static unsigned long lastLoadTime = 0;
  pinMode(TOGGLE_PIN, OUTPUT);

  while (1) {
   
    digitalWrite(TOGGLE_PIN, !digitalRead(TOGGLE_PIN));
    // Esperar 500 ms
    vTaskDelay(pdMS_TO_TICKS(200));
  }
}
