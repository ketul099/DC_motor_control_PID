// Définition des broches
const int analogInPin = 2;  // Entrée analogique du potentiomètre
const int analogOutPin = 4;  // Sortie PWM vers le filtre RC

// Paramètres de contrôle PI
float kp = 0.1;  // Gain proportionnel
float ki = 0.6;   // Gain intégral

// Variables globales
float setpoint = 0.5;  // Consigne en volts (par ex. 2.5V pour R3)
float integral = 0;
float error = 0;
float measuredVoltage = 0;
float pwmOutput = 0;

// Semaphore pour synchronisation des tâches
SemaphoreHandle_t xSemaphore = NULL;

// Tâche 1 : Lire la tension du potentiomètre
void readVoltageTask(void *parameter) {
    while (true) {
        measuredVoltage = analogRead(analogInPin) * (3.3 / 4095.0); // Conversion en tension (ESP32 12-bit ADC)
        xSemaphoreGive(xSemaphore);  // Déclenchement de la tâche de contrôle
        vTaskDelay(10 / portTICK_PERIOD_MS);
    }
}

// Tâche 2 : Contrôle PI et ajustement de la PWM
void controlTask(void *parameter) {
    while (true) {
        if (xSemaphoreTake(xSemaphore, portMAX_DELAY) == pdTRUE) {
            // Calcul de l'erreur
            error = setpoint - measuredVoltage;
            
            // Intégration de l'erreur
            integral += error;
            
            // Calcul de la commande de sortie (contrôle PI)
            pwmOutput = kp * error + ki * integral;

            // Contraindre la sortie entre 0 et 255 (valeurs PWM)
            pwmOutput = constrain(pwmOutput, 0, 255);
            
            // Appliquer la PWM
            analogWrite(analogOutPin, pwmOutput);
            
            // Affichage pour surveillance
            Serial.print("Setpoint: ");
            Serial.print(setpoint);
            Serial.print(" V | Measured: ");
            Serial.print(measuredVoltage);
            Serial.print(" V | PWM: ");
            Serial.println(pwmOutput);
        }
        vTaskDelay(5 / portTICK_PERIOD_MS);
    }
}

// Initialisation
void setup() {
    Serial.begin(115200);  // Démarrer la communication série

    // Configuration des broches
    pinMode(analogInPin, INPUT);
    pinMode(analogOutPin, OUTPUT);
    
    // Création du sémaphore
    xSemaphore = xSemaphoreCreateBinary();
    
    // Lancer les tâches RTOS
    xTaskCreate(readVoltageTask, "ReadVoltageTask", 1000, NULL, 1, NULL);
    xTaskCreate(controlTask, "ControlTask", 1000, NULL, 2, NULL);
}

// Boucle principale vide (les tâches RTOS s'exécutent indépendamment)
void loop() {
}