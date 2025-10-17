// Inclusion des bibliothèques nécessaires
#include <LiquidCrystal_I2C.h> // Gère l'affichage sur un écran LCD via I2C
#include <Wire.h> // Bibliothèque permettant la communication I2C avec des capteurs
#include "MAX30105.h" // Bibliothèque pour l'utilisation du capteur MAX30102
#include "heartRate.h" // Algorithmes de détection du rythme cardiaque

//  déclaration les instances des composants utilisés :
MAX30105 particleSensor; // Le capteur MAX30102 pour mesurer la fréquence cardiaque
LiquidCrystal_I2C lcd(0x27, 16, 2); // L'écran LCD pour afficher les résultats

// Paramètres pour le calcul de la fréquence cardiaque
const byte RATE_SIZE = 4; // Taille du tableau des lectures BPM pour lissage
byte rates[RATE_SIZE]; // un tableau pour stocker les dernières valeurs du BPM et lisser les mesures
byte rateSpot = 0; // Index d'insertion pour la prochaine lecture BPM
long lastBeat = 0; // Timestamp du dernier battement détecté

float beatsPerMinute; // Fréquence cardiaque en BPM
int beatAvg; // Moyenne des battements du cœur

// Définition de la broche pour le buzzer
const int buzzerPin = 3; //une variable pour gerer le buzze

// Variables pour gérer l'affichage du LCD
unsigned long lastLcdUpdate = 0; // Dernière mise à jour du LCD
const int lcdUpdateInterval = 500; // Intervalle de mise à jour du LCD en ms
bool noFingerDetected = false; // Indicateur pour savoir si un doigt est présent sur le capteur

// ------------------------------------------------------------
// Initialisation des composants dans la fonction setup()
// ------------------------------------------------------------
void setup() {
  Serial.begin(115200); // Début de la communication série pour affichage des données
  
  // Initialisation de l'écran LCD
  lcd.begin(16, 2);
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Initializing...");

  // Initialisation du capteur MAX30102 et vérification de la connexion
  if (!particleSensor.begin(Wire, I2C_SPEED_FAST)) {
    lcd.clear();
    lcd.print("Sensor error!");
    Serial.println("MAX30102 not found. Check wiring/power.");
    while (1); // Boucle infinie si le capteur n'est pas détecté
  }

  // Message pour indiquer que l'utilisateur doit placer son doigt
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Place finger on");
  lcd.setCursor(0, 1);
  lcd.print("sensor...");
  
  Serial.println("Place your index finger on the sensor with steady pressure.");

  // Configuration du capteur
  particleSensor.setup(); 
  particleSensor.setPulseAmplitudeRed(0x0A); // Intensité du LED rouge faible
  particleSensor.setPulseAmplitudeGreen(0); // LED verte désactivée

  pinMode(buzzerPin, OUTPUT); // Configuration du buzzer en sortie
}

// ------------------------------------------------------------
// Boucle principale de lecture des données du capteur
// ------------------------------------------------------------
void loop() {
  long irValue = particleSensor.getIR(); // Lecture de la valeur infrarouge du capteur

  // Détection d’un battement cardiaque et calcul du BPM
  if (checkForBeat(irValue) == true) {
    long delta = millis() - lastBeat; // Temps écoulé entre deux battements
    lastBeat = millis(); // Mise à jour du dernier battement

    beatsPerMinute = 60 / (delta / 1000.0); // Calcul du BPM

    // Vérification que le BPM est dans une plage raisonnable avant de le stocker
    if (beatsPerMinute < 255 && beatsPerMinute > 20) {
      rates[rateSpot++] = (byte)beatsPerMinute; // Stockage dans le tableau
      rateSpot %= RATE_SIZE; // Assurer que l’index reste dans la limite

      // Calcul de la moyenne des BPM pour éviter les fluctuations brusques
      beatAvg = 0;
      for (byte x = 0; x < RATE_SIZE; x++)
        beatAvg += rates[x];
      beatAvg /= RATE_SIZE;
    }
  }

  // Vérifier si un doigt est détecté sur le capteur
  bool fingerDetected = (irValue >= 50000);

  // Mise à jour de l’écran LCD toutes les 500 ms pour afficher le BPM et son niveau de risque
  if (millis() - lastLcdUpdate >= lcdUpdateInterval) {
    lastLcdUpdate = millis();
    
    lcd.clear();

    if (!fingerDetected) {
      lcd.setCursor(0, 0);
      lcd.print("No finger");
      lcd.setCursor(0, 1);
      lcd.print("detected!");
      noFingerDetected = true;
    } else {
      // Réinitialisation si un doigt est de nouveau détecté
      if (noFingerDetected) {
        beatAvg = 0;
        for (int i = 0; i < RATE_SIZE; i++) {
          rates[i] = 0;
        }
        noFingerDetected = false;
      }
      
      lcd.setCursor(0, 0);
      lcd.print("Heart Rate:");
      lcd.setCursor(0, 1);
      lcd.print("BPM: ");

      if (beatAvg == 0) {
        lcd.print("Measuring...");
      } else {
        lcd.print(beatAvg);

        // Affichage du niveau de risque
        if (beatAvg > 120) {
          lcd.print(" HIGH!");
        } else if (beatAvg < 60 && beatAvg > 0) {
          lcd.print(" LOW!");
        } else {
          lcd.print(" Normal");
        }
      }
    }
  }

  // Envoi des données au Serial Plotter d'Arduino pour afficher un graphique
  if (fingerDetected) {
    if (irValue > 75000) {
      Serial.println(irValue); // Envoi des valeurs IR pour le graphique
    } else {
      Serial.println(0); // Évite l'affichage d'une ligne plate en cas de faibles valeurs
    }
  } else {
    Serial.println(0); // Valeur 0 si aucun doigt n'est détecté
  }

  // Contrôle du buzzer en fonction du BPM détecté
  if (beatAvg > 120 && fingerDetected) {
    digitalWrite(buzzerPin, HIGH); // Activation pour BPM élevé
  } else if (beatAvg < 60 && beatAvg > 0 && fingerDetected) {
    digitalWrite(buzzerPin, (millis() % 1000) < 500 ? HIGH : LOW); // Si le BPM est trop bas ou trop élevé, le buzzer émet un son continu ou intermittent
  } else {
    digitalWrite(buzzerPin, LOW); // Désactivation du buzzer
  }

  delay(10); // Le programme continue à mesurer en boucle et met à jour l’affichage régulièrement
}
